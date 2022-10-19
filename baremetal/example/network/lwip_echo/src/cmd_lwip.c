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
 * FilePath: cmd_lwip.c
 * Date: 2022-04-11 16:05:49
 * LastEditTime: 2022-04-11 16:05:49
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver Who      Date        Changes
 * ----- ------     --------    --------------------------------------
 */

#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "ft_types.h"
#include "../src/shell.h"
#include "lwip_echo_example.h"
#include "ft_io.h"
#include "fpinctrl.h"
#include "sdkconfig.h"

#if defined(CONFIG_TARGET_E2000)
#define PHY_INTERRUPTFACE_RGMII 0
#define PHY_INTERRUPTFACE_SGMII 1 
#endif

static UserConfig lwip_mac_config = {0};

static void LwipCmdUsage(void)
{
	printf("usage:\r\n");
#if defined(CONFIG_TARGET_E2000)
	printf("    lwip probe [num] [type]\r\n");
    printf("        -- probe lwip \r\n");
    printf("        -- num is instance number \r\n");
    printf("        -- type is 0 is rgmii ,1 is sgmii \r\n");
#else
    printf("    lwip probe [num]\r\n");
    printf("        -- num is instance number \r\n");
#endif
    printf("    lwip ping <times>\r\n");
    printf("        -- ping other host \r\n");
    printf("        -- <times> ping times \r\n");
    printf("    lwip deinit \r\n");
    printf("        -- deinit lwip \r\n");
}

int FXmacPhyGpioInit(u32 instance_id,u32 interface_type)
{
#if defined(CONFIG_TARGET_E2000Q)
#if defined(CONFIG_BOARD_TYPE_B)
    if(instance_id == 3)
    {
        if(interface_type == PHY_INTERRUPTFACE_RGMII)
        {
            FPinSetConfig(FIOPAD_J37,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_txd1_0
 */
            FPinSetConfig(FIOPAD_J39,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_txd1_1
 */
            FPinSetConfig(FIOPAD_G41,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_rxd1_0
 */
            FPinSetConfig(FIOPAD_E43,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_rxd1_1
 */
            FPinSetConfig(FIOPAD_L43,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_tx_ctl1 */
            FPinSetConfig(FIOPAD_C43,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_rxd1_2 */
            FPinSetConfig(FIOPAD_E41,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_rxd1_3 */
            FPinSetConfig(FIOPAD_L45,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_rx_clk1 */
            FPinSetConfig(FIOPAD_J43,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_rx_ctl1 */
            FPinSetConfig(FIOPAD_J41,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_tx_clk1 */
            FPinSetDelay(FIOPAD_J41_DELAY,FPIN_OUTPUT_DELAY,FPIN_DELAY_FINE_TUNING,FPIN_DELAY_7);
            FPinSetDelay(FIOPAD_J41_DELAY,FPIN_OUTPUT_DELAY,FPIN_DELAY_COARSE_TUNING,FPIN_DELAY_5);
            FPinSetDelayEn(FIOPAD_J41_DELAY,FPIN_OUTPUT_DELAY,1);

            FPinSetConfig(FIOPAD_L39,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_txd1_2 */
            FPinSetConfig(FIOPAD_E37,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_txd1_3 */
            FPinSetConfig(FIOPAD_E35,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdc_mac3 */
            FPinSetConfig(FIOPAD_G35,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdio_mac3 */
        }
        else if(interface_type == PHY_INTERRUPTFACE_SGMII)
        {
            FPinSetConfig(FIOPAD_E35,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdc_mac3 */
            FPinSetConfig(FIOPAD_G35,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdio_mac3 */
        }
        else
        {
            printf("interface_type 0x%x is not support  \r\n");
            return -1;
        }
    }
#elif defined(CONFIG_BOARD_TYPE_C)
    if(instance_id == 1)
    {
        FPinSetConfig(FIOPAD_AJ53,FPIN_FUNC3,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdc_mac1 */
        FPinSetConfig(FIOPAD_AL49,FPIN_FUNC3,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdio_mac1 */
    }
    else if(instance_id == 2)
    {
        FPinSetConfig(FIOPAD_E29,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdc_mac2 */
        FPinSetConfig(FIOPAD_G29,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdio_mac2 */
    }
    else if(instance_id == 3)
    {
        FPinSetConfig(FIOPAD_E35,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdc_mac3  */
        FPinSetConfig(FIOPAD_G35,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdio_mac3 */
    }
    else
    {
        printf("interface_type 0x%x is not support  \r\n");
        return -1;
    }
#endif
#elif defined(CONFIG_TARGET_E2000D) || defined(CONFIG_TARGET_E2000S)

#if defined(CONFIG_BOARD_TYPE_B)
    if(instance_id == 3)
    {
        if(interface_type == PHY_INTERRUPTFACE_RGMII)
        {
            FPinSetConfig(FIOPAD_J33,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_txd1_0
 */
            FPinSetConfig(FIOPAD_J35,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_txd1_1
 */
            FPinSetConfig(FIOPAD_G37,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_rxd1_0
 */
            FPinSetConfig(FIOPAD_E39,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_rxd1_1
 */
            FPinSetConfig(FIOPAD_L39,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_tx_ctl1 */
            FPinSetConfig(FIOPAD_C39,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_rxd1_2 */
            FPinSetConfig(FIOPAD_E37,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_rxd1_3 */
            FPinSetConfig(FIOPAD_L41,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_rx_clk1 */
            FPinSetConfig(FIOPAD_J39,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_rx_ctl1 */
            FPinSetConfig(FIOPAD_J37,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_tx_clk1 */
            FPinSetDelay(FIOPAD_J37_DELAY,FPIN_OUTPUT_DELAY,FPIN_DELAY_COARSE_TUNING,FPIN_DELAY_5);
            FPinSetDelay(FIOPAD_J37_DELAY,FPIN_OUTPUT_DELAY,FPIN_DELAY_FINE_TUNING,FPIN_DELAY_7);
            FPinSetDelayEn(FIOPAD_J37_DELAY,FPIN_OUTPUT_DELAY,1);
            FPinSetConfig(FIOPAD_L35,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_txd1_2 */
            FPinSetConfig(FIOPAD_E33,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_rgmii_txd1_3 */
            FPinSetConfig(FIOPAD_E31,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdc_mac3 */
            FPinSetConfig(FIOPAD_G31,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdio_mac3 */
        }
        else if(interface_type == PHY_INTERRUPTFACE_SGMII)
        {
            FPinSetConfig(FIOPAD_E31,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdc_mac3 */
            FPinSetConfig(FIOPAD_G31,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdio_mac3 */
        }
        else
        {
            printf("interface_type 0x%x is not support  \r\n");
            return -1;
        }
    }
#elif defined(CONFIG_BOARD_TYPE_C)
    if(instance_id == 1)
    {
        FPinSetConfig(FIOPAD_AJ49,FPIN_FUNC3,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdc_mac1 */
        FPinSetConfig(FIOPAD_AL45,FPIN_FUNC3,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdio_mac1 */
    }
    else if(instance_id == 2)
    {
        FPinSetConfig(FIOPAD_E25,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdc_mac2 */
        FPinSetConfig(FIOPAD_G25,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdio_mac2 */
    }
    else if(instance_id == 3)
    {
        FPinSetConfig(FIOPAD_E31,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdc_mac3  */
        FPinSetConfig(FIOPAD_G31,FPIN_FUNC1,FPIN_PULL_NONE,FPIN_DRV4); /* gsd_gmu_mdio_mac3 */
    }
    else
    {
        printf("interface_type 0x%x is not support  \r\n");
        return -1;
    }
#endif

#endif

}

static int LwipCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    int ping_times;
    u32 id = 0;
    u32 type = 0;
    static boolean init_flg = FALSE;

    LWIP_PORT_CONFIG_DEFAULT_INIT(lwip_mac_config);
    if (argc < 2)
    {
		LwipCmdUsage();
        return -1;
	}

    if (!strcmp(argv[1], "probe"))
    {

        if(init_flg)
        {
            printf("Please deinit the corresponding controller instance first\n");
            return -2;
        }

        switch(argc)
        {
            case 4:
                type = (u32)simple_strtoul(argv[3], NULL, 10);
                id = (u32)simple_strtoul(argv[2], NULL, 10);
                break;
            case 3:
                id = (u32)simple_strtoul(argv[2], NULL, 10);
                break;
            default:
                break;
        }
        printf("types   %d\n", type);
        printf("id   %d\n", id);
        FXmacPhyGpioInit(id,type);
        lwip_mac_config.mac_instance = id;
        if(type == 0)
        {
            lwip_mac_config.mii_interface = LWIP_PORT_INTERFACE_RGMII;
        }
        else
        {
            lwip_mac_config.mii_interface = LWIP_PORT_INTERFACE_SGMII;
        }

        ret = LwipEchoInit(&lwip_mac_config);
        if(ret == 0)
        {
            init_flg = TRUE;
        }
    }
    else if (!strcmp(argv[1], "ping"))
    {
        if(init_flg ==  FALSE)
        {
            printf("Please probe the corresponding controller instance first \n");
            return -3;
        }
        
        if (argc >= 3)
        {
            ping_times = (int)simple_strtoul(argv[2], NULL, 10);
        }
        else
        {
            ping_times = 10;
        }

       LwipEchoPing(ping_times);
    }
    else if(!strcmp(argv[1], "deinit"))
    {
        if(init_flg ==  FALSE)
        {
            printf("Please probe the corresponding controller instance first \n");
            return -3;
        }
       
        LwipEchoDeinit();
        init_flg = FALSE;
    }
    else
    {

    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(lwip) =
{
    {-1, "cmd input arg invalid"},
    {-2, "error adding network interface"},
    {-3, "error remove network interface"},
    {0, "success"}
};
SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), lwip, LwipCmdEntry, test lwip);
