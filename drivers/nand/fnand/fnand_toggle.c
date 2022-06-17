/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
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
 * FilePath: fnand_toggle.c
 * Date: 2022-05-10 13:18:42
 * LastEditTime: 2022-05-10 17:56:27
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#include "fnand.h"
#include "fnand_hw.h"
#include "stdio.h"
#include "string.h"
#include "fnand_dma.h"
#include "fnand_toggle.h"
#include "fnand_timing.h"
#include "fnand_ecc.h"
// #include "fsleep.h"
#include "ft_debug.h"
#include "sdkconfig.h"

#define FNAND_TOGGLE_DEBUG_TAG "FNAND_TOGGLE"
#ifdef CONFIG_FNAND_TOGGLE_DEBUG_EN

#define FNAND_TOGGLE_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FNAND_TOGGLE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_TOGGLE_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FNAND_TOGGLE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_TOGGLE_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FNAND_TOGGLE_DEBUG_TAG, format, ##__VA_ARGS__)
#define FNAND_TOGGLE_DEBUG_D(format, ...) FT_DEBUG_PRINT_D(FNAND_TOGGLE_DEBUG_TAG, format, ##__VA_ARGS__)
#else
#define FNAND_TOGGLE_DEBUG_I(format, ...)
#define FNAND_TOGGLE_DEBUG_W(format, ...)
#define FNAND_TOGGLE_DEBUG_E(format, ...)
#define FNAND_TOGGLE_DEBUG_D(format, ...)
#endif

#define FNAND_ADDR_CYCLE_NUM0 0
#define FNAND_ADDR_CYCLE_NUM1 1
#define FNAND_ADDR_CYCLE_NUM2 2
#define FNAND_ADDR_CYCLE_NUM3 3
#define FNAND_ADDR_CYCLE_NUM4 4
#define FNAND_ADDR_CYCLE_NUM5 5

#define FNAND_TOGGLE_CRC_BASE	0x4F4E 

#define FNAND_CTRL_ECC_EN 1
#define FNAND_CTRL_ECC_DIS 0

#define FNAND_CTRL_AUTO_AUTO_RS_EN 1
#define FNAND_CTRL_AUTO_AUTO_RS_DIS 0

/*
 * Special handling must be done for the WAITRDY timeout parameter as it usually
 * is either tPROG (after a prog), tR (before a read), tRST (during a reset) or
 * tBERS (during an erase) which all of them are u64 values that cannot be
 * divided by usual kernel macros and must be handled with the special
 * DIV_ROUND_UP_ULL() macro.
 *
 * Cast to type of dividend is needed here to guarantee that the result won't
 * be an unsigned long long when the dividend is an unsigned long (or smaller),
 * which is what the compiler does when it sees ternary operator with 2
 * different return types (picks the largest type to make sure there's no
 * loss).
 */
#define __DIVIDE(dividend, divisor) ({						\
	(__typeof__(dividend))(sizeof(dividend) <= sizeof(unsigned long) ?	\
			       DIV_ROUND_UP(dividend, divisor) :		\
			       DIV_ROUND_UP_ULL(dividend, divisor)); 		\
	})
#define PSEC_TO_NSEC(x) __DIVIDE(x, 1000)
#define PSEC_TO_MSEC(x) __DIVIDE(x, 1000000000)

extern FError FNandSendCmd(FNand *instance_p, struct FNandDmaDescriptor *descriptor_p,FNandOperationType isr_type);
extern FError FNandTimingInterfaceUpdate(FNand *instance_p,u32 chip_addr);

FError FNandDmaPack(FNandCmdFormat *cmd_format,
                    struct FNandDmaDescriptor *descriptor_p,
                    FNandDmaPackData *pack_data_p
                    );


enum CommandsEnum
{
    CMD_RESET_INDEX = 0,
    CMD_READ_ID_INDEX = 1,
    CMD_READ1_INDEX = 2,
    CMD_READ_STATUS_INDEX = 3,
    CMD_READ_PARAM_INDEX = 4,
    CMD_PAGE_PARAM_INDEX = 5,
    CMD_ERASE_INDEX = 6,
    CMD_PAGE_PARAM_WITH_RANDOM1_INDEX = 7,
    CMD_PAGE_PARAM_WITH_RANDOM2_INDEX = 8,
    CMD_PAGE_READ_WITH_RANDOM1_INDEX = 9,
    CMD_PAGE_READ_WITH_RANDOM2_INDEX = 10,
    CMD_INDEX_LENGTH
};

enum CommandsEnumNew
{
    CMD_READ_OPTION_NEW = 0 ,
    CMD_RANDOM_DATA_OUT ,
    CMD_PAGE_PROGRAM ,
    CMD_PAGE_PROGRAM_WITH_OTHER ,
    CMD_COPY_BACK_PROGRAM ,
    CMD_BLOCK_ERASE,
    CMD_RESET,
    CMD_READ_ID ,
    CMD_READ_DEVICE_TABLE ,
    CMD_READ_PAGE,
    CMD_INDEX_LENGTH_NEW,


};

static FNandCmdFormat cmd_old[CMD_INDEX_LENGTH] =
    {
        {TOGGLE_CMD_RESET, TOGGLE_END_CMD_NONE, FNAND_ADDR_CYCLE_NUM5, FNAND_CMDCTRL_TYPE_RESET, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_READ_ID, TOGGLE_END_CMD_NONE, FNAND_ADDR_CYCLE_NUM1, FNAND_CMDCTRL_TYPE_READ_ID, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_DIS},
        {TOGGLE_CMD_READ1, TOGGLE_CMD_READ2, FNAND_ADDR_CYCLE_NUM5, FNAND_CMDCTRL_TYPE_READ_ID, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_READ_STATUS, TOGGLE_END_CMD_NONE, FNAND_ADDR_CYCLE_NUM0, FNAND_CMDCTRL_READ_STATUS, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_DIS},
        {TOGGLE_CMD_READ_PARAM_PAGE, TOGGLE_END_CMD_NONE, FNAND_ADDR_CYCLE_NUM1, FNAND_CMDCTRL_READ_PARAM, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_PAGE_PROG1, TOGGLE_CMD_PAGE_PROG2, FNAND_ADDR_CYCLE_NUM5, FNAND_CMDCTRL_TYPE_PAGE_PRO, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_BLOCK_ERASE1, TOGGLE_CMD_BLOCK_ERASE2, FNAND_ADDR_CYCLE_NUM2, FNAND_CMDCTRL_TYPE_ERASE, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_PAGE_PROG1, TOGGLE_END_CMD_NONE, FNAND_ADDR_CYCLE_NUM5, FNAND_CMDCTRL_TYPE_ERASE, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_DIS},
        {TOGGLE_CMD_CHANGE_WRITE_COLUMN, TOGGLE_CMD_PAGE_PROG2, FNAND_ADDR_CYCLE_NUM2, FNAND_CMDCTRL_TYPE_PAGE_PRO, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_READ1, TOGGLE_CMD_READ2, FNAND_ADDR_CYCLE_NUM5, FNAND_CMDCTRL_TYPE_READ, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_CHANGE_READ_COLUMN1, TOGGLE_CMD_CHANGE_READ_COLUMN2, FNAND_ADDR_CYCLE_NUM2, FNAND_CMDCTRL_TYPE_READ_ID, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_DIS}
    };

static FNandCmdFormat cmd_format[CMD_INDEX_LENGTH_NEW] =
    {
        {TOGGLE_CMD_READ1, TOGGLE_CMD_READ2, FNAND_ADDR_CYCLE_NUM5, FNAND_CMDCTRL_TYPE_READ, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_CHANGE_READ_COLUMN1, TOGGLE_CMD_CHANGE_READ_COLUMN2, FNAND_ADDR_CYCLE_NUM2, FNAND_CMDCTRL_TYPE_READ_COL, FNAND_CTRL_ECC_EN, FNAND_CTRL_AUTO_AUTO_RS_DIS},
        {TOGGLE_CMD_PAGE_PROG1, TOGGLE_CMD_PAGE_PROG2, FNAND_ADDR_CYCLE_NUM5, FNAND_CMDCTRL_TYPE_PAGE_PRO, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_PAGE_PROG1, TOGGLE_END_CMD_NONE, FNAND_ADDR_CYCLE_NUM5, FNAND_CMDCTRL_CH_ROW_ADDR, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_DIS},
        {TOGGLE_CMD_CHANGE_WRITE_COLUMN, TOGGLE_CMD_PAGE_PROG2, FNAND_ADDR_CYCLE_NUM2, FNAND_CMDCTRL_TYPE_PAGE_PRO, FNAND_CTRL_ECC_EN, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_BLOCK_ERASE1, TOGGLE_CMD_BLOCK_ERASE2, FNAND_ADDR_CYCLE_NUM3, FNAND_CMDCTRL_TYPE_ERASE, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_RESET, TOGGLE_END_CMD_NONE, FNAND_ADDR_CYCLE_NUM5, FNAND_CMDCTRL_TYPE_RESET, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_READ_ID, TOGGLE_END_CMD_NONE, FNAND_ADDR_CYCLE_NUM1, FNAND_CMDCTRL_TYPE_READ_ID, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_DIS},
        {TOGGLE_CMD_READ_PARAM_PAGE, TOGGLE_END_CMD_NONE, FNAND_ADDR_CYCLE_NUM1, FNAND_CMDCTRL_READ_PARAM, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
        {TOGGLE_CMD_READ1, TOGGLE_CMD_READ2, FNAND_ADDR_CYCLE_NUM5, FNAND_CMDCTRL_TYPE_READ_ID, FNAND_CTRL_ECC_DIS, FNAND_CTRL_AUTO_AUTO_RS_EN},
    };

static u16 FNandToggleCrc16(u16 crc, u8 const *p, size_t len)
{
	int i;
	while (len--) {
		crc ^= *p++ << 8;
		for (i = 0; i < 8; i++)
			crc = (crc << 1) ^ ((crc & 0x8000) ? 0x8005 : 0);
	}
    
	return crc;
}



/* Sanitize ONFI strings so we can safely print them */
static void FNandSanitizeString(u8 *s, fsize_t len)
{
	fsize_t i;

	/* Null terminate */
	s[len - 1] = 0;

	/* Remove non printable chars */
	for (i = 0; i < len - 1; i++) {
		if (s[i] < ' ' || s[i] > 127)
			s[i] = '?';
	}

}


static FError FNandToggleReset(FNand *instance_p,u32 chip_addr)
{
    FASSERT(instance_p != NULL);
    FNandDmaPackData pack_data = 
    {
        .addr_p = NULL,
        .addr_length = 0,
        .phy_address =  (uintptr)NULL,
        .phy_bytes_length = 0,
        .chip_addr = chip_addr,
        .contiune_dma  = 0,
    };
    u32 poll_wait_ns;
    u32 isr_wait_ns;
    poll_wait_ns = PSEC_TO_NSEC(instance_p->sdr_timing.tWB_max);
    isr_wait_ns = PSEC_TO_NSEC(instance_p->sdr_timing.tRST_max);

    memset(&instance_p->descriptor[0], 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_RESET], &instance_p->descriptor[0], &pack_data); /* FNAND_CMDCTRL_TYPE_RESET */
    return FNandSendCmd(instance_p, &instance_p->descriptor[0],FNAND_CMD_TYPE);
}


FError FNandToggleEraseBlock(FNand *instance_p,u32 page_addr,u32 chip_addr)
{
    u8 addr_buf[3] = {0};
    FError ret;
    /* read operation */
    addr_buf[0] = page_addr;
	addr_buf[1] = page_addr >> 8;
	addr_buf[2] = page_addr >> 16;

    FNandDmaPackData pack_data = 
    {
        .addr_p = addr_buf,
        .addr_length = 3,
        .phy_address = (uintptr)NULL,
        .phy_bytes_length = 0,
        .chip_addr = chip_addr,
        .contiune_dma  = 0,
    };

    FNandDmaPack(&cmd_format[CMD_BLOCK_ERASE], &instance_p->descriptor[0], &pack_data);
    ret = FNandSendCmd(instance_p, &instance_p->descriptor[0],FNAND_CMD_TYPE);

    if(ret != FT_SUCCESS)
    {
        return FNAND_ERR_OPERATION;
    }

    return FT_SUCCESS;
}

static FError FNandToggleReadId(FNand *instance_p, u8 address, u8 *id_buffer, u32 buffer_length, u32 chip_addr)
{
    FError ret;
    FNandDmaPackData pack_data = 
    {
        .addr_p = &address,
        .addr_length = 1,
        .phy_address =  (uintptr)instance_p->dma_data_buffer.data_buffer,
        .phy_bytes_length = (buffer_length> FNAND_DMA_MAX_LENGTH)?FNAND_DMA_MAX_LENGTH:buffer_length,
        .chip_addr = chip_addr,
        .contiune_dma  = 0,
    };

    memset(&instance_p->descriptor[0], 0, sizeof(struct FNandDmaDescriptor));
    FNandDmaPack(&cmd_format[CMD_READ_ID], &instance_p->descriptor[0], &pack_data);
    ret = FNandSendCmd(instance_p, &instance_p->descriptor[0],FNAND_CMD_TYPE);
    if(ret != FT_SUCCESS)
    {
        return FNAND_ERR_OPERATION;
    }

    if(buffer_length && id_buffer)
    {
        memcpy(id_buffer,instance_p->dma_data_buffer.data_buffer,(buffer_length > pack_data.phy_bytes_length)?pack_data.phy_bytes_length:buffer_length);
   }

   return FT_SUCCESS;
}

static FError FNandToggleReadParamPage(FNand *instance_p,  u8 *id_buffer, u32 buffer_length, u32 chip_addr)
{
    FError ret;
    u8 address = 0x40;
    FNandDmaPackData pack_data =
        {
            .addr_p = &address,
            .addr_length = 1,
            .phy_address = (uintptr)instance_p->dma_data_buffer.data_buffer,
            .phy_bytes_length = (3 * sizeof(struct ToggleNandGeometry) > FNAND_DMA_MAX_LENGTH)?FNAND_DMA_MAX_LENGTH:(3 * sizeof(struct ToggleNandGeometry)),
            .chip_addr = chip_addr,
            .contiune_dma = 0, };

    FNandDmaPack(&cmd_format[CMD_READ_DEVICE_TABLE], &instance_p->descriptor[0], &pack_data);
    ret = FNandSendCmd(instance_p, &instance_p->descriptor[0],FNAND_READ_PAGE_TYPE);
    
    if(ret != FT_SUCCESS)
    {
        return FNAND_ERR_OPERATION;
    }

    if(buffer_length && id_buffer)
    {
        memcpy(id_buffer,instance_p->dma_data_buffer.data_buffer,(buffer_length > pack_data.phy_bytes_length)?pack_data.phy_bytes_length:buffer_length);
    }
}

static FError FNandToggleDetectJedec(FNand *instance_p,struct ToggleNandGeometry * toggle_geometry_p,FNandNandGeometry *geometry_p)
{
    
    if(FNandToggleCrc16(FNAND_TOGGLE_CRC_BASE, (u8 *)toggle_geometry_p,510) != toggle_geometry_p->crc)
    {
        FNAND_TOGGLE_DEBUG_E("Toggle error mode");
    }

    FNAND_TOGGLE_DEBUG_I("revision is %x",toggle_geometry_p->revision);

    FNandSanitizeString(toggle_geometry_p->manufacturer,sizeof(toggle_geometry_p->manufacturer));
    FNandSanitizeString(toggle_geometry_p->model,sizeof(toggle_geometry_p->model));
    FNAND_TOGGLE_DEBUG_I("manufacturer %s",toggle_geometry_p->manufacturer);
    FNAND_TOGGLE_DEBUG_I("model %s",toggle_geometry_p->model);

    geometry_p->bytes_per_page = toggle_geometry_p->byte_per_page;
    geometry_p->spare_bytes_per_page =  toggle_geometry_p->spare_bytes_per_page;
    geometry_p->pages_per_block = toggle_geometry_p->pages_per_block; 
    geometry_p->blocks_per_lun = toggle_geometry_p->blocks_per_lun ;
    geometry_p->num_lun = toggle_geometry_p->lun_count;
    geometry_p->num_pages = (geometry_p->num_lun *
					  geometry_p->blocks_per_lun *
					 geometry_p->pages_per_block);
    geometry_p->num_blocks = (geometry_p->num_lun * geometry_p->blocks_per_lun);
    geometry_p->block_size = (geometry_p->pages_per_block * geometry_p->bytes_per_page);
    geometry_p->device_size = (geometry_p->num_blocks * geometry_p->block_size * geometry_p->bytes_per_page);
    geometry_p->rowaddr_cycles = toggle_geometry_p->addr_cycles & 0xf;
    geometry_p->coladdr_cycles = (toggle_geometry_p->addr_cycles >> 4) & 0xf ;
    geometry_p->hw_ecc_length =  FNandGetEccTotalLength(geometry_p->bytes_per_page,instance_p->config.ecc_strength);
    geometry_p->ecc_offset = geometry_p->spare_bytes_per_page - geometry_p->hw_ecc_length;
    geometry_p->hw_ecc_steps = geometry_p->bytes_per_page  / instance_p->config.ecc_step_size ;
    geometry_p->ecc_step_size = instance_p->config.ecc_step_size;
    FNAND_TOGGLE_DEBUG_D("bytes_per_page %d ", geometry_p->bytes_per_page);               /* Bytes per page */
    FNAND_TOGGLE_DEBUG_D("spare_bytes_per_page %d " ,geometry_p->spare_bytes_per_page) ;  /* Size of spare area in bytes */
    FNAND_TOGGLE_DEBUG_D("pages_per_block %d " , geometry_p->pages_per_block) ;       /* Pages per block */
    FNAND_TOGGLE_DEBUG_D("blocks_per_lun %d " ,geometry_p->blocks_per_lun ) ;        /* Bocks per LUN */
    FNAND_TOGGLE_DEBUG_D("num_lun %d " ,geometry_p->num_lun) ;                /* Total number of LUN */
    FNAND_TOGGLE_DEBUG_D("num_pages %d " , geometry_p->num_pages) ;             /* Total number of pages in device */
    FNAND_TOGGLE_DEBUG_D("num_blocks %d " , geometry_p->num_blocks) ;            /* Total number of blocks in device */
    FNAND_TOGGLE_DEBUG_D("block_size %d " , geometry_p->block_size) ;            /* Size of a block in bytes */
    FNAND_TOGGLE_DEBUG_D("device_size %d " , geometry_p->device_size) ;           /* Total device size in bytes */
    FNAND_TOGGLE_DEBUG_D("rowaddr_cycles %d " , geometry_p->rowaddr_cycles) ;         /* Row address cycles */
    FNAND_TOGGLE_DEBUG_D("coladdr_cycles %d " , geometry_p->coladdr_cycles) ;         /* Column address cycles */
    FNAND_TOGGLE_DEBUG_D("hw_ecc_lengthd %d " , geometry_p->hw_ecc_length) ;         /* 产生硬件ecc校验参数的个数 */
    FNAND_TOGGLE_DEBUG_D("ecc_offset %d " , geometry_p->ecc_offset) ;         /* obb存放硬件ecc校验参数页位置的偏移 */
    FNAND_TOGGLE_DEBUG_D("hw_ecc_steps %d " , geometry_p->hw_ecc_steps) ;         /* number of ECC steps per page */
    FNAND_TOGGLE_DEBUG_D("ecc_step_size %d " , geometry_p->ecc_step_size) ;      /* 进行读写操作时，单次ecc 的步骤的跨度 */


#if 1 /* 此处为了节省测试时间，将blocks_per_lun 的参数设置为32，正式发布的时候删除 */
    geometry_p->bytes_per_page = toggle_geometry_p->byte_per_page;
    geometry_p->spare_bytes_per_page =  toggle_geometry_p->spare_bytes_per_page;
    geometry_p->pages_per_block = toggle_geometry_p->pages_per_block; /* 为了方便bbm 快速测试 */ 
    geometry_p->blocks_per_lun = 32 ;
    geometry_p->num_lun = toggle_geometry_p->lun_count;
    geometry_p->num_pages = (geometry_p->num_lun *
					  geometry_p->blocks_per_lun *
					 geometry_p->pages_per_block);
    geometry_p->num_blocks = (geometry_p->num_lun * geometry_p->blocks_per_lun);
    geometry_p->block_size = (geometry_p->pages_per_block * geometry_p->bytes_per_page);
    geometry_p->device_size = (geometry_p->num_blocks * geometry_p->block_size * geometry_p->bytes_per_page);
    geometry_p->rowaddr_cycles = toggle_geometry_p->addr_cycles & 0xf;
    geometry_p->coladdr_cycles = (toggle_geometry_p->addr_cycles >> 4) & 0xf ;
    geometry_p->hw_ecc_length =  FNandGetEccTotalLength(geometry_p->bytes_per_page,instance_p->config.ecc_strength);
    geometry_p->ecc_offset = geometry_p->spare_bytes_per_page - geometry_p->hw_ecc_length;
    geometry_p->hw_ecc_steps = geometry_p->bytes_per_page  / instance_p->config.ecc_step_size ;
    geometry_p->ecc_step_size = instance_p->config.ecc_step_size;

    /* bbm debug size  */
    FNAND_TOGGLE_DEBUG_E("BBM Debug size is ready");
    FNAND_TOGGLE_DEBUG_D("bytes_per_page %d ", geometry_p->bytes_per_page);               /* Bytes per page */
    FNAND_TOGGLE_DEBUG_D("spare_bytes_per_page %d " ,geometry_p->spare_bytes_per_page) ;  /* Size of spare area in bytes */
    FNAND_TOGGLE_DEBUG_D("pages_per_block %d " , geometry_p->pages_per_block) ;       /* Pages per block */
    FNAND_TOGGLE_DEBUG_D("blocks_per_lun %d " ,geometry_p->blocks_per_lun ) ;        /* Bocks per LUN */
    FNAND_TOGGLE_DEBUG_D("num_lun %d " ,geometry_p->num_lun) ;                /* Total number of LUN */
    FNAND_TOGGLE_DEBUG_D("num_pages %d " , geometry_p->num_pages) ;             /* Total number of pages in device */
    FNAND_TOGGLE_DEBUG_D("num_blocks %d " , geometry_p->num_blocks) ;            /* Total number of blocks in device */
    FNAND_TOGGLE_DEBUG_D("block_size %d " , geometry_p->block_size) ;            /* Size of a block in bytes */
    FNAND_TOGGLE_DEBUG_D("device_size %d " , geometry_p->device_size) ;           /* Total device size in bytes */
    FNAND_TOGGLE_DEBUG_D("rowaddr_cycles %d " , geometry_p->rowaddr_cycles) ;         /* Row address cycles */
    FNAND_TOGGLE_DEBUG_D("coladdr_cycles %d " , geometry_p->coladdr_cycles) ;         /* Column address cycles */
    FNAND_TOGGLE_DEBUG_D("hw_ecc_lengthd %d " , geometry_p->hw_ecc_length) ;         /* 产生硬件ecc校验参数的个数 */
    FNAND_TOGGLE_DEBUG_D("ecc_offset %d " , geometry_p->ecc_offset) ;         /* obb存放硬件ecc校验参数页位置的偏移 */
    FNAND_TOGGLE_DEBUG_D("hw_ecc_steps %d " , geometry_p->hw_ecc_steps) ;         /* number of ECC steps per page */
    FNAND_TOGGLE_DEBUG_D("ecc_step_size %d " , geometry_p->ecc_step_size) ;      /* 进行读写操作时，单次ecc 的步骤的跨度 */
#endif

    /* update cmd addr cycles */
    cmd_format[CMD_READ_PAGE].addr_cycles = geometry_p->rowaddr_cycles + geometry_p->coladdr_cycles;
    cmd_format[CMD_PAGE_PROGRAM].addr_cycles = geometry_p->rowaddr_cycles + geometry_p->coladdr_cycles;
    cmd_format[CMD_BLOCK_ERASE].addr_cycles = geometry_p->rowaddr_cycles ;

    return FT_SUCCESS;
}


/**
 * @name: FNandToggleInit
 * @msg:  Toggle mode interface initialization
 * @note: 
 * @param {FNand} *instance_p is the pointer to the FNand instance.
 * @param {u32} chip_addr is chip address
 * @return {FError} FT_SUCCESS 初始化成功 ，FNAND_NOT_FET_TOGGLE_MODE 初始化toggle 模式错误。
 */
FError FNandToggleInit(FNand *instance_p,u32 chip_addr)
{
    FError ret;
    char id[6];
    FASSERT(instance_p != NULL);
    struct ToggleNandGeometry *toggle_geometry_p;
    /* step 1 .reset nand chip */
    ret = FNandToggleReset(instance_p,chip_addr) ;
    if(ret != FT_SUCCESS)
    {
        FNAND_TOGGLE_DEBUG_E("FNandToggleReset is error");
        return ret;
    }
    
    /* step 2. readid operation 40h */
    ret = FNandToggleReadId(instance_p,0x40,id,sizeof(id),chip_addr);
    if(ret != FT_SUCCESS || strncmp(id,"JEDEC",sizeof(id) - 1))
    {
        FNAND_TOGGLE_DEBUG_E("40H read id is %s ",id);
        return FNAND_NOT_FET_TOGGLE_MODE;
    }

    if(id[5] == 1)
    {
        instance_p->inter_mode[chip_addr] = FNAND_ASYN_SDR;
    }
    else if(id[5] == 2)
    {
        instance_p->inter_mode[chip_addr] = FNAND_TOG_ASYN_DDR;
    }
    else if(id[5] == 4)
    {   
        instance_p->inter_mode[chip_addr] = FNAND_ASYN_SDR;
    }

    FNandTimingInterfaceUpdate(instance_p,chip_addr);

    /* step 3. read device id table */

    ret = FNandToggleReadParamPage(instance_p, NULL, 0, chip_addr);
    if (ret != FT_SUCCESS)
    {
        FNAND_TOGGLE_DEBUG_E("read device id table is error");
        return FNAND_NOT_FET_TOGGLE_MODE;
    }

    /* step 4. device id table parse */
    toggle_geometry_p = (struct ToggleNandGeometry *)instance_p->dma_data_buffer.data_buffer;

    return FNandToggleDetectJedec(instance_p,toggle_geometry_p,&instance_p->nand_geometry[chip_addr]);
}


static FError FNandPageRead(FNand *instance_p,u32 page_addr,u8* buf,u32 page_copy_offset,u32 length, u32 chip_addr)
{
    u8 addr_buf[5] = {0};
    FError ret;
    addr_buf[4] = (page_addr >> 16);
    addr_buf[3] = (page_addr >> 8);
    addr_buf[2] = (page_addr);

    FNandDmaPackData pack_data = 
    {
        .addr_p = addr_buf,
        .addr_length = 5,
        .phy_address =  (uintptr)instance_p->dma_data_buffer.data_buffer,
        .phy_bytes_length = instance_p->nand_geometry[chip_addr].bytes_per_page,
        .chip_addr = chip_addr,
        .contiune_dma  = 0,
    };
    
    FNandDmaPack(&cmd_format[CMD_READ_OPTION_NEW], &instance_p->descriptor[0], &pack_data);
    ret = FNandSendCmd(instance_p, &instance_p->descriptor[0],FNAND_READ_PAGE_TYPE);
    
    if(ret != FT_SUCCESS)
    {
        return FNAND_ERR_OPERATION;
    }

    if(length && buf)
    {
        memcpy(buf,instance_p->dma_data_buffer.data_buffer + page_copy_offset,(length > (pack_data.phy_bytes_length - page_copy_offset))?(pack_data.phy_bytes_length - page_copy_offset):length);
    }

    return FT_SUCCESS;
}

static FError FNandPageWrite(FNand *instance_p,u32 page_addr,u8* buf,u32 page_copy_offset,u32 length, u32 chip_addr)
{
    u8 addr_buf[5] = {0};
    FError ret;
    u32 bytes_per_page = 0;
    addr_buf[4] = (page_addr >> 16);
    addr_buf[3] = (page_addr >> 8);
    addr_buf[2] = (page_addr);
    bytes_per_page = instance_p->nand_geometry[chip_addr].bytes_per_page;
    FNandDmaPackData pack_data =
        {
            .addr_p = addr_buf,
            .addr_length = 5,
            .phy_address = (uintptr)instance_p->dma_data_buffer.data_buffer,
            .phy_bytes_length = bytes_per_page,
            .chip_addr = chip_addr,
            .contiune_dma = 0,
        };

    memcpy(instance_p->dma_data_buffer.data_buffer + page_copy_offset ,buf,((bytes_per_page - page_copy_offset) > length)?length:(bytes_per_page - page_copy_offset));

    FNandDmaPack(&cmd_format[CMD_PAGE_PROGRAM], &instance_p->descriptor[0], &pack_data);
    ret = FNandSendCmd(instance_p, &instance_p->descriptor[0],FNAND_WRITE_PAGE_TYPE);
    
    if(ret != FT_SUCCESS)
    {
        return FNAND_ERR_OPERATION;
    }
    
    // fsleep_microsec(1);

    return FT_SUCCESS;
}

static FError FNandPageWriteHwEcc(FNand *instance_p,u32 page_addr,u8* buf,u32 page_copy_offset,u32 length, u32 chip_addr)
{
    FError ret;
    u32 nand_state = 0;
    u8 addr_buf[5] = {0};
    u32 ecc_offset = 0;
    u32 bytes_per_page = 0;
    u32 spare_bytes_per_page = 0;
    /* read operation */
    addr_buf[2] = page_addr;
	addr_buf[3] = page_addr >> 8;
	addr_buf[4] = page_addr >> 16;

    ecc_offset = instance_p->nand_geometry[chip_addr].ecc_offset;
    bytes_per_page = instance_p->nand_geometry[chip_addr].bytes_per_page;
    spare_bytes_per_page = instance_p->nand_geometry[chip_addr].spare_bytes_per_page;

    FNandDmaPackData pack_data =
        {
            .addr_p = addr_buf,
            .addr_length = 5,
            .phy_address = (uintptr)instance_p->dma_data_buffer.data_buffer,
            .phy_bytes_length = bytes_per_page,
            .chip_addr = chip_addr,
            .contiune_dma = 1,
        };
    memset(instance_p->dma_data_buffer.data_buffer,0xff,bytes_per_page);
    memcpy(instance_p->dma_data_buffer.data_buffer + page_copy_offset, buf, ((bytes_per_page - page_copy_offset)  < length) ? (bytes_per_page - page_copy_offset) : length);

    FNandDmaPack(&cmd_format[CMD_PAGE_PROGRAM_WITH_OTHER],&instance_p->descriptor[0],&pack_data) ;

    /*  Random Data Input */

    /* 写入存储硬件ecc 偏移位置参数 */
    memset(addr_buf,0,sizeof(addr_buf));
    addr_buf[0] = bytes_per_page + ecc_offset;
    addr_buf[1] = (bytes_per_page + ecc_offset) >> 8;
    memset((instance_p->dma_data_buffer.data_buffer + bytes_per_page) ,0xff,spare_bytes_per_page);
    FNandDmaPackData pack_data2 =
        {
            .addr_p = addr_buf,
            .addr_length = 2,
            .phy_address = (uintptr)instance_p->dma_data_buffer.data_buffer + bytes_per_page + ecc_offset,
            .phy_bytes_length = instance_p->nand_geometry[chip_addr].hw_ecc_length,
            .chip_addr = chip_addr,
            .contiune_dma = 0,
        };

    FNandDmaPack(&cmd_format[CMD_COPY_BACK_PROGRAM],&instance_p->descriptor[1],&pack_data2) ;
    ret = FNandSendCmd(instance_p, &instance_p->descriptor[0],FNAND_WRITE_PAGE_TYPE);
    if(ret != FT_SUCCESS)
    {
        return FNAND_ERR_OPERATION;
    }
    // fsleep_microsec(2);

    return FT_SUCCESS;
}



static FError FNandPageReadOOb(FNand *instance_p,u32 page_addr,u8* buf,u32 page_copy_offset,u32 length, u32 chip_addr)
{
    FError ret;
    u8 addr_buf[5] = {0};
    u32 bytes_per_page = 0;
    u32 spare_bytes_per_page = 0;
    bytes_per_page = instance_p->nand_geometry[chip_addr].bytes_per_page ;
    spare_bytes_per_page = instance_p->nand_geometry[chip_addr].spare_bytes_per_page ;

    FNandDmaPackData pack_data =
        {
            .addr_p = addr_buf,
            .addr_length = 5,
            .phy_address = (uintptr)instance_p->dma_data_buffer.data_buffer,
            .phy_bytes_length = spare_bytes_per_page, /* 读取所有的oob 数据 */
            .chip_addr = chip_addr,
            .contiune_dma = 0,
        };

    addr_buf[4] = (page_addr >> 16);
    addr_buf[3] = (page_addr >> 8);
    addr_buf[2] = (page_addr);
    addr_buf[1] = ((bytes_per_page >> 8) & 0xff); /* 从oob 位置读取 */
    addr_buf[0] = (bytes_per_page & 0xff);

    FNandDmaPack(&cmd_format[CMD_READ_OPTION_NEW], &instance_p->descriptor[0], &pack_data);
    ret = FNandSendCmd(instance_p, &instance_p->descriptor[0],FNAND_READ_PAGE_TYPE);
    
    if(ret != FT_SUCCESS)
    {
        return FNAND_ERR_OPERATION;
    }

    if(length && buf)
    {
        memcpy(buf,instance_p->dma_data_buffer.data_buffer + page_copy_offset,(length > (spare_bytes_per_page - page_copy_offset))?(spare_bytes_per_page - page_copy_offset):length);
    }

    return FT_SUCCESS;
}

static FError FNandPageWriteOOb(FNand *instance_p,u32 page_addr,u8* buf,u32 spare_page_offset,u32 length, u32 chip_addr)
{
    FError ret;
    u8 addr_buf[5] = {0};
    u32 bytes_per_page = 0;
    u32 spare_bytes_per_page = 0;

    bytes_per_page = instance_p->nand_geometry[chip_addr].bytes_per_page;
    spare_bytes_per_page = instance_p->nand_geometry[chip_addr].spare_bytes_per_page ;
    memset(instance_p->dma_data_buffer.data_buffer, 0xff, spare_bytes_per_page);

    FNandDmaPackData pack_data =
        {
            .addr_p = addr_buf,
            .addr_length = 5,
            .phy_address = (uintptr)instance_p->dma_data_buffer.data_buffer,
            .phy_bytes_length = (spare_bytes_per_page > length) ? length : spare_bytes_per_page,
            .chip_addr = chip_addr,
            .contiune_dma = 0,
        };

    addr_buf[4] = (page_addr >> 16);
    addr_buf[3] = (page_addr >> 8);
    addr_buf[2] = (page_addr);
    addr_buf[1] = ((bytes_per_page >> 8) & 0xff);
    addr_buf[0] = (bytes_per_page & 0xff);
    
    memcpy(instance_p->dma_data_buffer.data_buffer + spare_page_offset, buf ,((spare_bytes_per_page - spare_page_offset) >length)?length : (spare_bytes_per_page - spare_page_offset) );

    FNandDmaPack(&cmd_format[CMD_PAGE_PROGRAM], &instance_p->descriptor[0], &pack_data);
    ret = FNandSendCmd(instance_p, &instance_p->descriptor[0],FNAND_WRITE_PAGE_TYPE);
    
    if(ret != FT_SUCCESS)
    {
        return FNAND_ERR_OPERATION;
    }

    return FT_SUCCESS ;
}

static FError FNandPageReadHwEcc(FNand *instance_p,u32 page_addr,u8* buf,u32 page_copy_offset,u32 length, u32 chip_addr)
{
    FError ret;
    u32 nand_state = 0;
    u8 addr_buf[5] = {0};
    /* read operation */
    addr_buf[2] = page_addr;
	addr_buf[3] = page_addr >> 8;
	addr_buf[4] = page_addr >> 16;

    FNandDmaPackData pack_data = 
    {
        .addr_p = addr_buf,
        .addr_length = 5,
        .phy_address =  (uintptr)instance_p->dma_data_buffer.data_buffer,
        .phy_bytes_length = instance_p->nand_geometry[chip_addr].bytes_per_page,
        .chip_addr = chip_addr,
        .contiune_dma  = 1,
    };

    FNandDmaPack(&cmd_format[CMD_READ_OPTION_NEW],&instance_p->descriptor[0],&pack_data) ;

    /* Random Data Output */
    memset(addr_buf,0,sizeof(addr_buf));
    /* 读取存储硬件ecc 偏移位置参数 */
    addr_buf[0] = instance_p->nand_geometry[chip_addr].bytes_per_page + instance_p->nand_geometry[chip_addr].ecc_offset; 
    addr_buf[1] = (instance_p->nand_geometry[chip_addr].bytes_per_page + instance_p->nand_geometry[chip_addr].ecc_offset) >> 8;

    FNandDmaPackData pack_data2 =
    {
        .addr_p = addr_buf,
        .addr_length = 2,
        .phy_address = (uintptr)instance_p->dma_data_buffer.data_buffer + instance_p->nand_geometry[chip_addr].bytes_per_page ,
        .phy_bytes_length = instance_p->nand_geometry[chip_addr].hw_ecc_length,
        .chip_addr = chip_addr,
        .contiune_dma = 0,
    };

    FNandDmaPack(&cmd_format[CMD_RANDOM_DATA_OUT],&instance_p->descriptor[1],&pack_data2) ;
    ret = FNandSendCmd(instance_p, &instance_p->descriptor[0],FNAND_READ_PAGE_TYPE);
    if(ret != FT_SUCCESS)
    {
        return FNAND_ERR_OPERATION;
    }

    nand_state = FNAND_READREG(instance_p->config.base_address,FNAND_STATE_OFFSET) ; 

    if(nand_state & FNAND_STATE_ECC_ERROVER_OFFSET)
    {
        FNAND_TOGGLE_DEBUG_E("FNAND_STATE_ECC_ERROVER %x ,page is %x \n",page_addr) ;
        return  FNAND_ERR_READ_ECC ;
    }
    else if(nand_state & FNAND_STATE_ECC_ERR_OFFSET)
    {
        s32 correct_num; 
        FNAND_TOGGLE_DEBUG_W("FNAND ecc correct is in \r\n");
        correct_num = FNandCorrectEcc(instance_p->config.base_address,instance_p->nand_geometry[chip_addr].ecc_step_size,
                        instance_p->nand_geometry[chip_addr].hw_ecc_steps,instance_p->dma_data_buffer.data_buffer,
                        instance_p->nand_geometry[chip_addr].bytes_per_page);
        
        if(correct_num < 0 )
        {
            return FNAND_ERR_READ_ECC;
        }

        FNAND_TOGGLE_DEBUG_W("FNAND_STATE_ECC_ERR %x ,page is %x \n",page_addr) ;
    }

    if(length && buf)
    {
        memcpy(buf,instance_p->dma_data_buffer.data_buffer,(length > (pack_data.phy_bytes_length - page_copy_offset))?(pack_data.phy_bytes_length - page_copy_offset):length);
    }

    return FT_SUCCESS;
}

FError FNandToggleReadPageRaw(FNand *instance_p,FNandOpData *op_data_p)
{
    FASSERT(instance_p != NULL);
    FASSERT(op_data_p != NULL);
    FError ret;
    ret = FNandPageRead(instance_p, op_data_p->page_addr, op_data_p->page_buf, op_data_p->page_offset, op_data_p->page_length, op_data_p->chip_addr);

    if(ret != FT_SUCCESS)
    {
        FNAND_TOGGLE_DEBUG_E("%s,FNandPageRead is error %x",__func__,ret);
        return ret;
    }

    if(op_data_p->obb_required)
    {
        ret = FNandPageReadOOb(instance_p,op_data_p->page_addr,op_data_p->oob_buf,op_data_p->oob_offset,op_data_p->oob_length,op_data_p->chip_addr);

        if(ret != FT_SUCCESS)
        {
            FNAND_TOGGLE_DEBUG_E("%s,FNandPageReadOOb is error %x",__func__,ret);
            return ret;
        }
    }

    return FT_SUCCESS;
}

FError FNandToggleReadPageHwEcc(FNand *instance_p,FNandOpData *op_data_p)
{
    FASSERT(instance_p != NULL);
    FASSERT(op_data_p != NULL);
    FError ret;
    FNandConfig *config_p;
    config_p = &instance_p->config;
    FNandEnableHwEcc(config_p->base_address);
    ret =FNandPageReadHwEcc(instance_p,op_data_p->page_addr,op_data_p->page_buf,op_data_p->page_offset, op_data_p->page_length, op_data_p->chip_addr);
    FNandDisableHwEcc(config_p->base_address);

    if(ret != FT_SUCCESS)
    {
        FNAND_TOGGLE_DEBUG_E("%s,FNandPageReadHwEcc is error %x",__func__,ret);
        return ret;
    }


    if(op_data_p->obb_required)
    {
        ret = FNandPageReadOOb(instance_p,op_data_p->page_addr,op_data_p->oob_buf,op_data_p->oob_offset,op_data_p->oob_length,op_data_p->chip_addr);
        if(ret != FT_SUCCESS)
        {
            FNAND_TOGGLE_DEBUG_E("%s,FNandPageReadOOb is error %x",__func__,ret);
            return ret;
        }
    }

    return  FT_SUCCESS;
}

FError FNandToggleWritePageRaw(FNand *instance_p,FNandOpData *op_data_p)
{
    FASSERT(instance_p != NULL);
    FASSERT(op_data_p != NULL);
    FError ret;
    if(op_data_p->obb_required)
    {
        ret = FNandPageWriteOOb(instance_p,op_data_p->page_addr,op_data_p->oob_buf,op_data_p->oob_offset,op_data_p->oob_length,op_data_p->chip_addr);
        
        if(ret != FT_SUCCESS)
        {
            FNAND_TOGGLE_DEBUG_E("%s,FNandPageWriteOOb is error %x",__func__,ret);
            return ret;
        }
    }

    ret = FNandPageWrite(instance_p, op_data_p->page_addr, op_data_p->page_buf,op_data_p->page_offset, op_data_p->page_length, op_data_p->chip_addr);

    if(ret != FT_SUCCESS)
    {
        FNAND_TOGGLE_DEBUG_E("%s,FNandPageWrite is error %x",__func__,ret);
        return ret;
    }

    return FT_SUCCESS;
}


FError FNandToggleWritePageRawHwEcc(FNand *instance_p,FNandOpData *op_data_p)
{
    FError ret;
    FNandConfig *config_p;
    FASSERT(instance_p != NULL);
    FASSERT(op_data_p != NULL);
    config_p = &instance_p->config;
    if(op_data_p->obb_required)
    {
        ret = FNandPageWriteOOb(instance_p,op_data_p->page_addr,op_data_p->oob_buf,op_data_p->oob_offset,op_data_p->oob_length,op_data_p->chip_addr);
        
        if(ret != FT_SUCCESS)
        {
            FNAND_TOGGLE_DEBUG_E("%s,FNandPageWriteOOb is error %x",__func__,ret);
            return ret;
        }
    }
    FNandEnableHwEcc(config_p->base_address);
    ret = FNandPageWriteHwEcc(instance_p, op_data_p->page_addr, op_data_p->page_buf,op_data_p->page_offset, op_data_p->page_length, op_data_p->chip_addr);
    FNandDisableHwEcc(config_p->base_address);

    if(ret != FT_SUCCESS)
    {
        FNAND_TOGGLE_DEBUG_E("%s,FNandPageWrite is error %x",__func__,ret);
        return ret;
    }

    return FT_SUCCESS;
}


FError FNandToggleOObRead(FNand *instance_p,FNandOpData *op_data_p)
{
    FASSERT(instance_p != NULL);
    FASSERT(op_data_p != NULL);
    FError ret;
    FNandConfig *config_p;
    config_p = &instance_p->config;

    ret = FNandPageReadOOb(instance_p,op_data_p->page_addr,op_data_p->oob_buf,op_data_p->oob_offset,op_data_p->oob_length,op_data_p->chip_addr);
    if(ret != FT_SUCCESS)
    {
        FNAND_TOGGLE_DEBUG_E("%s,FNandPageReadOOb is error %x",__func__,ret);
        return ret;
    }

    return FT_SUCCESS;
}



FError FNandToggleOObWrite(FNand *instance_p,FNandOpData *op_data_p)
{

    FASSERT(instance_p != NULL);
    FASSERT(op_data_p != NULL);
    FError ret;

    ret = FNandPageWriteOOb(instance_p,op_data_p->page_addr,op_data_p->oob_buf,op_data_p->oob_offset,op_data_p->oob_length,op_data_p->chip_addr);
    if(ret != FT_SUCCESS)
    {
        FNAND_TOGGLE_DEBUG_E("%s,FNandPageWriteOOb is error %x",__func__,ret);
        return ret;
    }
}


void FNandToggleFuncRegister(FNand *instance_p)
{
    FASSERT(instance_p != NULL);
    instance_p->write_p = FNandToggleWritePageRaw ;
    instance_p->read_p  = FNandToggleReadPageRaw ;
    instance_p->erase_p = FNandToggleEraseBlock ;
    instance_p->write_hw_ecc_p = FNandToggleWritePageRawHwEcc ;
    instance_p->read_hw_ecc_p = FNandToggleReadPageHwEcc ;
    instance_p->write_oob_p = FNandToggleOObWrite;
    instance_p->read_oob_p = FNandToggleOObRead;
}