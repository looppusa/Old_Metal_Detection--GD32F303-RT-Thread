/******************************************************************************
 * @brief    光电开关管理
 *
 * Change Logs: 
 * Date           Author       Notes 
 * 2021-12-31     PHJ          Initial version
 ******************************************************************************/

#ifndef __PE_SWITCH_H
#define __PE_SWITCH_H

#include "stdint.h"

#ifdef __cplusplus
extern "C" {
#endif


#define PE_SWITCH_NUM       1
#define PE_MASK_TIME        500         /*光电开关屏蔽时间*/
#define PE_DEBOUNCE_TIME    20          /*光电开关消抖时间*/

typedef struct photoelectric_switch
{
    uint8_t     state;      /*状态*/
    uint32_t    tick;       /*时间*/
}photoelectric_switch_t;

uint8_t pe_switch_scan(uint32_t tick);


#ifdef __cplusplus
}
#endif

#endif /* __PE_SWITCH_H */

