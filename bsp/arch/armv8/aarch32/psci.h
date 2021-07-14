/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-04-21 10:43:59
 * @LastEditTime: 2021-07-01 18:42:35
 * @Description:  Description of file
 * @Modify History:
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#ifndef BSP_ARCH_ARMV8_AARCH32_PSCI_H
#define BSP_ARCH_ARMV8_AARCH32_PSCI_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "ft_types.h"

    void PsciCpuOn(s32 CpuIdMask, u32 BootAddr);
    void PsciCpuReset(void);

#ifdef __cplusplus
}
#endif

#endif // !
