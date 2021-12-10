/*
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-12 15:18:07
 * @LastEditTime: 2021-11-12 16:09:51
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */
#ifndef  EXAMPLE_FCUNIT_EXAMPLE_H
#define  EXAMPLE_FCUNIT_EXAMPLE_H

#ifdef __cplusplus
extern "C"
{
#endif


int FCunitInit(void);
int AddTestMainModule(void);
int FCunitGenerateXml(void);
int FCunitYmodemTransmit(const char *file_name);

#ifdef __cplusplus
}
#endif

#endif