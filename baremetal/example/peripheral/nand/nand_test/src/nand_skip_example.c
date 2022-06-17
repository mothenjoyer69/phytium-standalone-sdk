/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
 * All Rights Reserved.
 *  
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it  
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,  
 * either version 1.0 of the License, or (at your option) any later version. 
 *  
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;  
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details. 
 *  
 * 
 * FilePath: nand_skip_example.c
 * Date: 2022-05-18 19:52:21
 * LastEditTime: 2022-05-18 19:52:21
 * Description:  本例程用于测试nand flash 块操作中的 擦除/读取/写入 等操作。 当
 * 
 * Modify History: 
 *  Ver   Who  Date   Changes
 * ----- ------  -------- --------------------------------------
 */
#include "string.h"
#include "fnand.h"
#include "ft_types.h"
#include "interrupt.h"
#include "ft_io.h"
#include "fpinctrl.h"
#include "nand_test.h"
#include "ft_debug.h"
#define FNAND_SKIP_TESK_DEBUG_TAG "FNAND_SKIP_TESK"
#define FNAND_SKIP_TESK_ERROR(format, ...) FT_DEBUG_PRINT_E(FNAND_SKIP_TESK_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_SKIP_TESK_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FNAND_SKIP_TESK_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_SKIP_TESK_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FNAND_SKIP_TESK_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_SKIP_TESK_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FNAND_SKIP_TESK_DEBUG_TAG, format, ##__VA_ARGS__)

extern FNand  fnand_instance;

#define NAND_TEST_OFFSET 0      /* 起始的操作地址 */
#define NAND_TEST_LENGTH (2 * 0x80000) /*  操作的字节数 */


/*
 * Buffers used during read and write transactions.
 */
static u8 read_buffer[NAND_TEST_LENGTH];
static u8 write_buffer[NAND_TEST_LENGTH];

/**
 * @name: FNandEraseSkipBlock
 * @msg:  通过检查bbm表中的坏块信息，确定是否擦除特定的块 
 * @param undefined
 * @param undefined
 * @return {*}
 * @note: 
 */
FError FNandEraseSkipBlock(u64 page_addr,u32 length,u32 chip_addr)
{
    u32 block_size;
    u32 start_block;
	u32 num_of_blocks;
    u32 block_num;
    FError ret;

    block_size = fnand_instance.nand_geometry[chip_addr].block_size;

    if( page_addr &(block_size - 1) ) /* 地址必须符合块对齐 */
    {
        FNAND_SKIP_TESK_DEBUG_E(" Address must align on block boundary ");
        return ERR_GENERAL ;
    }

    if( length &(block_size - 1) )   /* 长度必须符合块对齐 */
    {
        FNAND_SKIP_TESK_DEBUG_E(" length must align on block boundary ");
        return ERR_GENERAL ;
    }

    start_block = (page_addr & ~(block_size - 1))/block_size;
    num_of_blocks = (length & ~(block_size - 1)) / block_size;

    for (block_num = start_block; block_num < (start_block + num_of_blocks);block_num ++ )
    {
        FNAND_SKIP_TESK_DEBUG_E("start to erase block %d",block_num);
        ret =  FNandIsBlockBad(&fnand_instance,block_num,chip_addr);
        if( ret == FT_SUCCESS)
        {
            num_of_blocks++;
            if((start_block  + num_of_blocks) >= fnand_instance.nand_geometry[chip_addr].num_blocks)
            {
                FNAND_SKIP_TESK_DEBUG_E(" block is over max block number ");
                return ERR_GENERAL;
            }
            FNAND_SKIP_TESK_DEBUG_I("Block[%d] is bad ",block_num);
            continue;
        }

        ret = FNandEraseBlock(&fnand_instance,block_num,chip_addr);
        if(ret != FT_SUCCESS)
        {
            FNAND_SKIP_TESK_DEBUG_E("FNandEraseBlock operation is error ");
            return ERR_GENERAL ;
        }
    }

    return FT_SUCCESS;
}

FError FNandBlockWrite(u64 byte_addr,u32 length,uintptr buf_p,u32 chip_addr)
{
    u32 page_num = 0;
    u32 page,col;
    u32 partial_bytes;
    u32 page_bytes;
    u32 copy_of_addr;
    u8 *ptr = (u8 *)buf_p;
    FError ret;

    page = byte_addr / fnand_instance.nand_geometry[chip_addr].bytes_per_page;
    col = byte_addr &(fnand_instance.nand_geometry[chip_addr].bytes_per_page - 1);
    partial_bytes =  fnand_instance.nand_geometry[chip_addr].bytes_per_page -col ; /* 如果 col 非0 ，则写入的部分 并非从页首开始 ，写入的内容小于等于一页 */
    page_bytes = (partial_bytes < length)? partial_bytes:length;
    copy_of_addr = fnand_instance.nand_geometry[chip_addr].bytes_per_page - partial_bytes;

    while (length)
    {
        /* 调用接口写入 */
        FNAND_SKIP_TESK_DEBUG_E("FNandWritePage write page is %d",page);
        FNAND_SKIP_TESK_DEBUG_E("page_bytes write is %d",page_bytes);
        ret = FNandWritePage(&fnand_instance,page,ptr,copy_of_addr,page_bytes,NULL,0,0,chip_addr);
        if(ret != FT_SUCCESS)
        {
            FNAND_SKIP_TESK_DEBUG_E("%s:FNandWritePage write is error",__func__);
            return ERR_GENERAL;
        }

        ptr += page_bytes;
        length -= page_bytes;
        page++;
        page_bytes = (length > fnand_instance.nand_geometry[chip_addr].bytes_per_page) ? fnand_instance.nand_geometry[chip_addr].bytes_per_page : length;
        copy_of_addr = 0;
    }

    return ERR_SUCCESS; 
}

FError FNandSkipWrite(u64 byte_addr,u32 length,uintptr buf_p,u32 chip_addr)
{
    u32 bytes_left = length ;
    u32 block_size = fnand_instance.nand_geometry[chip_addr].block_size ;
    u32 block_addr ;
    u32 block_write_length ;
    u32 write_length;
    u32 block_num;

    FError ret;

    while (bytes_left)
    {
        /* 根据块为单位写入参数 ,如果byte_addr没按照block size 对齐，则第一个块写入的内容为不对称部分的内容 */
        block_addr = byte_addr & (block_size - 1);
        block_num = (byte_addr & ~(block_size - 1)) / block_size;
        block_write_length = block_size - block_addr;
    
        /* 检查此块是否为坏块 */
        ret = FNandIsBlockBad(&fnand_instance,block_num,chip_addr) ;
        if(ret == FT_SUCCESS)
        {
            /* move to next block */
            byte_addr += block_write_length ;
            continue ;
        }

        /*  */
        if(bytes_left < block_write_length)
        {
            write_length = bytes_left;
        }
        else
        {
            write_length = block_write_length ;
        }

        /* 按照块为单位调用页写入接口依次写入 */
        FNAND_SKIP_TESK_DEBUG_E("write byte_addr is %x",byte_addr );
        FNAND_SKIP_TESK_DEBUG_E("write write_length is %x",write_length );
        
        ret = FNandBlockWrite(byte_addr,write_length,buf_p,chip_addr);
        if (ret != FT_SUCCESS)
        {
            return ret;
        }

        bytes_left -= write_length;
        byte_addr += write_length;
        buf_p += write_length;
    }

    return FT_SUCCESS;
}


FError FNandBlockRead(u64 byte_addr,u32 length,uintptr buf_p,u32 chip_addr)
{
    u32 page_num = 0;
    u32 page,col;
    u32 partial_bytes;
    u32 page_bytes;
    u32 copy_of_addr;
    u8 *ptr = (u8 *)buf_p;
    u32 bytes_per_page;
    FError ret;

    bytes_per_page = fnand_instance.nand_geometry[chip_addr].bytes_per_page;
    page = byte_addr / bytes_per_page;
    col = byte_addr &(bytes_per_page - 1);
    partial_bytes =  bytes_per_page -col ; /* 如果 col 非0 ，则写入的部分 并非从页首开始 ，写入的内容小于等于一页 */
    page_bytes = (partial_bytes < length)? partial_bytes:length;
    copy_of_addr = bytes_per_page - partial_bytes;

    while (length)
    {
        /* 调用接口写入 */
        FNAND_SKIP_TESK_DEBUG_E("FNandReadPage is %d",page);
        FNAND_SKIP_TESK_DEBUG_E("page_bytes is %d",page_bytes);
        
        ret = FNandReadPage(&fnand_instance,page,ptr,copy_of_addr,page_bytes,NULL,0,0,chip_addr);
        if(ret != FT_SUCCESS)
        {
            FNAND_SKIP_TESK_DEBUG_E("%s:FNandWritePage write is error",__func__);
            return ERR_GENERAL;
        }

        ptr += page_bytes;
        length -= page_bytes;
        page++;
        page_bytes = (length > bytes_per_page) ? bytes_per_page : length;
        copy_of_addr = 0;
    }

    return ERR_SUCCESS; 
}

FError FNandSkipRead(u64 byte_addr,u32 length,uintptr buf_p,u32 chip_addr)
{
    u32 bytes_left = length ;
    u32 block_size = fnand_instance.nand_geometry[chip_addr].block_size ;
    u32 block_addr ;
    u32 block_read_length ;
    u32 read_length;
    u32 block_num; 
    FError ret;

    while (bytes_left)
    {
        /* 根据块为单位写入参数 ,如果byte_addr没按照block size 对齐，则第一个块写入的内容为不对称部分的内容 */
        block_addr = byte_addr & (block_size - 1);
        block_num = (byte_addr & ~(block_size - 1)) / block_size;
        block_read_length = block_size - block_addr;
    
        /* 检查此块是否为坏块 */
        ret = FNandIsBlockBad(&fnand_instance,block_num,chip_addr) ;
        if(ret == FT_SUCCESS)
        {
            /* move to next block */
            byte_addr += block_read_length ;
            continue ;
        }

        /*  */
        if(bytes_left < block_read_length)
        {
            read_length = bytes_left;
        }
        else
        {
            read_length = block_read_length ;
        }

        /* 按照块为单位调用页写入接口依次写入 */
        FNAND_SKIP_TESK_DEBUG_E("FNandBlockRead is %d",read_length);
        ret = FNandBlockRead(byte_addr,read_length,buf_p,chip_addr);
        if (ret != FT_SUCCESS)
        {
            return ret;
        }

        bytes_left -= read_length;
        byte_addr += read_length;
        buf_p += read_length;
    }

    return FT_SUCCESS;
}




FError FNandSkipExample(int argc, char *argv[])
{
    FError ret;
    int i;
    printf("Nand Flash skip block example test \r\n");
    FPinSetFunc(FIOCTRL_AL43_PAD,FPIN_FUNC1);
    FPinSetFunc(FIOCTRL_AL45_PAD,FPIN_FUNC1);
    FPinSetDrive(FIOCTRL_AL43_PAD,FPIN_DRV4);
    FPinSetDrive(FIOCTRL_AL45_PAD,FPIN_DRV4);
    FPinSetPull(FIOCTRL_AL43_PAD,FPIN_PULL_DOWN);
    FPinSetPull(FIOCTRL_AL45_PAD,FPIN_PULL_NONE);
    /* step1 initalize the nand controller */
    ret = FNandCfgInitialize(&fnand_instance, FNandLookupConfig(FNAND_INSTANCE0));
    if(ret != FT_SUCCESS)
    {
        FNAND_SKIP_TESK_DEBUG_E("%s ,FNandCfgInitialize is error",__func__);
        return -1;
    }
    
    /* step2 interrupt init */
    printf("step2 interrupt init  \r\n");
    FNandSetIsrHandler(&fnand_instance,FnandIrqEventCallBack,NULL);
    FNandOperationWaitIrqRegister(&fnand_instance,FNandPageFinishEnd,NULL);

    InterruptSetPriority(fnand_instance.config.irq_num, 0);
    InterruptInstall(fnand_instance.config.irq_num, FNandIrqHandler, &fnand_instance, "fnand");
    InterruptUmask(fnand_instance.config.irq_num);

    FtDumpHexWord((const u32 *)fnand_instance.config.base_address, 0xff);

    /* step3 init nand flash */
    printf("step3 interrupt init  \r\n");
    ret = FNandScan(&fnand_instance);
    if(ret != FT_SUCCESS)
    {
        FNAND_SKIP_TESK_DEBUG_E("%s ,FNandScan is error %x",__func__,ret);
        return -2;
    }

    FNandInitBbtDesc(&fnand_instance);
    FNandScanBbt(&fnand_instance,0); /* init bbm table */
    

    /* step4 start to erase block */
    FNAND_SKIP_TESK_DEBUG_E("start to erase block");
    ret = FNandEraseSkipBlock(NAND_TEST_OFFSET,NAND_TEST_LENGTH,0);
    if(ret != FT_SUCCESS)
    {
        FNAND_SKIP_TESK_DEBUG_E("%s ,FNandEraseSkipBlock is error",__func__);
        return -3 ;
    }

    /* step5 write the block */
    FNAND_SKIP_TESK_DEBUG_E("start to write block");
    for (i = 0; i < NAND_TEST_LENGTH; i++)
    {
        write_buffer[i] = i % 0xff;
    }
    ret = FNandSkipWrite(NAND_TEST_OFFSET,NAND_TEST_LENGTH,(uintptr)write_buffer, 0);
    if(ret != FT_SUCCESS)
    {
        FNAND_SKIP_TESK_DEBUG_E("%s ,FNandSkipWrite is error",__func__);
        return -4 ;
    }

    /* step6 read the block */
    FNAND_SKIP_TESK_DEBUG_E("start to read block");
    for (i = 0; i < NAND_TEST_LENGTH; i++)
    {
        read_buffer[i] = 0;
    }
    
    ret = FNandSkipRead(NAND_TEST_OFFSET,NAND_TEST_LENGTH,(uintptr)read_buffer, 0);
    if(ret != FT_SUCCESS)
    {
        FNAND_SKIP_TESK_DEBUG_E("%s ,FNandSkipRead is error",__func__);
        return -5 ;
    }

	/* step7 Compare the data read against the data Written. */
	for (i = 0; i < NAND_TEST_LENGTH; i++)
    {
		if (read_buffer[i] != write_buffer[i]) 
        {
            FNAND_SKIP_TESK_DEBUG_E("%s ,FNandSkipRead is error",__func__);
			return ERR_GENERAL;
		}
	}

    FNAND_SKIP_TESK_DEBUG_I("\r\n write_buffer is start");
    for (i = 0; i < 512 ; i++)
    {
        printf(" %x ",write_buffer[i]);
    }

    FNAND_SKIP_TESK_DEBUG_I("\r\n read_buffer is start");
    for (i = 0; i < 512 ; i++)
    {
        printf(" %x ",read_buffer[i]);
    }

    FNAND_SKIP_TESK_DEBUG_I("%s ,FNandSkipExample is ok",__func__);


    return FT_SUCCESS;
}
