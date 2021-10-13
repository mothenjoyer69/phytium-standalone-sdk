/*
 * @Author: your name
 * @Date: 2021-09-09 13:39:54
 * @LastEditTime: 2021-10-08 13:56:29
 * @LastEditors: Please set LastEditors
 * @Description: In User Settings Edit
 * @FilePath: \phytium-standalone-sdk\drivers\nand\fnand\fnand_op.c
 */

#include "fnand.h"
#include "fnand_hw.h"

FError FNandSetOption(FNand *instance_p,u32 options,u32 value)
{
    u32 reg_value;
    FNandConfig *config_p;
    FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);
    config_p = &instance_p->config;

    switch(options)
    {
        case FNAND_OPS_INTER_MODE_SELECT:
            FT_ASSERTNONVOID(FNAND_TOG_ASYN_DDR >= value) ;
            config_p->inter_mode = value;
            FNAND_CLEARBIT(config_p->base_address,FNAND_CTRL0_OFFSET,FNAND_CTRL0_ECC_MAKE(3UL)) ;
            FNAND_SETBIT(config_p->base_address,FNAND_CTRL0_OFFSET,FNAND_CTRL0_ECC_MAKE((unsigned long)value)) ;
        break;
        case FNAND_OPS_SAMPLE_PHASE_SELECT:
            FT_ASSERTNONVOID(FNAND_CTRL1_SAMPL_PHASE_MAKE(GENMASK(15,0)) >= value) ;
            FNAND_CLEARBIT(config_p->base_address,FNAND_CTRL1_OFFSET,FNAND_CTRL1_SAMPL_PHASE_MAKE(GENMASK(15,0))) ;
            FNAND_SETBIT(config_p->base_address,FNAND_CTRL1_OFFSET,FNAND_CTRL1_SAMPL_PHASE_MAKE((unsigned long)value)) ;
        break;
        default:
            return FNAND_ERR_INVAILD_PARAMETER;
    }

    return FT_SUCCESS;

}


FError FNandClearOption(FNand *instance_p,u32 options)
{
    u32 reg_value;
    FT_ASSERTNONVOID(instance_p != NULL);
    FT_ASSERTNONVOID(instance_p->is_ready == FT_COMPONENT_IS_READY);

    switch(options)
    {
        default:

            return FNAND_ERR_INVAILD_PARAMETER;
    }

    return FT_SUCCESS;


}

