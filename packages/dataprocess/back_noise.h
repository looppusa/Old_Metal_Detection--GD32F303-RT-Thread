#ifndef __BACK_NOISE_H
#define __BACK_NOISE_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/

#include "math_lib.h"

#define BACK_NOISE_COUNT            1500             // 背景噪声测量点数，1500, 3S
#define BACK_NOISE_TIMES            5                // 背景噪声重复测量次数，5


// 背景噪声测量相关
typedef struct
{
    bool        is_enable;      // 测量使能
    cmplx_t     temp_max[BACK_NOISE_TIMES];    // 噪声数据最大值缓存
    cmplx_t     temp_min[BACK_NOISE_TIMES];    // 噪声数据最小值缓存
    cmplx_t     noise_max;      // 噪声数据最大值
    cmplx_t     noise_min;      // 噪声数据最小值
    uint32_t    count;          // 测量计数
    uint32_t    times;          // 测量次数
}back_noise_t;


bool back_noise_measure(back_noise_t* p, const cmplx_t *src);
void back_noise_measure_enable(back_noise_t* p);
void back_noise_measure_disable(back_noise_t* p);


#ifdef __cplusplus
}
#endif

#endif /* __BACK_NOISE_H */
