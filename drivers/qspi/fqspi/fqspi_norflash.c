/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-20 08:13:54
 * @LastEditTime: 2021-11-12 11:01:38
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.1    wangxiaodong  2021.11.12  re-construct
 */
#include <string.h>
#include "kernel.h"
#include "ft_assert.h"
#include "fqspi_norflash.h"
#include "fqspi_hw.h"
#include "fsleep.h"


/*
 * @name: FQspiNorFlashReset
 * @msg:  qspi norflash soft reset, FQSPI_CMD_ENABLE_RESET and FQSPI_CMD_RESET.
 * @param {FQspiCtrl} *instance_p FQSPI驱动控制数据
 * @return 错误码信息，FQSPI_SUCCESS 表示复位成功，其它返回值表示复位失败
 */
static FError FQspiNorFlashReset(FQspiCtrl *pctrl)
{
    FT_ASSERTZERONUM(pctrl);
    FError ret = FQSPI_SUCCESS;
    ret |= FQspiWriteReg(pctrl, FQSPI_CMD_ENABLE_RESET, NULL, 0);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("failed to enable reset, test result 0x%x\r\n", ret);
        return ret;
    }
    ret |= FQspiWriteReg(pctrl, FQSPI_CMD_RESET, NULL, 0);
    if (FQSPI_SUCCESS != ret)
    {
        FQSPI_ERROR("failed to reset, test result 0x%x\r\n", ret);
        return ret;
    }

    return ret;
}

/*
 * @name: FQspiCfgInitialize
 * @msg:  Initializes a specific instance such that it is ready to be used.
 * @param {FQspiCtrl} *instance_p FQSPI驱动控制数据
 * @param {FQspiConfig} *config_p FQSPI驱动配置数据
 * @return 错误码信息，FQSPI_SUCCESS 表示初始化成功，其它返回值表示初始化失败
 */
FError FQspiCfgInitialize(FQspiCtrl *pctrl, const FQspiConfig *input_config_p)
{
	FT_ASSERTZERONUM(pctrl && input_config_p);

	FError ret = FQSPI_SUCCESS;
	/*
	* If the device is started, disallow the initialize and return a Status
	* indicating it is started.  This allows the user to de-initialize the device
	* and reinitialize, but prevents a user from inadvertently
	* initializing.
	*/
	if (FT_COMPONENT_IS_READY == pctrl->is_ready)
	{
		FQSPI_WARN("device is already initialized!!!");
	}

    /*Set default values and configuration data */	
	FQspiDeInitialize(pctrl);

	pctrl->config = *input_config_p;

     /* set flash num and flash capacity */
    FQspiSetCapacityAndNum(pctrl);
	pctrl->is_ready = FT_COMPONENT_IS_READY;

	return ret;
}

/**
 * @name: FQspiDeInitialize
 * @msg: DeInitialization function for the device instance
 * @param {FQspiCtrl} *instance_p FQSPI驱动控制数据
 * @return {*}
 */
void FQspiDeInitialize(FQspiCtrl *pctrl)
{
	FT_ASSERTNONERETURN(pctrl);

	pctrl->is_ready = 0;
	memset(pctrl, 0, sizeof(*pctrl));

	return;
}

/**
 * @name: FQspiNorFlashReadId
 * @msg: Read JeDev id (for cmd FQSPI_FLASH_CMD_RDID 0x9F)
 * @param {FQspiCtrl} *pctrl FQSPI驱动控制数据
 * @param {u8} *buf 读缓存，存储读到的id
 * @param {size_t} len 要读取的buf长度
 * @return 错误码信息，FQSPI_SUCCESS 表示寄存器读取成功，其它返回值表示寄存器读取失败
 */
static FError FQspiNorFlashReadId(FQspiCtrl *pctrl, u8 *buf, size_t len)
{
    FT_ASSERTZERONUM(pctrl && buf);
    FError ret = FQSPI_SUCCESS;
    u32 cmd_reg = 0; 

    uintptr base_addr = pctrl->config.base_addr;

    cmd_reg |= FQSPI_CMD_PORT_CMD_MASK & FQSPI_CMD_PORT_CMD(FQSPI_FLASH_CMD_RDID);

    /* data transfer and use buffer */
    cmd_reg |= FQSPI_CMD_PORT_DATA_TRANS(0x1) | FQSPI_CMD_PORT_P_BUFFER(0x1);

    cmd_reg |= FQSPI_CMD_PORT_CLK_SEL_MASK & FQSPI_CMD_PORT_CLK_SEL(pctrl->config.clk_div);

    cmd_reg |= FQSPI_CMD_PORT_CS_MASK & FQSPI_CMD_PORT_CS(pctrl->config.channel);
        
    FQSPI_CMD_WRITE(base_addr, cmd_reg);
    FQSPI_LD_WRITE(base_addr, 0x0);
    ret |= FQspiGetLdPortData(base_addr, buf, len);
    return ret;
}

/**
 * @name: FQspiNorFlashReadSr1
 * @msg: Read SR1V (for cmd FQSPI_FLASH_CMD_RDSR1 0x05)
 * @param {FQspiCtrl} *pctrl FQSPI驱动控制数据
 * @param {u8} *buf 读缓存，存储读到的state寄存器值
 * @param {size_t} len 要读取的buf长度
 * @return 错误码信息，FQSPI_SUCCESS 表示寄存器读取成功，其它返回值表示寄存器读取失败
 */
static FError FQspiNorFlashReadSr1(FQspiCtrl *pctrl, u8 *buf, size_t len)
{
    FT_ASSERTZERONUM(pctrl && buf);
    FError ret = FQSPI_SUCCESS;
    u32 cmd_reg = 0;
    uintptr base_addr = pctrl->config.base_addr;
    u8 sr1_v = 0;

    cmd_reg |= FQSPI_CMD_PORT_CMD_MASK & FQSPI_CMD_PORT_CMD(FQSPI_FLASH_CMD_RDSR1);

    cmd_reg |= FQSPI_CMD_PORT_DATA_TRANS(0x1);

    /* read data num */
    cmd_reg |= FQSPI_CMD_PORT_RW_NUM_MASK & FQSPI_CMD_PORT_RW_NUM(len);

    cmd_reg |= FQSPI_CMD_PORT_CLK_SEL_MASK & FQSPI_CMD_PORT_CLK_SEL(pctrl->config.clk_div);

    cmd_reg |= FQSPI_CMD_PORT_CS_MASK & FQSPI_CMD_PORT_CS(pctrl->config.channel);
    
    FQSPI_CMD_WRITE(base_addr, cmd_reg);

    FQSPI_LD_WRITE(base_addr, 0x0);  

    ret |= FQspiGetLdPortData(base_addr, buf, len);

    return ret;
}

/**
 * @name: FQspiReadReg
 * @msg: Read Qspi register value
 * @param {FQspiCtrl} *pctrl FQSPI驱动控制数据
 * @param {u8} command 读寄存器的指令
 * @param {u8} *buf 读缓存，存储读到的寄存器值
 * @param {size_t} len 要读取的buf长度
 * @return 错误码信息，FQSPI_SUCCESS 表示寄存器读取成功，其它返回值表示寄存器读取失败
 */
FError FQspiReadReg(FQspiCtrl *pctrl, u8 command, u8 *buf, size_t len)
{
    FT_ASSERTZERONUM(pctrl && buf);
    FError ret = FQSPI_SUCCESS;
    u32 cmd_reg = 0;
    uintptr base_addr = pctrl->config.base_addr;

    if (FT_COMPONENT_IS_READY != pctrl->is_ready)
    {
        FQSPI_ERROR("Nor flash not ready !!!");
        ret |= FQSPI_NOT_READY;
        return ret;
    }

    switch (command)
    {
    case FQSPI_FLASH_CMD_RDID:
        ret = FQspiNorFlashReadId(pctrl, buf, len);
        return ret;
        break;
    case FQSPI_FLASH_CMD_RDSR1:
        ret = FQspiNorFlashReadSr1(pctrl, buf, len);
        return ret;
        break;
    default:
        break;
    }

    cmd_reg |= FQSPI_CMD_PORT_CMD_MASK & FQSPI_CMD_PORT_CMD(command);

     /* data transfer and use buffer */
    cmd_reg |= FQSPI_CMD_PORT_DATA_TRANS(0x1) | FQSPI_CMD_PORT_P_BUFFER(0x1);

    cmd_reg |= FQSPI_CMD_PORT_CLK_SEL_MASK & FQSPI_CMD_PORT_CLK_SEL(pctrl->config.clk_div);

    cmd_reg |= FQSPI_CMD_PORT_CS_MASK & FQSPI_CMD_PORT_CS(pctrl->config.channel);

    FQSPI_CMD_WRITE(base_addr, cmd_reg);

    FQSPI_LD_WRITE(base_addr, 0);

    /* read ld port data */
    ret |= FQspiGetLdPortData(base_addr, buf, len);
    return ret;
}

static FError FQspiNorFlashReadSfdp(FQspiCtrl *pctrl, u32 command, u32 addr, u8 *buf, size_t len)
{
    FT_ASSERTZERONUM(pctrl && buf);
    FError ret = FQSPI_SUCCESS;
    u32 cmd_reg = 0;
    uintptr base_addr = pctrl->config.base_addr;

    /* set cmd region, command */
    cmd_reg |= FQSPI_CMD_PORT_CMD_MASK & FQSPI_CMD_PORT_CMD(command);

    /* addr and data transfer, use buffer */
    cmd_reg |= FQSPI_CMD_PORT_DATA_TRANS(0x1) | FQSPI_CMD_PORT_P_BUFFER(0x1) | FQSPI_CMD_PORT_CMD_ADDR(0x1);

    cmd_reg |= FQSPI_CMD_PORT_CLK_SEL_MASK & FQSPI_CMD_PORT_CLK_SEL(pctrl->config.clk_div);

    cmd_reg |= FQSPI_CMD_PORT_CS_MASK & FQSPI_CMD_PORT_CS(pctrl->config.channel);

    /* write cmd port register */
    FQSPI_CMD_WRITE(base_addr, cmd_reg);

    /* write addr port register */
    FQSPI_CMD_ADDR_WRITE(base_addr, addr);

    /* write ld port register */
    FQSPI_LD_WRITE(base_addr, 0x0);

    /* read ld port data */
    ret |= FQspiGetLdPortData(base_addr, buf, len);

    return ret;
}

/**
 * @name: NorFlashMemcpy
 * @msg: same as memcpy, norflash qspi support read lenght align by 4, this 
 *      function handle those buffer not aligned by 4-byts
 * @return {*}
 * @param {void} *dst
 * @param {void} *src
 * @param {size_t} len
 */
size_t FQspiNorFlashMemcpy(FQspiCtrl *pctrl, void *dst, void *src, size_t len)
{
    /* addr of copy dst or src might be zero */
    FT_ASSERTZERONUM(dst && src);
    FT_ASSERTZERONUM(pctrl);
    size_t loop = 0;
    intptr src_addr = (intptr)src; /* conver to 32/64 bit addr */
    intptr dst_addr = (intptr)dst;
    const size_t cnt = len / 4;    /* cnt number of 4-bytes need copy  */
    const size_t remain = len % 4; /* remain number of 1-byte not aligned */
    u8 align_buf[4];
    size_t copy_len = 0;

    if (FT_COMPONENT_IS_READY != pctrl->is_ready)
    {
        FQSPI_ERROR("Nor flash not ready !!!");
        return 0;
    }

    if (0 == len)
    {
        return 0;
    }

    if (IS_ALIGNED(src_addr, 4)) /* if copy src is aligned by 4 bytes */
    {
        
        /* read 4-bytes aligned buf part */
        for (loop = 0; loop < cnt; loop++)
        {
            *(u32 *)dst_addr = *(volatile u32 *)(src_addr);
            src_addr += 4;
            dst_addr += 4;
        }
        copy_len += (loop << 2);

        if (remain > 0)
        {
            *(u32 *)align_buf = *(volatile u32 *)(src_addr);
        }

        /* read remain un-aligned buf byte by byte */
        for (loop = 0; loop < remain; loop++)
        {
            *(u8 *)dst_addr = align_buf[loop];
            dst_addr += 1;
        }
        copy_len += loop;

    }
    else /* if copy src is not aligned */
    {
        /* read byte by byte */
        for (loop = 0; loop < len; loop++)
        {
            *(u8 *)dst_addr = *(volatile u8 *)(src_addr);
            dst_addr += 1;
            src_addr += 1;
        }
        copy_len += loop;

    }

    return copy_len;
}

/**
 * @name: FQspiNorFlashRead
 * @msg:  读norflash数据 
 * @param {FQspiCtrl} *pctrl FQSPI驱动控制数据
 * @param {u8} command 读flash数据的指令，具体参见flash手册
 * @param {u32} chip_addr 读数据的起始地址
 * @param {u8} *buf 读缓存，存储读到的数据
 * @param {size_t} len 要读取的buf长度
 * @return 错误码信息，FQSPI_SUCCESS 表示读取数据成功，其它返回值表示读取失败
 */
FError FQspiNorFlashRead(FQspiCtrl *pctrl, u8 command , u32 chip_addr, u8 *buf, size_t len)
{
    FT_ASSERTZERONUM(pctrl && buf);
    FError ret = FQSPI_SUCCESS;
    u32 rd_cfg = 0;
    u32 addr = chip_addr + pctrl->config.channel * pctrl->flash_size;
    uintptr base_addr = pctrl->config.base_addr;

    u8 cr1_v = 0;
    u8 sr1_v = 0;

    /* make config register1 bit1 quad */
    u8 wrr_buf[2] = {0x0, 0x02};

    if (FT_COMPONENT_IS_READY != pctrl->is_ready)
    {
        FQSPI_ERROR("Nor flash not ready !!!");
        ret |= FQSPI_NOT_READY;
        return ret;
    }

    /* set cmd region, command */
    rd_cfg |= FQSPI_RD_CFG_CMD_MASK & FQSPI_RD_CFG_CMD(command);

    /* read buffer */
    rd_cfg |= FQSPI_RD_CFG_D_BUFFER(0x1);

    rd_cfg |= FQSPI_RD_CFG_SCK_SEL_MASK & FQSPI_RD_CFG_SCK_SEL(pctrl->config.clk_div);

    /* read trans_protocol */
    if(pctrl->config.flash_state == FQSPI_READ_STATE_QUAD)
    {
         FQSPI_INFO("copy from 0x%p to 0x%p, len 0x%d",
              (void *)(pctrl->config.mem_start + addr),
              buf,
              len);

        /* 4字节对齐拷贝 */
        FQspiNorFlashMemcpy(pctrl, buf, (void *)(pctrl->config.mem_start + addr), len);

        /* 不对齐拷贝 */
        return ret;
    }

    /* read addr_sel */
    rd_cfg &= ~FQSPI_RD_CFG_ADDR_SEL_MASK;
    switch (command)
    {
    case FQSPI_FLASH_CMD_READ:
        rd_cfg |= FQSPI_RD_CFG_ADDR_SEL(FQSPI_ADDR_SEL_3);
        rd_cfg &= ~FQSPI_RD_CFG_TRANSFER_MASK;
        rd_cfg |= FQSPI_RD_CFG_TRANSFER_MASK & FQSPI_RD_CFG_TRANSFER(FQSPI_TRANSFER_1_1_1);
        break;

    case FQSPI_FLASH_CMD_4READ:
        rd_cfg |= FQSPI_RD_CFG_ADDR_SEL(FQSPI_ADDR_SEL_4);
        rd_cfg &= ~FQSPI_RD_CFG_TRANSFER_MASK;
        rd_cfg |= FQSPI_RD_CFG_TRANSFER_MASK & FQSPI_RD_CFG_TRANSFER(FQSPI_TRANSFER_1_1_1);
        break;

    case FQSPI_FLASH_CMD_FAST_READ:
        rd_cfg |= FQSPI_RD_CFG_ADDR_SEL(FQSPI_ADDR_SEL_3);
        rd_cfg |= FQSPI_RD_CFG_LATENCY(0x1);
        rd_cfg &= ~FQSPI_RD_CFG_DUMMY_MASK;
        rd_cfg |= FQSPI_RD_CFG_DUMMY(0x7);
        rd_cfg &= ~FQSPI_RD_CFG_TRANSFER_MASK;
        rd_cfg |= FQSPI_RD_CFG_TRANSFER_MASK & FQSPI_RD_CFG_TRANSFER(FQSPI_TRANSFER_1_1_1);
        break;

    case FQSPI_FLASH_CMD_4FAST_READ:
        rd_cfg |= FQSPI_RD_CFG_ADDR_SEL(FQSPI_ADDR_SEL_4);
        rd_cfg |= FQSPI_RD_CFG_LATENCY(0x1);
        rd_cfg &= ~FQSPI_RD_CFG_DUMMY_MASK;
        rd_cfg |= FQSPI_RD_CFG_DUMMY(0x7);
        rd_cfg &= ~FQSPI_RD_CFG_TRANSFER_MASK;
        rd_cfg |= FQSPI_RD_CFG_TRANSFER_MASK & FQSPI_RD_CFG_TRANSFER(FQSPI_TRANSFER_1_1_1);
        break;   

    case FQSPI_FLASH_CMD_QIOR:
        rd_cfg |= FQSPI_RD_CFG_ADDR_SEL(FQSPI_ADDR_SEL_3);
        rd_cfg |= FQSPI_RD_CFG_LATENCY(0x1);
        rd_cfg &= ~FQSPI_RD_CFG_DUMMY_MASK;
        rd_cfg |= FQSPI_RD_CFG_DUMMY(0x7);
        rd_cfg &= ~FQSPI_RD_CFG_TRANSFER_MASK;
        rd_cfg |= FQSPI_RD_CFG_TRANSFER_MASK & FQSPI_RD_CFG_TRANSFER(FQSPI_TRANSFER_1_4_4);

        rd_cfg |= FQSPI_RD_CFG_MODE_BYTE(0x1);
        rd_cfg |= FQSPI_RD_CFG_CMD_SIGN(FQSPI_QUAD_READ_MODE_CMD);

        /* set SR1V and CR1V */
        FQspiEnableWrite(pctrl);

        /* set mode */
        FQSPI_MODE_CFG_WRITE(base_addr, FQSPI_QUAD_READ_MODE_SET);
        
        /* use wrr write config register 1 */ 
        ret = FQspiWriteReg(pctrl, FQSPI_FLASH_CMD_WRR, wrr_buf, sizeof(wrr_buf));
        if (FQSPI_SUCCESS != ret)
        {
            FQSPI_ERROR("failed to write cmd wrr, test result 0x%x", ret);
            return 0;
        }
        pctrl->config.flash_state = FQSPI_READ_STATE_QUAD;
        break;

    case FQSPI_FLASH_CMD_4QIOR:
        rd_cfg |= FQSPI_RD_CFG_ADDR_SEL(FQSPI_ADDR_SEL_4);
        rd_cfg |= FQSPI_RD_CFG_LATENCY(0x1);
        rd_cfg &= ~FQSPI_RD_CFG_DUMMY_MASK;
        rd_cfg |= FQSPI_RD_CFG_DUMMY(0x7);
        rd_cfg &= ~FQSPI_RD_CFG_TRANSFER_MASK;
        rd_cfg |= FQSPI_RD_CFG_TRANSFER_MASK & FQSPI_RD_CFG_TRANSFER(FQSPI_TRANSFER_1_4_4);

        rd_cfg |= FQSPI_RD_CFG_MODE_BYTE(0x1);

        rd_cfg |= FQSPI_RD_CFG_CMD_SIGN(FQSPI_QUAD_READ_MODE_CMD);

        /* set SR1V and CR1V */
        FQspiEnableWrite(pctrl);

        /* set mode */
        FQSPI_MODE_CFG_WRITE(base_addr, FQSPI_QUAD_READ_MODE_SET);

        /* use wrr write config register 1 */ 
        ret |= FQspiWriteReg(pctrl, FQSPI_FLASH_CMD_WRR, wrr_buf, sizeof(wrr_buf));
        if (FQSPI_SUCCESS != ret)
        {
            printf("failed to write cmd wrr, test result 0x%x\r\n", ret);
            return 0;
        }
        pctrl->config.flash_state = FQSPI_READ_STATE_QUAD;
        break;

    case FQSPI_FLASH_CMD_QOR:
        rd_cfg |= FQSPI_RD_CFG_ADDR_SEL(FQSPI_ADDR_SEL_3);
        rd_cfg |= FQSPI_RD_CFG_LATENCY(0x1);
        rd_cfg &= ~FQSPI_RD_CFG_DUMMY_MASK;
        rd_cfg |= FQSPI_RD_CFG_DUMMY(0x7);
        rd_cfg &= ~FQSPI_RD_CFG_TRANSFER_MASK;
        rd_cfg |= FQSPI_RD_CFG_TRANSFER_MASK & FQSPI_RD_CFG_TRANSFER(FQSPI_TRANSFER_1_1_4);
        break;
    
    case FQSPI_FLASH_CMD_4QOR:
        rd_cfg |= FQSPI_RD_CFG_ADDR_SEL(FQSPI_ADDR_SEL_4);
        rd_cfg |= FQSPI_RD_CFG_LATENCY(0x1);
        rd_cfg &= ~FQSPI_RD_CFG_DUMMY_MASK;
        rd_cfg |= FQSPI_RD_CFG_DUMMY(0x7);
        rd_cfg &= ~FQSPI_RD_CFG_TRANSFER_MASK;
        rd_cfg |= FQSPI_RD_CFG_TRANSFER_MASK & FQSPI_RD_CFG_TRANSFER(FQSPI_TRANSFER_1_1_4);
        break;

    case FQSPI_FLASH_CMD_SFDP:
        rd_cfg |= FQSPI_RD_CFG_ADDR_SEL(FQSPI_ADDR_SEL_3);
        ret |= FQspiNorFlashReadSfdp(pctrl, command, addr, buf, len);
        return ret;
        break;
    default:
        ret |= FQSPI_NOT_SUPPORT;
        return ret;
        break;
    }

    FQSPI_INFO("read 0x04 cfg : 0x%lx", rd_cfg);
    FQSPI_RD_CFG_WRITE(base_addr, rd_cfg);

    FQSPI_INFO("copy from 0x%p to 0x%p, len 0x%d",
              (void *)(pctrl->config.mem_start + addr),
              buf,
              len);

    /* 4字节对齐拷贝 */
    FQspiNorFlashMemcpy(pctrl, buf, (void *)(pctrl->config.mem_start + addr), len);

    /* 不对齐拷贝 */
    return ret;
}

/**
 * @name: FQspiNorFlashWrite
 * @msg:  写norflash数据 
 * @param {FQspiCtrl} *pctrl FQSPI驱动控制数据
 * @param {u8} command 写flash数据的指令，具体参见flash手册
 * @param {u32} chip_addr 写数据的起始地址
 * @param {u8} *buf 写缓存，存储要写入的数据
 * @param {size_t} len 要写取的buf长度
 * @return 错误码信息，FQSPI_SUCCESS 表示写入成功，其它返回值表示写入失败
 */
FError FQspiNorFlashWrite(FQspiCtrl *pctrl, u8 command, u32 chip_addr, const u8 *buf, size_t len)
{
    FT_ASSERTZERONUM(pctrl && buf);
    FError ret = FQSPI_SUCCESS;
    u32 wr_cfg = 0;
    u32 loop = 0;
    const u32 mask = (u32)GENMASK(1, 0);
    u32 addr = chip_addr + pctrl->config.channel * pctrl->flash_size;
    uintptr base_addr = pctrl->config.base_addr;
    u8 tmp[8] = {0};

    if (FT_COMPONENT_IS_READY != pctrl->is_ready)
    {
        FQSPI_ERROR("Nor flash not ready !!!");
        ret |= FQSPI_NOT_READY;
        return ret;
    }

    if (mask & addr)
    {
        FQSPI_ERROR("nor flash write addr (0x%lx) not allgined !!!", addr);
        return FQSPI_NOT_ALLIGN;
    }

    /* norflash write enable */
    FQspiEnableWrite(pctrl);

     /* set cmd region, command */
    wr_cfg |= FQSPI_WR_CFG_CMD_MASK & FQSPI_WR_CFG_CMD(command);

     /* set rw_num region, 0x01: 2 bytes */
    wr_cfg |= FQSPI_WR_CFG_MODE(0x1);

    wr_cfg |= FQSPI_WR_CFG_WAIT(0x1);

     /* set sck_sel region, clk_div */
    wr_cfg |= FQSPI_WR_CFG_SCK_SEL_MASK &&
             FQSPI_WR_CFG_SCK_SEL(pctrl->config.clk_div);

     /* clear addr select bit */
    wr_cfg &= ~FQSPI_WR_CFG_ADDRSEL_MASK;

    /* set addr_sel region, FQSPI_ADDR_SEL_3 or FQSPI_ADDR_SEL_4 */
    switch (command)
    {
    case FQSPI_FLASH_CMD_PP:
    case FQSPI_FLASH_CMD_QPP:
        wr_cfg |= FQSPI_WR_CFG_ADDRSEL(FQSPI_ADDR_SEL_3);
        break;
    case FQSPI_FLASH_CMD_4PP:
    case FQSPI_FLASH_CMD_4QPP:
        wr_cfg |= FQSPI_WR_CFG_ADDRSEL(FQSPI_ADDR_SEL_4);
        break;
    default:
        ret |= FQSPI_NOT_SUPPORT;
        return ret;
        break;
    }

    /*write wr_cfg to Write buffer flush register 0x08 */
    FQSPI_WR_CFG_WRITE(base_addr, wr_cfg);

    /* write alligned data into memory space */
    for (loop = 0; loop < (len >> 2); loop++)
    {
        FQSPI_DAT_WRITE(pctrl->config.mem_start + addr + 4 * loop,
                       *(u32 *)(buf + 4 * loop));
    }

    /* write not alligned data into memory space */
    if (len & mask)
    {
        addr = addr + (len & ~mask);
        // ret |= FQspiNorFlashRead(pctrl, FQSPI_FLASH_CMD_READ, addr, &tmp[0], 4);
        memcpy(tmp, buf + (len & ~mask), len & mask);
        FQSPI_DAT_WRITE(pctrl->config.mem_start + addr, *(u32 *)(tmp));
    }

    /* flush buffer data to norflash */
    FQSPI_FLUSH(base_addr);
    ret |= FQspiWaitForCmd(pctrl);

    return ret;
}

/* norflash erase */
FError FQspiNorFlashErase(FQspiCtrl *pctrl, u8 command, u32 offset)
{
    FT_ASSERTZERONUM(pctrl);
    FError ret = FQSPI_SUCCESS;
    u32 cmd_reg = 0;
    uintptr base_addr = pctrl->config.base_addr;

    if (FT_COMPONENT_IS_READY != pctrl->is_ready)
    {
        FQSPI_ERROR("Nor flash not ready !!!");
        ret |= FQSPI_NOT_READY;
        return ret;
    }

    /* norflash write enable */
    FQspiEnableWrite(pctrl);

    /* set cmd region, command */
    cmd_reg |= FQSPI_CMD_PORT_CMD_MASK & FQSPI_CMD_PORT_CMD(command);

    /* set sck_sel region, clk_div */
    cmd_reg |= FQSPI_CMD_PORT_CLK_SEL_MASK &
              FQSPI_CMD_PORT_CLK_SEL(pctrl->config.clk_div);

    /* clear addr select bit */
    cmd_reg &= ~FQSPI_CMD_PORT_ADDR_SEL_MASK; 
    switch (command)
    {
    case FQSPI_FLASH_CMD_SE:
        /* set addr_sel region, FQSPI_ADDR_SEL_3 or FQSPI_ADDR_SEL_4 */
        cmd_reg |= FQSPI_CMD_PORT_ADDR_SEL(FQSPI_ADDR_SEL_3);

        /* set cmd_addr region, by command, have addr transfer */
        cmd_reg |= FQSPI_CMD_PORT_CMD_ADDR(0x1);
        
        /* need some execution time  */
        cmd_reg |= FQSPI_CMD_PORT_WAIT(0x01);

        break;
    case FQSPI_FLASH_CMD_4SE:
        cmd_reg |= FQSPI_CMD_PORT_ADDR_SEL(FQSPI_ADDR_SEL_4);
        cmd_reg |= FQSPI_CMD_PORT_CMD_ADDR(0x1);
        cmd_reg |= FQSPI_CMD_PORT_WAIT(0x01);
        
        break;
    case FQSPI_FLASH_CMD_P4E:
        cmd_reg |= FQSPI_CMD_PORT_ADDR_SEL(FQSPI_ADDR_SEL_3);
        cmd_reg |= FQSPI_CMD_PORT_CMD_ADDR(0x1);
        
        break;
    case FQSPI_FLASH_CMD_4P4E:
        cmd_reg |= FQSPI_CMD_PORT_ADDR_SEL(FQSPI_ADDR_SEL_4);
        cmd_reg |= FQSPI_CMD_PORT_CMD_ADDR(0x1);
        
        break;
    case FQSPI_FLASH_CMD_BE:
        cmd_reg |= FQSPI_CMD_PORT_ADDR_SEL(FQSPI_ADDR_SEL_3);
        break;
    case FQSPI_FLASH_CMD_4BE:
        cmd_reg |= FQSPI_CMD_PORT_ADDR_SEL(FQSPI_ADDR_SEL_4);
        break;
    default:
        ret |= FQSPI_NOT_SUPPORT;
        return ret;
        break;
    }

    /*write cmd_reg to Command port register 0x10 */
    FQSPI_CMD_WRITE(base_addr, cmd_reg);
  
    /* set addr port register, specify addr transfer */
    FQSPI_CMD_ADDR_WRITE(base_addr, offset);

    /*write value to low bit port register 0x1c, make command valid */
    FQSPI_LD_WRITE(base_addr, 0x0);

    /* wait command perform end */
    ret |= FQspiWaitForCmd(pctrl);

    return ret;
}

/* norflash write enable */
FError FQspiEnableWrite(FQspiCtrl *pctrl)
{
    FT_ASSERTZERONUM(pctrl);
    FError ret = FQSPI_SUCCESS;
    u32 cmd_reg = 0;
    uintptr base_addr = pctrl->config.base_addr;
    u8 sr1_v = 0;
    u32 timeout = FQSPI_BUSY_TIMEOUT_US;

    if (FT_COMPONENT_IS_READY != pctrl->is_ready)
    {
        FQSPI_ERROR("Nor flash not ready !!!");
        ret |= FQSPI_NOT_READY;
        return ret;
    }

    if(pctrl->config.flash_state == FQSPI_READ_STATE_QUAD)
    {
        FQspiNorFlashReset(pctrl);
        pctrl->config.flash_state = FQSPI_READ_STATE_READ;
    }

    /* set cmd region, command */
    cmd_reg |= FQSPI_CMD_PORT_CMD_MASK & FQSPI_CMD_PORT_CMD(FQSPI_FLASH_CMD_WREN);

    /* set sck_sel region, clk_div */            
    cmd_reg |= FQSPI_CMD_PORT_CLK_SEL_MASK & FQSPI_CMD_PORT_CLK_SEL(pctrl->config.clk_div);

     /* set cs region, channel */          
    cmd_reg |= FQSPI_CMD_PORT_CS_MASK & FQSPI_CMD_PORT_CS(pctrl->config.channel);

    /*write cmd_reg to Command port register 0x10 */
    FQSPI_CMD_WRITE(base_addr, cmd_reg);

     /*write value to low bit port register 0x1c, make command valid */
    FQSPI_LD_WRITE(base_addr, 0x0);

    /* wait SR1V bit0 WIP is ready, not device busy */
    FQspiWaitForCmd(pctrl);

    return ret;
}


/* norflash write disable */
FError FQspiDisableWrite(FQspiCtrl *pctrl)
{
    FT_ASSERTZERONUM(pctrl);
    FError ret = FQSPI_SUCCESS;
    u32 cmd_reg = 0;
    uintptr base_addr = pctrl->config.base_addr;

    if (FT_COMPONENT_IS_READY != pctrl->is_ready)
    {
        FQSPI_ERROR("Nor flash not ready !!!");
        ret |= FQSPI_NOT_READY;
        return ret;
    }

    /* set cmd region, write disable 0x04 */
    cmd_reg |= FQSPI_CMD_PORT_CMD_MASK &
              FQSPI_CMD_PORT_CMD(FQSPI_FLASH_CMD_WRDI); 

    /* set sck_sel region, clk_div */                
    cmd_reg |= FQSPI_CMD_PORT_CLK_SEL_MASK &
              FQSPI_CMD_PORT_CLK_SEL(pctrl->config.clk_div);  

    /* set cs region, channel */          
    cmd_reg |= FQSPI_CMD_PORT_CS_MASK & 
              FQSPI_CMD_PORT_CS(pctrl->config.channel); 

    /*write cmd_reg to Command port register 0x10 */
    FQSPI_CMD_WRITE(base_addr, cmd_reg);

     /*write value to low bit port register 0x1c, make command valid */
    FQSPI_LD_WRITE(base_addr, 0x0);
    
    return ret;                         
}

/**
 * @name: FQspiWriteReg
 * @msg: 写Qspi寄存器的值
 * @param {FQspiCtrl} *pctrl FQSPI驱动控制数据
 * @param {u8} command 写寄存器的指令，配置qspi驱动控制寄存器或向norflash写入命令
 * @param {u8} *buf 写缓存，存储读到的寄存器值
 * @param {size_t} len 要写入的buf长度
 * @return 驱动初始化的错误码信息，FQSPI_SUCCESS 表示初始化成功，其它返回值表示初始化失败
 */
FError FQspiWriteReg(FQspiCtrl *pctrl, u8 command, const u8 *buf, size_t len)
{
    FT_ASSERTZERONUM(pctrl);
    FError ret = FQSPI_SUCCESS;
    u32 cmd_reg = 0;
    uintptr base_addr = pctrl->config.base_addr;
    u8 sr1_v = 0;

    if (FT_COMPONENT_IS_READY != pctrl->is_ready)
    {
        FQSPI_ERROR("Nor flash not ready !!!");
        ret |= FQSPI_NOT_READY;
        return ret;
    }

    /* set cmd region, command */
    cmd_reg |= FQSPI_CMD_PORT_CMD_MASK & FQSPI_CMD_PORT_CMD(command);

    /* set sck_sel region, clk_div */            
    cmd_reg |= FQSPI_CMD_PORT_CLK_SEL_MASK & FQSPI_CMD_PORT_CLK_SEL(pctrl->config.clk_div);

    /* set cs region, channel */          
    cmd_reg |= FQSPI_CMD_PORT_CS_MASK & FQSPI_CMD_PORT_CS(pctrl->config.channel);

    /* data transfer and use buffer */
    cmd_reg |= FQSPI_CMD_PORT_DATA_TRANS(0x1) | FQSPI_CMD_PORT_P_BUFFER(0x1);

    if (len > 4)
    {
        FQSPI_ERROR("data length exceed. commad 0x%lx, len:%d \n", command, len);
        ret |= FQSPI_INVAL_PARAM;
        return ret;
    }
    else if ((len > 0) && (buf!=NULL))
    {
        /* set rw_num region, len - 1 */ 
        cmd_reg |= FQSPI_CMD_PORT_RW_NUM_MASK & FQSPI_CMD_PORT_RW_NUM(len - 1);

         /* set data_transfer region, 0x01- have data transfer */           
        cmd_reg |= FQSPI_CMD_PORT_DATA_TRANS(0x1);

        /*write cmd_reg to Command port register 0x10 */
        FQSPI_CMD_WRITE(base_addr, cmd_reg);

        /* set ld port data(buf) and make command valid */
        ret |= FQspiSetLdPortData(base_addr, buf, len);
    }
    else
    {
        /*write cmd_reg to Command port register 0x10 */
        FQSPI_CMD_WRITE(base_addr, cmd_reg);
        FQSPI_LD_WRITE(base_addr, 0);
    }

    /* wait SR1V bit0 WIP is ready, not device busy */
    FQspiWaitForCmd(pctrl);

    return ret;
}

/* qspi init, init flash num and flash capacity */
void FQspiSetCapacityAndNum(FQspiCtrl *pctrl)
{
    FT_ASSERTVOID(pctrl);
    u32 reg_val = 0;
    FQspiConfig *config_p = &pctrl->config;
    uintptr base_addr = pctrl->config.base_addr;
    
    switch (config_p->capacity)
    {
    case FQSPI_FLASH_CAP_4MB:
        pctrl->flash_size = SZ_4M;
        break;
    case FQSPI_FLASH_CAP_8MB:
        pctrl->flash_size = SZ_8M;
        break;
    case FQSPI_FLASH_CAP_16MB:
        pctrl->flash_size = SZ_16M;
        break;
    case FQSPI_FLASH_CAP_32MB:
        pctrl->flash_size = SZ_32M;
        break;
    case FQSPI_FLASH_CAP_64MB:
        pctrl->flash_size = SZ_64M;
        break;
    case FQSPI_FLASH_CAP_128MB:
        pctrl->flash_size = SZ_128M;
        break;
    case FQSPI_FLASH_CAP_256MB:
        pctrl->flash_size = SZ_256M;
        break;
    default:
        pctrl->flash_size = SZ_4M;
        break;
    }

    /* 向capacity寄存器写入flash容量和连接的flash个数信息 */
    reg_val = (FQSPI_CAP_FLASH_NUM_MASK & FQSPI_CAP_FLASH_NUM(config_p->dev_num)) | 
              (FQSPI_CAP_FLASH_CAP_MASK & FQSPI_CAP_FLASH_CAP(config_p->capacity));

     /*write value to flash capacity register 0x00 */          
    FQSPI_CAP_WRITE(base_addr, reg_val);
}

/* wait cmd  */
FError FQspiWaitForCmd(FQspiCtrl *pctrl)
{
    FT_ASSERTZERONUM(pctrl);
    u32 cmd_reg = 0;
    u32 ld_reg;
    u32 timeout = FQSPI_BUSY_TIMEOUT_US;
    FError ret = FQSPI_SUCCESS;
    uintptr base_addr = pctrl->config.base_addr;

    /* set cmd region, 0x06-Read Status Register 1 */
    cmd_reg |= FQSPI_CMD_PORT_CMD_MASK & 
              FQSPI_CMD_PORT_CMD(FQSPI_FLASH_CMD_RDSR1);

    /* set data_transfer region, 0x01- have data transfer */ 
    cmd_reg |= FQSPI_CMD_PORT_DATA_TRANS(0x1);

     /* set cs region, channel */
    cmd_reg |= FQSPI_CMD_PORT_CS_MASK & 
              FQSPI_CMD_PORT_CS(pctrl->config.channel); 

    /*write cmd_reg to Command port register 0x10 */
    FQSPI_CMD_WRITE(base_addr, cmd_reg);
    do
    {
        timeout--;
        /* read value from low bit port register 0x1c, 
        Read Status Register 1 is related to SR1V WIP field (bit0) */
        ld_reg = FQSPI_LD_READ(base_addr);
        if (!timeout)
        {
            FQSPI_ERROR("wait cmd timeout !!!");
            ret = FQSPI_TIMEOUT;
            break;
        }

    } while (ld_reg & FQSPI_NOR_FLASH_STATE_BUSY);

    return ret;
}

FError FQspiTransfer(FQspiCtrl *pctrl, const u8 *write_buf, size_t write_size, 
                                                u8 *read_buf, size_t read_size)
{
    FT_ASSERTZERONUM(pctrl);
    FError ret = FQSPI_SUCCESS;
    u8 command = 0;
    u32 addr = 0;
    u8 i = 0;

    if(write_size && read_size)
    {
        command = write_buf[0];
        switch(command)
        {
            case FQSPI_FLASH_CMD_RDID:
                FQspiNorFlashReadId(pctrl, read_buf, read_size);
                break;
            case FQSPI_FLASH_CMD_RDSR1:
                FQspiNorFlashReadSr1(pctrl, read_buf, 1);
                break;
            default:
                break;
        }
    }
    else if(write_size)
    {
        command = write_buf[0];
        switch(command)
        {
            case FQSPI_CMD_ENABLE_RESET:
            case FQSPI_CMD_RESET:
                FQspiWriteReg(pctrl, command, NULL, 0);
                break; 
            case FQSPI_FLASH_CMD_WREN:
                FQspiEnableWrite(pctrl);
                break;
            case FQSPI_FLASH_CMD_WRDI:
                FQspiDisableWrite(pctrl);
                break;
            case FQSPI_FLASH_CMD_WRR:
                FQspiWriteReg(pctrl, command, NULL, 0);
                break;
           
            case FQSPI_FLASH_CMD_SE:                
            case FQSPI_FLASH_CMD_4SE:
             FT_ASSERTZERONUM(write_size >= 5);
                for (i = 1; i < 5; i++)
                {
                    addr = ((addr << 8)|(write_buf[i]));
                }
                FQspiNorFlashErase(pctrl, command, addr);
                break;   
            case FQSPI_FLASH_CMD_PP:
                /* write norflash data */
                FT_ASSERTZERONUM(write_size > 5);
                for (i = 1; i < 5; i++)
                {
                    addr = ((addr << 8)|(write_buf[i]));
                }
                ret = FQspiNorFlashWrite(pctrl, command, addr, &write_buf[5], write_size-5);
                break;
            default:
                break;
        }
    }
    else
    {
        FT_ASSERTZERONUM(0);
    }
    return ret;

    

}