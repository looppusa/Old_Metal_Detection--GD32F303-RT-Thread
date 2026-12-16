#ifndef __PRODUCT_H
#define __PRODUCT_H

#ifdef __cplusplus
extern "C"
{
#endif

    /* Includes ------------------------------------------------------------------*/

#include "math_lib.h"
#include "quad.h"

#define LEARN_SAMPLE_COUNT  1000
#define LEARN_THRD_SCALE    1.5f     // 产品阈值放大系数
#define TRIGGER_2_THRD      50000     // 光电开关到探头的延时
#define LEARN_MAX_TIMES     4       // 最大学习次数


void product_feature_learnnig_disable(product_t* p);

void product_feature_learnnig_enable(product_t* p);

uint8_t product_feature_learnnig(q_detector_t* dt);




void product_learning_during_detect(q_detector_t* dt);


#ifdef __cplusplus
}
#endif

#endif /* __PRODUCT_H */
