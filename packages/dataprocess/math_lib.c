#include "math_lib.h"

/*
 * @brief	    分别比较两个复数的实部、虚部的大小，并替换最值
 * @param[in]   src       -  要比较的数据
 * @param[in]   dst       -  已有的最值
 * @param[in]   mode      -  0 = 最小值， 1 = 最大值
 * @return 	    none
 */
void cmplx_comp_change(const cmplx_t *src, cmplx_t *dst, uint8_t mode)
{
    //求最小值
    if (mode == 0)
    {
        // 输入值是否小于已有最小值
        if (src->value.r < dst->value.r)
        {
            dst->value.r = src->value.r;
        }
        if (src->value.i < dst->value.i)
        {
            dst->value.i = src->value.i;
        }
    }
    // 求最大值
    else
    {
        // 输入值是否大于已有最大值
        if (src->value.r > dst->value.r)
        {
            dst->value.r = src->value.r;
        }
        if (src->value.i > dst->value.i)
        {
            dst->value.i = src->value.i;
        }
    }
    
}


// src.i < dst.i && src.r < dst.r
bool cmplx_comp_little(cmplx_t *src, cmplx_t *dst)
{
    bool reslut;
    reslut = (src->value.r < dst->value.r) && (src->value.i < dst->value.i);
    return reslut;
}

// src.i > dst.i && src.r > dst.r
bool cmplx_comp_big(cmplx_t *src, cmplx_t *dst)
{
    bool reslut;
    reslut = (src->value.r > dst->value.r) && (src->value.i > dst->value.i);
    return reslut;
}
