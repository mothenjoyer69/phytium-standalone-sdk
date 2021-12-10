/*
 * @Author: your name
 * @Date: 2021-09-14 11:18:38
 * @LastEditTime: 2021-10-08 13:48:13
 * @LastEditors: Please set LastEditors
 * @Description: In User Settings Edit
 * @FilePath: \phytium-standalone-sdk\drivers\nand\fnand\fnand_toggle.h
 */

#ifndef DRIVERS_NAND_FNAND_TOGGLE_H
#define DRIVERS_NAND_FNAND_TOGGLE_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"
#include "fnand.h"

    /*
 * Mandatory commands
 */

#define TOGGLE_CMD_READ1 0x00
#define TOGGLE_CMD_READ2 0x30

#define TOGGLE_CMD_CHANGE_READ_COLUMN1 0x05 /* TOGGLE Change Read \
                      Column command (1st                         \
                      cycle) */
#define TOGGLE_CMD_CHANGE_READ_COLUMN2 0xE0 /* TOGGLE Change Read \
                      Column command (2nd                         \
                      cycle) */
#define TOGGLE_CMD_BLOCK_ERASE1 0x60        /* TOGGLE Block Erase \
                          (1st cycle) */
#define TOGGLE_CMD_BLOCK_ERASE2 0xD0        /* TOGGLE Block Erase \
                          (2nd cycle) */
#define TOGGLE_CMD_READ_STATUS 0x70         /* TOGGLE Read status \
                          command */
#define TOGGLE_CMD_PAGE_PROG1 0x80          /* TOGGLE Page Program \
                          command (1st cycle)                      \
                          */
#define TOGGLE_CMD_PAGE_PROG2 0x10          /* TOGGLE Page Program \
                          command (2nd cycle)                      \
                          */
#define TOGGLE_CMD_CHANGE_WRITE_COLUMN 0x85 /* TOGGLE Change Write \
                         Column command */
#define TOGGLE_CMD_READ_ID 0x90             /* TOGGLE Read ID \
                              command */
#define TOGGLE_CMD_READ_PARAM_PAGE 0xEC     /* TOGGLE Read \
                          Parameter Page                   \
                          command */
#define TOGGLE_CMD_RESET 0xFF               /* TOGGLE Reset \
                          command */

#define TOGGLE_END_CMD_NONE 0 /* No End command */

    struct ToggleNandGeometry
    {
        u8 signature[4];
        u16 revision;
        u16 features;
        u16 optionak_cmds;
        u8 reserved0[22];

        u8 device_manufacturer[12]; /* Device manufacturer */
        u8 device_model[20];        /* Device model */
        u8 jedec_manufacturerid[6]; /* JEDEC Manufacturer ID */
        u8 to_be_determine0[2];     /* Date code */
        u8 reserved1[8];

        u32 bytes_perpage;       /* Number of data bytes per page */
        u16 spare_bytes_perpage; /* Number of spare bytes per page */
        u8 to_be_determine1[4];  /* Date code */
        u8 to_be_determine2[2];  /* Date code */
        u32 PagesPerBlock;       /* Number of pages per block */
        u32 BlocksPerLun;        /* Number of blocks per logical unit
					  (LUN) */
        u8 NumLuns;              /* Number of LUN's */

    } __attribute__((__packed__));

    FError FToggleReadId(FNand *instance_p, struct FNandDmaDescriptor *descriptor_p, u8 address, u8 *id_buffer, u32 buffer_length, u32 target_addr);

    FError FToggleReadParamPage(FNand *instance_p, struct FNandDmaDescriptor *descriptor_p, u8 *data_buffer, u32 data_buffer_length, u32 target_addr);

    FError FToggleReset(FNand *instance_p, struct FNandDmaDescriptor *descriptor_p, u32 target_addr);

    FError FToggleReadPage(FNand *instance_p,
                           struct FNandDmaDescriptor *descriptor_p,
                           u32 column_addr,
                           u32 row_addr,
                           u8 *page_buffer,
                           u32 page_read_length,
                           u32 target_addr);

    FError FToggleWirtePage(FNand *instance_p,
                            struct FNandDmaDescriptor *descriptor_p,
                            u32 column_addr,
                            u32 row_addr,
                            u8 *page_buffer,
                            u32 page_read_length,
                            u32 target_addr);

    FError FToggleErasePage(FNand *instance_p,
                            struct FNandDmaDescriptor *descriptor_p,
                            u32 row_addr,
                            u32 target_addr);

    FError FToggleReadStatus(FNand *instance_p,
                             struct FNandDmaDescriptor *descriptor_p,
                             u8 *status,
                             u32 target_addr);

    FError FToggleReadPageWithObb(FNand *instance_p,
                                  struct FNandDmaDescriptor *descriptor_p,
                                  u32 length,
                                  u32 row_addr,
                                  u8 *page_buffer_p,
                                  u8 *spare_buffer_p,
                                  u32 target_addr);

    FError FToggleWirtePageWithObb(FNand *instance_p,
                                   struct FNandDmaDescriptor *descriptor_p,
                                   u32 length,
                                   u32 row_addr,
                                   u8 *page_buffer_p,
                                   u8 *spare_buffer_p,
                                   u32 target_addr);

#ifdef __cplusplus
}
#endif

#endif // !
