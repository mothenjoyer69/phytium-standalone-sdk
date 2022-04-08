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
 * FilePath: fnand.h
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:57:17
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */


#ifndef DRIVERS_NAND_FNAND_H
#define DRIVERS_NAND_FNAND_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"
#include "fnand_dma.h"
#include "ft_assert.h"
#include "parameters.h"
#include "kernel.h"

#define FNAND_ERR_OPERATION FT_CODE_ERR(ErrModBsp, ErrNand, 0x1u)
#define FNAND_ERR_INVAILD_PARAMETER FT_CODE_ERR(ErrModBsp, ErrNand, 0x2u)
#define FNAND_IS_BUSY FT_CODE_ERR(ErrModBsp, ErrNand, 0x3u)
#define FNAND_CMD_TIMEOUT FT_CODE_ERR(ErrModBsp, ErrNand, 0x4u)
#define FNAND_READ_STATUS_ERROR FT_CODE_ERR(ErrModBsp, ErrNand, 0x5u)
#define FNAND_CMD_FAIL FT_CODE_ERR(ErrModBsp, ErrNand, 0x6u)
#define FNAND_VALUE_ERROR FT_CODE_ERR(ErrModBsp, ErrNand, 0x7u)
#define FNAND_VALUE_FAILURE FT_CODE_ERR(ErrModBsp, ErrNand, 0x8u)

#define FNAND_MAX_BLOCKS 32768    /* Max number of Blocks */
#define FNAND_MAX_PAGE_SIZE 16384 /**< Max page size of NAND \
                    flash */
#define FNAND_MAX_SPARE_SIZE 512  /**< Max spare bytes of a NAND \
                    flash page */

/** @name work mode identifiers
 *
 * These constants are used as parameters to FNandSetOption() or FNandClearOption()
 * @{
 */
#define FNAND_WORK_MODE_POLL 0U
#define FNAND_WORK_MODE_ISR 1U

/** @name Options identifiers
 *
 * These constants are used as parameters to FNandSetOption() or FNandClearOption()
 * @{
 */
#define FNAND_OPS_INTER_MODE_SELECT 1U
#define FNAND_OPS_SAMPLE_PHASE_SELECT 2U

/** @name Callback identifiers
 *
 * These constants are used as parameters to FNandSetHandler()
 * @{
 */
#define FNAND_CMD_FINISH_END_SELECT 1U
#define FNAND_NAND_FINISH_END_SELECT 2U
#define FNAND_ERR_ECC_SELECT 3U
#define FNAND_OTHER_SELECT 4U

#define FNAND_END_CMD_NONE 0    /* No End command */
#define FNAND_END_CMD_INVALID 0 /* End command invalid */
#define FNAND_CMD_PHASE 1       /* End command in command phase */
#define FNAND_DATA_PHASE 2      /* End command in data phase */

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

    typedef void (*FNandIrqCallBack)(void *args);

    typedef struct
    {
        s32 start_cmd; /* Start command */
        s32 end_cmd;   /* End command */
        u8 AddrCycles; /* Number of address cycles */
        u8 cmd_type;   /* Presentation command type ,followed by FNAND_CMDCTRL_XXXX */
        u8 ecc_en;
        u8 auto_rs;
    } FNandCmdFormat;

    typedef struct
    {
        u32 bytes_per_page;       /* Bytes per page */
        u16 spare_bytes_per_page; /* Size of spare area in bytes */
        u32 pages_per_block;      /* Pages per block */
        u32 blocks_per_lun;       /* Bocks per LUN */
        u8 num_lun;               /* Total number of LUN */
        u8 flash_width;           /* Data width of flash device */
        u64 num_pages;            /* Total number of pages in device */
        u64 num_blocks;           /* Total number of blocks in device */
        u64 block_size;           /* Size of a block in bytes */
        u64 device_size;          /* Total device size in bytes */
        u8 rowaddr_cycles;        /* Row address cycles */
        u8 coladdr_cycles;        /* Column address cycles */
    } FNandNandGeometry;

    typedef enum
    {
        FNAND_ASYN_SDR = 0,    /* ONFI & Toggle async */
        FNAND_ONFI_DDR = 1,    /* ONFI sync */
        FNAND_TOG_ASYN_DDR = 2 /* Toggle async */
    } FNandInterMode;

    typedef struct
    {
        u32 instance_id; /* Id of device*/
        u32 irq_num;     /* Irq number */
        volatile uintptr_t base_address;
        FNandInterMode inter_mode;
        u32 timing_mode; /* Temporal pattern */
    } FNandConfig;

    /**
 * Bad block table descriptor
 */
    typedef struct
    {
        u32 page_offset;   /* Page offset where BBT resides */
        u32 sig_offset;    /* Signature offset in Spare area */
        u32 ver_offset;    /* Offset of BBT version */
        u32 sig_length;    /* Length of the signature */
        u32 max_blocks;    /* Max blocks to search for BBT */
        char signature[4]; /* BBT signature */
        u8 version;        /* BBT version */
        u32 valid;         /* BBT descriptor is valid or not */
    } FNandBbtDesc;

    /**
 * Bad block pattern
 */
    typedef struct
    {
        u32 options;   /**< Options to search the bad block pattern */
        u32 offset;    /**< Offset to search for specified pattern */
        u32 length;    /**< Number of bytes to check the pattern */
        u8 pattern[2]; /**< Pattern format to search for */
    } FNandBadBlockPattern;

    typedef struct
    {
        u8 bbt[FNAND_MAX_BLOCKS >> 2];
        FNandBbtDesc bbt_desc;           /* Bad block table descriptor */
        FNandBbtDesc bbt_mirror_desc;    /* Mirror BBT descriptor */
        FNandBadBlockPattern bb_pattern; /* Bad block pattern to
						  search */
    } FNandBadBlockManager;

    typedef struct
    {
        u32 is_ready; /* Device is ininitialized and ready*/
        FNandConfig config;
        u32 work_mode;

        u8 data_buffer[FNAND_MAX_PAGE_SIZE + FNAND_MAX_SPARE_SIZE];
        u8 *spare_buffer_p;

        struct FNandDmaDescriptor *descriptor_p;
        u32 descriptor_length;

        FNandBadBlockManager bbt_manager[FNAND_CONNECT_MAX_NUM];

        FNandNandGeometry nand_geometry[FNAND_CONNECT_MAX_NUM];

        FNandIrqCallBack cmd_finish_irq_callback;
        void *finish_irq_args;

        FNandIrqCallBack nand_finish_irq_callback;
        void *nand_finish_irq_args;

        FNandIrqCallBack error_ecc_irq_callback;
        void *error_ecc_irq_args;

        FNandIrqCallBack other_irq_callback;
        void *other_irq_args;

        FError (*cmd_finish_callback)(void *callback_arg);
        void *callback_arg;

    } FNand;

    FNandConfig *FNandLookupConfig(u32 instance_id);
    FError FNandCfgInitialize(FNand *instance_p,
                              FNandConfig *config_p,
                              struct FNandDmaDescriptor *descriptor_p,
                              u32 work_mode);

    FError FNandReadLegacyId(FNand *instance_p, u8 *legacy_id, u32 legacy_id_length, u32 select_addr);
    FError FNandCmdRest(FNand *instance_p, u32 select_addr);
    FError FNandSetOption(FNand *instance_p, u32 options, u32 value);
    void FNandDataTimingUpdate(FNand *instance_p);
    FError FNandSendCmd(FNand *instance_p, struct FNandDmaDescriptor *descriptor_p);
    void FNandHwReset(FNand *instance_p);
    void FNandEnable(FNand *instance_p);

    FError FNandEraseBlock(FNand *instance_p,
                           u32 block_num,
                           u32 target_addr);

    FError FNandDmaPack(FNandCmdFormat *cmd_format,
                        struct FNandDmaDescriptor *descriptor_p,
                        u8 *addr_p,
                        u32 addr_length,
                        uintptr phy_address,
                        u32 phy_bytes_length,
                        u32 target_addr,
                        u8 contiune_dma);

    FError FToggleNandInit(FNand *instance_p, struct FNandDmaDescriptor *descriptor_p,
                           u8 *get_buffer_p, u32 get_buffer_length);

    FError FNandReadSpareBytes(FNand *instance_p, u32 page, u8 *buffer_p, u32 buffer_length, u32 target_addr);
    FError FNandWriteSpareBytes(FNand *instance_p, u32 page, u8 *buffer_p, u32 buffer_length, u32 target_addr);

    FError FNandWritePage(FNand *instance_p,
                          u64 offset,
                          u32 length,
                          void *buffer_p,
                          u8 *spare_bytes_p,
                          u32 target_addr);

    FError FNandReadPage(FNand *instance_p,
                         u64 offset,
                         u32 length,
                         void *buffer_p,
                         u8 *spare_bytes_p,
                         u32 target_addr);

    /* irq */
    void FNandIrqEnable(FNand *instance_p, u32 int_mask);
    FError FNandSetHandler(FNand *instance_p, u32 handler_type, void *func_pointer, void *call_back_ref);
    void FNandCmdFinishCallBackRegister(FNand *instance_p, FError (*cmd_finish_callback)(void *callback_arg), void *args);
    void FNandIrqHandler(s32 vector, void *param);
#ifdef __cplusplus
}
#endif

#endif // !