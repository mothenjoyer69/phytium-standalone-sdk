/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-07-20 18:40:42
 * @LastEditTime: 2021-07-20 21:34:27
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#ifndef DRIVERS_ETH_F_XMAC_BDRING_H
#define DRIVERS_ETH_F_XMAC_BDRING_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "f_xmac_bd.h"
#include "ft_types.h"

    /**************************** Type Definitions *******************************/

    /** This is an internal structure used to maintain the DMA list */
    typedef struct
    {
        uintptr phys_base_addr; /**< Physical address of 1st BD in list */
        uintptr base_bd_addr;   /**< Virtual address of 1st BD in list */
        uintptr high_bd_addr;   /**< Virtual address of last BD in the list */
        u32 length;             /**< Total size of ring in bytes */
        u32 run_state;          /**< Flag to indicate DMA is started */
        u32 separation;         /**< Number of bytes between the starting address
                                  of adjacent BDs */
        FXmacBd *free_head;
        /**< First BD in the free group */
        FXmacBd *pre_head; /**< First BD in the pre-work group */
        FXmacBd *hw_head;  /**< First BD in the work group */
        FXmacBd *hw_tail;  /**< Last BD in the work group */
        FXmacBd *post_head;
        /**< First BD in the post-work group */
        FXmacBd *bda_restart;
        /**< BDA to load when channel is started */

        volatile u32 hw_cnt; /**< Number of BDs in work group */
        u32 pre_cnt;         /**< Number of BDs in pre-work group */
        u32 free_cnt;        /**< Number of allocatable BDs in the free group */
        u32 post_cnt;        /**< Number of BDs in post-work group */
        u32 all_cnt;         /**< Total Number of BDs for channel */
    } XEmacBdRing;

#ifdef __cplusplus
}
#endif

#endif