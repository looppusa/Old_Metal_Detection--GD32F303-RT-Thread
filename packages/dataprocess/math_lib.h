#ifndef __MATH_LIB_H
#define __MATH_LIB_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/

#include "arm_math.h"
#include "stdbool.h"


typedef struct
{
    float32_t r; // 实部
    float32_t i; // 虚部
}cmplx_f_t; /* 浮点复数 */

typedef union
{
    cmplx_f_t value;   // 数值
    float32_t adr[2];  // 数据指针
}cmplx_t; /* 浮点复数联合体 */

void cmplx_comp_change(const cmplx_t *src, cmplx_t *dst, uint8_t mode);
bool cmplx_comp_little(cmplx_t *src, cmplx_t *dst);
bool cmplx_comp_big(cmplx_t *src, cmplx_t *dst);
#ifdef __cplusplus
}
#endif

#endif /* __MATH_LIB_H */

