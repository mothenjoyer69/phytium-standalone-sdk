/*
 * @Author: your name
 * @Date: 2021-09-09 22:57:38
 * @LastEditTime: 2021-09-10 09:48:56
 * @LastEditors: Please set LastEditors
 * @Description: In User Settings Edit
 * @FilePath: \phytium-standalone-sdk\drivers\nand\fnand\fnand_sinit.c
 */


#include "fnand.h"
#include "parameters.h"

extern FNandConfig FNandConfigTable[FNAND_NUM] ;

/**
 * @name: FNandLookupConfig
 * @msg:  
 * @param {u32} instance_id 
 * @return {*}
 */
FNandConfig *FNandLookupConfig(u32 instance_id)
{
    FNandConfig *ptr = NULL;
    u32 index;

    for (index = 0; index < (u32)FNAND_NUM; index++)
    {
        if (FNandConfigTable[index].instance_id == instance_id)
        {
            ptr = &FNandConfigTable[index];
            break;
        }
    }

    return (FNandConfig *)ptr;
}