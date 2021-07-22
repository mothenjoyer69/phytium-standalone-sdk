/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-07-20 10:38:01
 * @LastEditTime: 2021-07-20 21:34:41
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */
#include "f_xmac_hw.h"
#include "f_xmac.h"
#include "f_xmac_bdring.h"
#include "ft_types.h"
#include "f_xmac.h"

/************************** Variable Definitions *****************************/

/*****************************************************************************/
/**
 * Using a memory segment allocated by the caller, create and setup the BD list
 * for the given DMA channel.
 *
 * @param ring_ptr is the instance to be worked on.
 * @param PhysAddr is the physical base address of user memory region.
 * @param VirtAddr is the virtual base address of the user memory region. If
 *        address translation is not being utilized, then VirtAddr should be
 *        equivalent to PhysAddr.
 * @param Alignment governs the byte alignment of individual BDs. This function
 *        will enforce a minimum alignment of 4 bytes with no maximum as long
 *        as it is specified as a power of 2.
 * @param BdCount is the number of BDs to setup in the user memory region. It
 *        is assumed the region is large enough to contain the BDs.
 *
 * @return
 *
 * - FT_SUCCESS if initialization was successful
 * - XST_NO_FEATURE if the provided instance is a non DMA type
 *   channel.
 * - FXMAC_ERR_INVALID_PARAM under any of the following conditions:
 *   1) PhysAddr and/or VirtAddr are not aligned to the given Alignment
 *      parameter.
 *   2) Alignment parameter does not meet minimum requirements or is not a
 *      power of 2 value.
 *   3) BdCount is 0.
 * - XST_DMA_SG_LIST_ERROR if the memory segment containing the list spans
 *   over address 0x00000000 in virtual address space.
 *
 * @note
 * Make sure to pass in the right alignment value.
 *****************************************************************************/

LONG XEmacBdRingCreate(XEmacBdRing *ring_ptr, uintptr phys_addr,
                       uintptr virt_addr, u32 alignment, u32 bd_count)
{
    u32 i;
    uintptr BdVirtAddr;
    uintptr BdPhyAddr;
    uintptr virt_addrLoc = virt_addr;

    /* In case there is a failure prior to creating list, make sure the
	 * following attributes are 0 to prevent calls to other functions
	 * from doing anything.
	 */
    ring_ptr->AllCnt = 0U;
    ring_ptr->FreeCnt = 0U;
    ring_ptr->HwCnt = 0U;
    ring_ptr->PreCnt = 0U;
    ring_ptr->PostCnt = 0U;

    /* Make sure alignment parameter meets minimum requirements */
    if (alignment < (u32)FXMAC_DMABD_MINIMUM_ALIGNMENT)
    {
        return (LONG)(FXMAC_ERR_INVALID_PARAM);
    }

    /* Make sure alignment is a power of 2 */
    if (((alignment - 0x00000001U) & alignment) != 0x00000000U)
    {
        return (LONG)(FXMAC_ERR_INVALID_PARAM);
    }

    /* Make sure phys_addr and virt_addr are on same alignment */
    if (((phys_addr % alignment) != (u32)0) || ((virt_addrLoc % alignment) != (u32)0))
    {
        return (LONG)(FXMAC_ERR_INVALID_PARAM);
    }

    /* Is bd_count reasonable? */
    if (bd_count == 0x00000000U)
    {
        return (LONG)(FXMAC_ERR_INVALID_PARAM);
    }

    /* Figure out how many bytes will be between the start of adjacent BDs */
    ring_ptr->separation = ((u32)sizeof(FXmacBd));

    /* Must make sure the ring doesn't span address 0x00000000. If it does,
	 * then the next/prev BD traversal macros will fail.
	 */
    if (virt_addrLoc > ((virt_addrLoc + (ring_ptr->separation * bd_count)) - (u32)1))
    {
        return (LONG)(FXMAC_ERR_SG_LIST);
    }

    /* Initial ring setup:
	 *  - Clear the entire space
	 *  - Setup each BD's BDA field with the physical address of the next BD
	 */
    (void)memset((void *)virt_addrLoc, 0, (ring_ptr->separation * bd_count));

    BdVirtAddr = virt_addrLoc;
    BdPhyAddr = phys_addr + ring_ptr->separation;
    for (i = 1U; i < bd_count; i++)
    {
        BdVirtAddr += ring_ptr->separation;
        BdPhyAddr += ring_ptr->separation;
    }

    /* Setup and initialize pointers and counters */
    ring_ptr->RunState = (u32)(FXMAC_DMA_SG_IS_STOPED);
    ring_ptr->BaseBdAddr = virt_addrLoc;
    ring_ptr->PhysBaseAddr = phys_addr;
    ring_ptr->HighBdAddr = BdVirtAddr;
    ring_ptr->Length =
        ((ring_ptr->HighBdAddr - ring_ptr->BaseBdAddr) + ring_ptr->separation);
    ring_ptr->AllCnt = (u32)bd_count;
    ring_ptr->FreeCnt = (u32)bd_count;
    ring_ptr->FreeHead = (FXmacBd *)(void *)virt_addrLoc;
    ring_ptr->PreHead = (FXmacBd *)virt_addrLoc;
    ring_ptr->HwHead = (FXmacBd *)virt_addrLoc;
    ring_ptr->HwTail = (FXmacBd *)virt_addrLoc;
    ring_ptr->PostHead = (FXmacBd *)virt_addrLoc;
    ring_ptr->BdaRestart = (FXmacBd *)(void *)phys_addr;

    return (LONG)(FT_SUCCESS);
}

LONG XEmacBdRingClone(XEmacBdRing *ring_ptr, FXmacBd *SrcBdPtr,
                      u8 Direction)
{
    u32 i;
    uintptr CurBd;

    /* Can't do this function if there isn't a ring */
    if (ring_ptr->AllCnt == 0x00000000U)
    {
        return (LONG)(XST_DMA_SG_NO_LIST);
    }

    /* Can't do this function with the channel running */
    if (ring_ptr->RunState == (u32)XST_DMA_SG_IS_STARTED)
    {
        return (LONG)(XST_DEVICE_IS_STARTED);
    }

    /* Can't do this function with some of the BDs in use */
    if (ring_ptr->FreeCnt != ring_ptr->AllCnt)
    {
        return (LONG)(XST_DMA_SG_LIST_ERROR);
    }

    if ((Direction != (u8)XEMACPS_SEND) && (Direction != (u8)XEMACPS_RECV))
    {
        return (LONG)(XST_INVALID_PARAM);
    }

    /* Starting from the top of the ring, save BD.Next, overwrite the entire
	 * BD with the template, then restore BD.Next
	 */
    CurBd = ring_ptr->BaseBdAddr;
    for (i = 0U; i < ring_ptr->AllCnt; i++)
    {
        memcpy((void *)CurBd, SrcBdPtr, sizeof(XEmacPs_Bd));
        CurBd += ring_ptr->separation;
    }

    CurBd -= ring_ptr->separation;

    if (Direction == XEMACPS_RECV)
    {
        XEmacPs_BdSetRxWrap(CurBd);
    }
    else
    {
        XEmacPs_BdSetTxWrap(CurBd);
    }

    return (LONG)(XST_SUCCESS);
}