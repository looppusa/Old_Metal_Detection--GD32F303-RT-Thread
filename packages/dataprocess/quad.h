#ifndef __QUAD_H
#define __QUAD_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/

#include "filter.h"
#include "math_lib.h"
#include "back_noise.h"
#include "ringbuffer.h"


#define ADC_BLOCK_SIZE              1               // AD采样缓冲区大小

#define DATA_PROCESS_PERIOD         2               // 2ms

#define DETECTOR_START_DELAY        5000            // 启动延时 5000ms
#define DETECTOR_ALARM_DELAY        1000            // 报警延时 1000ms

#define DETECTOR_ZONE_WIDTH         2000            // 检测区间，光电开关触发之后的2000ms
#define REJECT_DELAY_TIME           3000            // 剔除延时，光电开关触发之后的3000ms


#define REJECT_QUEUE_SIZE           16              // 剔除队列最大16组

#if (REJECT_QUEUE_SIZE & (REJECT_QUEUE_SIZE - 1)) != 0 
    #error "TTY_RXBUF_SIZE must be power of 2!"
#endif


    // 产品学习状态机
    typedef enum
    {
        S_WAIT_TRIGGER = 0, // 等待光电开关触发
        S_SAMPLE,           // 采集数据
        S_BACK,             // 产品自动回退

    } learning_state_t;

    // 产品学习模式
    typedef enum
    {
        M_AUTO = 0, // 自动学习
        M_MANUAL,   // 手动学习，手动流入产品
        M_ONLINE,   // 在线学习，检测过程中同时学习

    } learning_mode_t;

    // 产品学习控制参数
    typedef struct
    {
        bool is_enable;         // 产品学习使能
        bool param_valid;       // 产品参数有效
        learning_mode_t mode;   // 产品学习模式
        learning_state_t state; // 学习状态
        cmplx_t direction;      // 产品拟合向量
        cmplx_t direction_conj; // 产品拟合向量共轭
        float32_t phase;        // 产品"相位"
        uint32_t count;         // 采样计数
        uint32_t product_timeout;// 产频流入超时计数
        // 用于最小二乘拟合的数据
        float32_t fit_x_y;
        float32_t fit_x_sum;
        float32_t fit_y_sum;
        float32_t fit_x_p2;
        // 拟合次数
        uint32_t fit_times;
        uint32_t fit_valid_count;   // 有效拟合计数
        // 旋转之后的产品信号最大值
        cmplx_t product_max;
        cmplx_t product_max_tmp;
        // 旋转之后的产品信号最小值
        cmplx_t product_min;
        cmplx_t product_min_tmp;
    } product_t;

    // 检测器状态机
    typedef enum
    {
        S_STARTUP = 0,      // 等待滤波器稳定
        S_LEARNING,         // 学习模式
        S_DETECTING,        // 检测模式

    } detector_state_t;

    typedef enum
    {
        SIGNAL_NOP = 0,     // 空信号
        SIGNAL_LEARN ,      // 进入学习模式
        SIGNAL_DETECT       // 进入检测模式
    }detector_signal_t;     // 检测器信号

typedef struct
{
    cmplx_t     product_compensation;       /*产品相位补偿值*/
    cmplx_t     product_max;                /*产品信号最大值*/
    cmplx_t     product_min;                /*产品信号小值*/
    uint16_t    product_enable;             /*产品相位补偿使能*/
    uint16_t    detect_mode;                /*检测模式*/
    cmplx_t     noise_max;                  /*噪声最大值*/
    cmplx_t     noise_min;                  /*噪声最小值*/
} detector_reg_t;

typedef struct
{
    /*检测器状态数据*/
    detector_state_t    state;              /*检测器状态机*/
    detector_reg_t      reg;                /*检测器数据寄存器*/
    uint32_t            timer;              /*检测器状态机定时器*/
    /*背景噪声测量*/  
    back_noise_t        back_noise;         /*背景噪声测量模块*/
    /*产品学习*/
    product_t           product;            /*产品学习模块*/
    /*产品通过检测*/
    uint32_t            sw_trigger_time;    /*光电开关触发时间*/
    uint8_t             in_detection_zone;  /*产品处于检测区间内的标志位*/
    /*报警及剔除控制*/
    uint32_t            reject_buffer[REJECT_QUEUE_SIZE]; /*剔除队列缓冲区*/
    ring_buf_t          reject_rb;          /*剔除队列缓冲区管理器*/
    uint16_t            alarm;              /*金属报警信号*/ 
    uint8_t             reject_obj_in_queue;/*已经添加到剔除队列标志*/
    uint8_t             reject_obj_wait;    /*是否有待剔除目标*/
    uint32_t            reject_obj_trig_time; /*待剔除目标通过时间*/
    /*数据采集及处理*/
    cmplx_t             adc_data;           /*从ADC获得的原始数据*/
    cmplx_t             sample_filter;      /*滤波之后的采样数据*/
    cmplx_t             sample_rotation;    /*旋转之后的采样数据*/
    uint8_t             detection_result;   /*检测结果*/

    filter_t            lpf_real;           /*低通滤波器*/
    filter_t            lpf_imag;           /*低通滤波器*/
    filter_t            hpf_real;           /*高通滤波器*/
    filter_t            hpf_imag;           /*高通滤波器*/

    /*状态机切换信号*/
    detector_signal_t  signal;              /*检测器状态切换信号*/

}q_detector_t;

extern q_detector_t detector;


void qd_detector_init(q_detector_t* dt);                    // 初始化           
void qd_transe_rotate(q_detector_t* dt, uint8_t rotate_en);
bool qd_region_judge(q_detector_t* dt);                  // 判断检测结果
void detector_send_signal(q_detector_t* dt, detector_signal_t signal);
void detector_detection_zone(q_detector_t* dt, uint8_t sw_trigger, uint32_t tick);
void detector_reject_control(q_detector_t *dt, uint32_t tick);
void detector_switch_to_detect(q_detector_t* dt);
void detector_switch_to_learn(q_detector_t* dt);
#ifdef __cplusplus
}
#endif

#endif /* __QUAD_H */
