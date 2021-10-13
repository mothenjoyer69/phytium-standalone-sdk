/*
 * @Author: your name
 * @Date: 2021-09-09 22:50:05
 * @LastEditTime: 2021-09-17 15:18:17
 * @LastEditors: Please set LastEditors
 * @Description: In User Settings Edit
 * @FilePath: \phytium-standalone-sdk\drivers\nand\fnand\fnand_g.c
 */
#include "fnand.h"
#include "fnand_hw.h"
#include "parameters.h"


FNandConfig FNandConfigTable[FNAND_NUM] = {
    {
         .instance_id = FNAND_INSTANCE0 , /* Id of device*/
         .irq_num = FNAND_IRQ_NUM,     /* Irq number */
         .base_address = FNAND_BASEADDRESS,
         .inter_mode  = FNAND_ASYN_SDR,
         .timing_mode = 0
    },
};


