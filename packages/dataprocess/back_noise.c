#include "back_noise.h"

/*
 * @brief	    背景噪声测量
 * @param[in]   src       -  逐点传入的数据
 * @param[in]   p         -  背景噪声测量结构体
 * @return 	    true = 测量完成，false = 测量未完成
 */
bool back_noise_measure(back_noise_t* p, const cmplx_t *src)
{
    if (p->is_enable) // 判断是否使能测量
    {
        uint32_t index = p->times;     // 当前测量次数计数

        cmplx_comp_change(src, &p->temp_max[index], 1); // 求最大值
        cmplx_comp_change(src, &p->temp_min[index], 0); // 求最小值
        p->count++;
        // 到达测量点数，重置测量计数进行下次测量
        if (p->count > BACK_NOISE_COUNT)
        {
            p->times++;     // 测量次数加1
            p->count = 0;

            // 到达测量次数，测量完成
            if (p->times >= BACK_NOISE_TIMES)
            {
                cmplx_t max_max;    // "噪声最大值"中的最大值
                cmplx_t max_min;    // "噪声最大值"中的最小值

                cmplx_t min_max;    // "噪声最小值"中的最大值
                cmplx_t min_min;    // "噪声最小值"中的最小值

                cmplx_t sum_max;    // "噪声最大值"之和
                cmplx_t sum_min;    // "噪声最小值"之和
                // 数值初始化
                max_max = p->temp_max[0];
                max_min = p->temp_max[0];

                min_max = p->temp_min[0];
                min_min = p->temp_min[0];

                sum_max.value.r = 0;
                sum_max.value.i = 0;
                sum_min.value.r = 0;
                sum_min.value.i = 0;
                // 剔除5组数据中的最大值和最小值，剩下的求平均
                for (int i = 0; i < 5; i++)
                {
                    // 分别求和
                    sum_max.value.r += p->temp_max[i].value.r;
                    sum_max.value.i += p->temp_max[i].value.i;
                    sum_min.value.r += p->temp_min[i].value.r;
                    sum_min.value.i += p->temp_min[i].value.i;

                    cmplx_comp_change(p->temp_max + i, &max_max, 1); // 求最大值
                    cmplx_comp_change(p->temp_max + i, &max_min, 0); // 求最小值

                    cmplx_comp_change(p->temp_min + i, &min_max, 1); // 求最大值
                    cmplx_comp_change(p->temp_min + i, &min_min, 0); // 求最小值        

                }
                sum_max.value.r = (sum_max.value.r - max_max.value.r - max_min.value.r) / 3;
                sum_max.value.i = (sum_max.value.i - max_max.value.i - max_min.value.i) / 3;
                sum_min.value.r = (sum_min.value.r - min_max.value.r - min_min.value.r) / 3;
                sum_min.value.i = (sum_min.value.i - min_max.value.i - min_min.value.i) / 3;

                p->noise_max = sum_max;
                p->noise_min = sum_min;

                back_noise_measure_disable(p);
                return true;
            }
        }
    }
    return false;
}



// 背景噪声测量使能
void back_noise_measure_enable(back_noise_t* p)
{
    p->is_enable = false;
    p->count = 0;
    p->times = 0;
    for (int i = 0; i < 5; i++)
    {
        p->temp_max[i].value.r = 0;
        p->temp_max[i].value.i = 0;
        p->temp_min[i].value.r = 0;
        p->temp_min[i].value.i = 0;
    }
    p->noise_max.value.r = 1e-3;
    p->noise_max.value.i = 1e-3;
    
    p->noise_min.value.r = -1e-3;
    p->noise_min.value.i = -1e-3;
}

// 背景噪声测量关闭
void back_noise_measure_disable(back_noise_t* p)
{
    p->is_enable = false;
    p->count = 0;
    p->times = 0;

}

