#include "quad.h"
#include "product_learning.h"
#include "detectctrl.h"
//#include "motor_ctrl.h"

/*检测器初始化*/
void qd_detector_init(q_detector_t* dt)
{
    /*初始化剔除队列*/
    ring_buf_init(&dt->reject_rb, (unsigned char *)dt->reject_buffer, sizeof(dt->reject_buffer));
    product_feature_learnnig_enable(&dt->product);//使能自学习
    back_noise_measure_enable(&dt->back_noise);//测量底噪
    return;
}

/*发送检测器状态切换信号*/
void detector_send_signal(q_detector_t* dt, detector_signal_t signal)
{
    dt->signal = signal;
}

void detector_switch_to_learn(q_detector_t* dt)
{
    dt->state = S_LEARNING;
    dt->signal = SIGNAL_NOP;
}

void detector_switch_to_detect(q_detector_t* dt)
{
    dt->state = S_DETECTING;
    dt->signal = SIGNAL_NOP;
    /*清除剔除等待队列*/
    ring_buf_clr(&dt->reject_rb);
    dt->reject_obj_wait = 0;
}

/*对信号进行旋转处理*/
void qd_transe_rotate(q_detector_t* dt, uint8_t rotate_en)
{
    // 判断产品参数有效才进行旋转
    if (rotate_en != 0)
    {
        // 滤波之后的数据与产品拟合向量的共轭点乘完成旋转
        arm_cmplx_dot_prod_f32(dt->sample_filter.adr, dt->product.direction_conj.adr, 1, &(dt->sample_rotation.value.r), &(dt->sample_rotation.value.i));
    }
    // 否则直接使用滤波后的数据
    else
    {
        dt->sample_rotation = dt->sample_filter;
    }
}

// 通过判断是否处于"安全区域"判断检测结果
bool qd_region_judge(q_detector_t* dt)
{
    bool b1;
    bool b2;
    uint8_t result;
    cmplx_t *ref_max;
    cmplx_t *ref_min;

    ref_max = &dt->reg.product_max;
    ref_min = &dt->reg.product_min;

    /*测试使用*/
    // b1 = cmplx_comp_little(ref_min, &dt->sample_filter);
    // b2 = cmplx_comp_big(ref_max, &dt->sample_filter);
    /**/
    
    b1 = cmplx_comp_little(ref_min, &dt->sample_rotation);
    b2 = cmplx_comp_big(ref_max, &dt->sample_rotation);
    
    result = !(b1 && b2);
    dt->detection_result = result;
    return result;
}

/* 
 * @brief       判断产品是否处于检测区间内
 * @param[in]   dt              - 检测器对象 
 * @param[in]   sw_trigger      - 光电开关触发信号
 * @param[in]   tick            - 滴答计时器
 * @return      none
 */ 
void detector_detection_zone(q_detector_t* dt, uint8_t sw_trigger, uint32_t tick)
{
    if (tick - dt->sw_trigger_time > DETECTOR_ZONE_WIDTH)
    {
        /*清除产品位于检测区间的标志位*/
        dt->in_detection_zone = 0;
    }

    if (dt->in_detection_zone == 0 && sw_trigger != 0)
    {
        /*置位产品位于检测区间的标志位并记录触发时间*/
        dt->in_detection_zone = 1;
        dt->sw_trigger_time = tick;
    }
}

/* 
 * @brief       产品剔除及报警控制
 * @param[in]   dt              - 检测器对象
 * @param[in]   tick            - 滴答计时器 
 * @return      none
 */
void detector_reject_control(q_detector_t *dt, uint32_t tick)
{
    /*目标位于检测区间并且检测结果有效，则输出报警信号并将通过时间添加到剔除队列内*/
    if (dt->in_detection_zone != 0)
    {
        if (dt->detection_result != 0)
        {
            // 禁用报警则不添加
            if (dt->reg.detect_mode != 0)
            {
                /*连续报警信号*/
                dt->alarm = DETECTOR_ALARM_DELAY / DATA_PROCESS_PERIOD;
                /*添加到剔除队列*/
                if (dt->reject_obj_in_queue == 0)
                {
                    /*保证一个目标只添加一次*/
                    dt->reject_obj_in_queue = 1;
                    ring_buf_put(&dt->reject_rb, (unsigned char *)&dt->sw_trigger_time, sizeof(dt->sw_trigger_time)); 
                } 
            }
        }
    }
    else
    {
        dt->reject_obj_in_queue = 0;
    }
    /*报警信号输出控制*/
    if (dt->alarm != 0)
    {
        dt->alarm--;
//        led_ctrl(LED_TYPE_RED, LED_MODE_ON, 0);
    }
    else
    {
//        led_ctrl(LED_TYPE_RED, LED_MODE_OFF, 0);
    }
    /*剔除信号输出控制*/
    /*判断是否存在待剔除目标*/
    if (dt->reject_obj_wait != 0)
    {
        /*判断是否到达剔除时间*/
        if ((tick - dt->reject_obj_trig_time) > REJECT_DELAY_TIME)
        {
//            switch (dt->reg.detect_mode)
//            {
//            //报警
//            case 0x01:
//                break;
//            //剔除
//            case 0x02:
////                led_ctrl(OUTPUT_TYPE_REJECT, REJECT_MODE_ONESHOT, 1);
//                break;
//            //停机
//            case 0x03:
////                motor_ctrl(MOTOR_STOP);
//                break;
//            
//            default:
//                break;
//            }
					
					DetectCtrl((DetectState)dt->reg.detect_mode);
					
            /*没有待剔除目标*/
            dt->reject_obj_wait = 0;
        }
    }
    else
    {
        if (0 != ring_buf_get(&dt->reject_rb, (unsigned char *)&dt->reject_obj_trig_time, sizeof(dt->sw_trigger_time)))
        {
            /*读取到待剔除目标*/
            dt->reject_obj_wait = 1;
        }
    }
}

