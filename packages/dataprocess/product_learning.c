#include "product_learning.h"
#include "motor.h"

/*
 * @brief	    产品学习关
 * @param[in]   p         -  产品信息结构体
 * @return 	    none
 */
void product_feature_learnnig_disable(product_t* p)
{
    p->is_enable = false;
    p->state = S_WAIT_TRIGGER;
}

/*
 * @brief	    产品学习开
 * @param[in]   p         -  产品信息结构体
 * @return 	    none
 */
void product_feature_learnnig_enable(product_t* p)
{
    p->is_enable = true;
    p->state = S_WAIT_TRIGGER;
    p->fit_times = 0;
    p->fit_valid_count = 0;
    p->fit_x_y   = 0;
    p->fit_x_sum = 0;
    p->fit_y_sum = 0;
    p->fit_x_p2  = 0;
    p->param_valid = false;
    p->product_max.value.i = 0;
    p->product_max.value.r = 0;
    p->product_min.value.r = 0;
    p->product_min.value.i = 0;
}


/*
 * @brief	    计算产品拟合向量
 * @param[in]   p         -  产品信息结构体
 * @param[in]   n         -  拟合点数
 * @return 	    none
 */
void product_vector_fit(product_t *p, int n)
{
    cmplx_t v;       // 拟合直线方向向量
    float32_t v_mag; // 拟合直线方向向量模值
    // 最小二乘拟合
    float32_t x_y   = p->fit_x_y;
    float32_t x_sum = p->fit_x_sum;
    float32_t y_sum = p->fit_y_sum;
    float32_t x_p2  = p->fit_x_p2;
    // 拟合出的方向向量
    v.value.r = n * x_p2 - x_sum * x_sum;
    v.value.i = n * x_y - x_sum * y_sum;

    // 求方向向量模值
    arm_cmplx_mag_f32(v.adr, &v_mag, 1);
    // 方向向量归一化
    p->direction.value.r = v.value.r / v_mag;
    p->direction.value.i = v.value.i / v_mag;
    // 计算产品拟合向量的共轭
    arm_cmplx_conj_f32(p->direction.adr, p->direction_conj.adr, 1);
    // 计算相位
    p->phase = p->direction.value.i / p->direction.value.r;
    return;
}

/*
 * @brief	    产品学习控制
 * @param[in]   dt              -  检测器指针
 * @return 	    none
 */
uint8_t product_feature_learnnig(q_detector_t* dt)
{

    bool r_trigger;
    bool i_trigger;
    cmplx_t *noise_max;
    cmplx_t *noise_min;
    product_t *p = &dt->product;
    
    cmplx_t *data = &dt->sample_filter;
    cmplx_t *data_rotation = &dt->sample_rotation;
    
    if (p->is_enable)
    {
        switch (p->state)
        {
        
        case S_WAIT_TRIGGER:
            /*等待产品进入检测区*/
            if (dt->in_detection_zone != 0)
            {
                /*开始学习产品特征*/
                p->state = S_SAMPLE;
                p->product_max_tmp.value.r = 0.0f;
                p->product_max_tmp.value.i = 0.0f;
                p->product_min_tmp.value.r = 0.0f;
                p->product_min_tmp.value.i = 0.0f;

            }
            break;
        case S_SAMPLE:
            /*最小二乘拟合*/
            /*判断信号是否超过了阈值*/
            noise_max = &dt->back_noise.noise_max;
            noise_min = &dt->back_noise.noise_min;
            r_trigger = data->value.r > noise_max->value.r || data->value.r < noise_min->value.r;
            i_trigger = data->value.i > noise_max->value.i || data->value.i < noise_min->value.i;
            /*大于触发值的数据才进行计算*/
            if (r_trigger || i_trigger)
            {
                p->fit_valid_count++;
                p->fit_x_y   += data->value.r * data->value.i;
                p->fit_x_sum += data->value.r;
                p->fit_y_sum += data->value.i;
                p->fit_x_p2  += data->value.r * data->value.r;
            }
            // 从第二次开始寻找旋转后的产品信号的最大值和最小
            if (p->fit_times > 0)
            {
                cmplx_comp_change(data_rotation, &p->product_max_tmp, 1); // 求最大值
                cmplx_comp_change(data_rotation, &p->product_min_tmp, 0); // 求最小值
            }
            /*产品离开检测区域，求最终结果*/
            if (dt->in_detection_zone == 0)
            {
                p->fit_times++;
                
                p->product_max.value.r = p->product_max_tmp.value.r * LEARN_THRD_SCALE; // 乘上放大系数
                p->product_max.value.i = p->product_max_tmp.value.i * LEARN_THRD_SCALE; // 乘上放大系数
                p->product_min.value.r = p->product_min_tmp.value.r * LEARN_THRD_SCALE; // 乘上放大系数
                p->product_min.value.i = p->product_min_tmp.value.i * LEARN_THRD_SCALE; // 乘上放大系数
                
                if (p->fit_times >= LEARN_MAX_TIMES)
                {
                    /*最后一次学习只找最小值、最大值，不进行拟合*/
                    return 1;
                }
                else
                {
                    if (dt->product.fit_valid_count > 50)
                    {
                        /*有效点数足够多，代表产品具有足够强的产品效应，计算相位进行产品相位补偿*/
                        p->param_valid = true;
                        product_vector_fit(p, p->fit_valid_count);
                    }
                    p->state = S_WAIT_TRIGGER; 
                }
            }
            break;
        default:
            break;
        }
    }
    return 0;
}

void product_learning_during_detect(q_detector_t* dt)
{
	bool r_trigger;
	bool i_trigger;
	cmplx_t *noise_max;
	cmplx_t *noise_min;
	product_t *p = &dt->product;
	
	cmplx_t *data = &dt->sample_filter;
	cmplx_t *data_rotation = &dt->sample_rotation;
	
	noise_max = &dt->back_noise.noise_max;
	noise_min = &dt->back_noise.noise_min;
	r_trigger = data->value.r > noise_max->value.r || data->value.r < noise_min->value.r;
	i_trigger = data->value.i > noise_max->value.i || data->value.i < noise_min->value.i;
	
	/* 产品进入检测区域 */
	if(dt->in_detection_zone == 1)
	{
			p->fit_x_y   = 0.0f;
			p->fit_x_sum = 0.0f;
			p->fit_y_sum = 0.0f;
			p->fit_x_p2  = 0.0f;
	}
	
	/*大于触发值的数据才进行计算*/
	if (r_trigger || i_trigger)
	{
			p->fit_valid_count++;
			p->fit_x_y   += data->value.r * data->value.i;
			p->fit_x_sum += data->value.r;
			p->fit_y_sum += data->value.i;
			p->fit_x_p2  += data->value.r * data->value.r;
	}
	cmplx_comp_change(data_rotation, &p->product_max_tmp, 1); // 求最大值
	cmplx_comp_change(data_rotation, &p->product_min_tmp, 0); // 求最小值
	
	/*产品离开检测区域,并未检测出有金属，求最终结果*/
	if (dt->in_detection_zone == 0 && dt->detection_result == 0)
	{
			
		p->product_max.value.r = p->product_max_tmp.value.r * LEARN_THRD_SCALE; // 乘上放大系数
		p->product_max.value.i = p->product_max_tmp.value.i * LEARN_THRD_SCALE; // 乘上放大系数
		p->product_min.value.r = p->product_min_tmp.value.r * LEARN_THRD_SCALE; // 乘上放大系数
		p->product_min.value.i = p->product_min_tmp.value.i * LEARN_THRD_SCALE; // 乘上放大系数
		
		if (dt->product.fit_valid_count > 50)
		{
				/*有效点数足够多，代表产品具有足够强的产品效应，计算相位进行产品相位补偿*/
				p->param_valid = true;
				product_vector_fit(p, p->fit_valid_count);
		}
	}
}


