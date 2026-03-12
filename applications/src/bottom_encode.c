#include <bottom_encode.h>
/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-08-10     10023       the first version
 */

/* Includes ------------------------------------------------------------------*/

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */


struct ab_phase_encoder
{
    struct encoder  enc;
    rt_base_t       pin_a;            /* interrupt pin  */
    rt_base_t       pin_b;
    rt_int16_t      last_value;
};

static const uint8_t AB_PHASE_ENCODER_TABLE[4] = {2, 0, 3, 1};


ab_phase_encoder_t left_encoder,right_encoder;


encoder_t encoder_create(rt_size_t size, rt_uint16_t sample_time)
{
    // Malloc memory and initialize
    encoder_t new_encoder = (encoder_t)rt_malloc(size);
    if(new_encoder == RT_NULL)
    {
        LOG_E("Failed to malloc memory for new encoder\n");
        return RT_NULL;
    }

    new_encoder->pulse_count = 0;
    new_encoder->last_count = 0;
    new_encoder->sample_time = sample_time;

    return new_encoder;
}

rt_err_t encoder_destroy(encoder_t enc)
{
    LOG_D("Free Encoder");
    RT_ASSERT(enc != RT_NULL);

    return enc->destroy(enc);
}

rt_err_t encoder_enable(encoder_t enc)
{
    LOG_D("Enabling encoder");
    RT_ASSERT(enc != RT_NULL);

    return enc->enable(enc);
}

rt_err_t encoder_disable(encoder_t enc)
{
    LOG_D("Diabling encoder");
    RT_ASSERT(enc != RT_NULL);

    return enc->disable(enc);
}

rt_int32_t encoder_read(encoder_t enc)
{
    RT_ASSERT(enc != RT_NULL);

    return enc->pulse_count;
}

rt_err_t encoder_reset(encoder_t enc)
{
    RT_ASSERT(enc != RT_NULL);

    enc->pulse_count = 0;
    enc->last_count = 0;

    return RT_EOK;
}

rt_int16_t encoder_measure_cps(encoder_t enc)
{
    RT_ASSERT(enc != RT_NULL);

    // return count per second
    if((rt_tick_get() - enc->last_time) < rt_tick_from_millisecond(enc->sample_time))
    {
        LOG_D("Encoder waiting ... ");
        return enc->cps;
    }

    rt_int32_t diff_count = enc->pulse_count - enc->last_count;

    enc->cps = diff_count * 1000 / enc->sample_time;
    enc->last_count = enc->pulse_count;
    enc->last_time = rt_tick_get();

    return enc->cps;
}

rt_int16_t encoder_measure_rpm(encoder_t enc)
{
    RT_ASSERT(enc != RT_NULL);

    // return resolution per minute
    rt_int16_t res_rpm = encoder_measure_cps(enc) * 60 / enc->pulse_revol;

    return res_rpm;
}

rt_err_t encoder_set_sample_time(encoder_t enc, rt_uint16_t sample_time)
{
    RT_ASSERT(enc != RT_NULL);

    enc->sample_time = sample_time;

    return RT_EOK;
}

static void encoder_isr(void *args)
{
    ab_phase_encoder_t enc_sub = (ab_phase_encoder_t)args;
    int val = rt_pin_read(enc_sub->pin_a) * 2 + rt_pin_read(enc_sub->pin_b);

    if (AB_PHASE_ENCODER_TABLE[enc_sub->last_value] == val)
    {
        enc_sub->enc.dir = ENCODER_DIR_FORWARD;
        enc_sub->enc.pulse_count++;
    }
    else
    {
        enc_sub->enc.dir = ENCODER_DIR_BACKWARD;
        enc_sub->enc.pulse_count--;
    }
    enc_sub->last_value = val;
}

static rt_err_t ab_phase_encoder_enable(void *enc)
{
    ab_phase_encoder_t enc_sub = (ab_phase_encoder_t)enc;

    // Attach interrupts
    rt_pin_mode(enc_sub->pin_a, PIN_MODE_INPUT);
    rt_pin_mode(enc_sub->pin_b, PIN_MODE_INPUT);
    rt_pin_attach_irq(enc_sub->pin_a, PIN_IRQ_MODE_RISING_FALLING, encoder_isr, enc_sub);
    rt_pin_attach_irq(enc_sub->pin_b, PIN_IRQ_MODE_RISING_FALLING, encoder_isr, enc_sub);
    enc_sub->last_value = rt_pin_read(enc_sub->pin_a) * 2 + rt_pin_read(enc_sub->pin_b);
    enc_sub->enc.last_time = rt_tick_get();
    rt_pin_irq_enable(enc_sub->pin_a, PIN_IRQ_ENABLE);
    rt_pin_irq_enable(enc_sub->pin_b, PIN_IRQ_ENABLE);

    return RT_EOK;
}

static rt_err_t ab_phase_encoder_disable(void *enc)
{
    ab_phase_encoder_t enc_sub = (ab_phase_encoder_t)enc;

    rt_pin_irq_enable(enc_sub->pin_a, PIN_IRQ_DISABLE);
    rt_pin_irq_enable(enc_sub->pin_b, PIN_IRQ_DISABLE);

    return RT_EOK;
}

static rt_err_t ab_phase_encoder_destroy(void *enc)
{
    ab_phase_encoder_disable(enc);
    ab_phase_encoder_t enc_sub = (ab_phase_encoder_t)enc;
    rt_pin_detach_irq(enc_sub->pin_a);
    rt_pin_detach_irq(enc_sub->pin_b);

    rt_free(enc_sub);

    return RT_EOK;
}

ab_phase_encoder_t ab_phase_encoder_create(rt_base_t pin_a, rt_base_t pin_b, rt_uint16_t pulse_revol, rt_uint16_t sample_time)
{
    // Malloc memory and initialize pulse_count and pin
    ab_phase_encoder_t new_encoder = (ab_phase_encoder_t)encoder_create(sizeof(struct ab_phase_encoder), sample_time);
    if(new_encoder == RT_NULL)
    {
        return RT_NULL;
    }

    new_encoder->pin_a = pin_a;
    new_encoder->pin_b = pin_b;
    new_encoder->last_value = 0;
    new_encoder->enc.pulse_revol = pulse_revol;
    new_encoder->enc.enable = ab_phase_encoder_enable;
    new_encoder->enc.disable = ab_phase_encoder_disable;
    new_encoder->enc.destroy = ab_phase_encoder_destroy;

    return new_encoder;
}









/* @ describetion: Encoder count start
 @ param:  none
 @ return: none
 @ author: Zhai weifeng
 @ date : 2020-9-9
 @ function : void Robot_Encoder_Start(void)*/
 /*
void Robot_Encoder_Start(void)
{
    HAL_TIM_Encoder_Start(&htim1, TIM_CHANNEL_ALL);
    HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
    TIM1->CNT = 0x7fff;
    TIM4->CNT = 0x7fff;
}*/

void Robot_Encoder_Start(void)
{
    left_encoder  =
            ab_phase_encoder_create(LEFT_ENCODER_A_PHASE_PIN, LEFT_ENCODER_B_PHASE_PIN, LEFT_PULSE_PER_REVOL, ENCODER_SAMPLE_TIME);
    right_encoder =
            ab_phase_encoder_create(RIGHT_ENCODER_B_PHASE_PIN, RIGHT_ENCODER_A_PHASE_PIN, RIGHT_PULSE_PER_REVOL, ENCODER_SAMPLE_TIME);
    ab_phase_encoder_enable(left_encoder);
    ab_phase_encoder_enable(right_encoder);

}

/*
 @ describetion: Get encoder value
 @ param:  NONE
 @ return: none
 @ author: Zhai weifeng
 @ date : 2020-9-9
 @ function : void  Robot_Encoder_Get_Vel(void)
*/
/*void  Robot_Encoder_Get_Vel(void)
{
    Back_Leftmoto.Encoder_Value   = (TIM1->CNT)-0x7fff;     //读取轮子的脉冲累计数
    Back_Rightmoto.Encoder_Value = (TIM4->CNT)-0x7fff;
//    rt_kprintf("Encoder_Value= %d\n",Tail_moto.Encoder_Value);
//    temp = Tail_moto.Encoder_Value*1.0;
    //计算轮子的线性速度，速度=（（轮子的直径 * 3.14 *（编码器脉冲数"读取的值" / 轮子一圈累计脉冲数"1000"））/ 采样周期"20ms"）
    Back_Leftmoto.Current_Speed = ((0.1884 * (Back_Leftmoto.Encoder_Value  / 390.0)) / 0.02);
    Back_Rightmoto.Current_Speed = -((0.1884 * (Back_Rightmoto.Encoder_Value  / 390.0)) / 0.02);

    TIM1->CNT = 0x7fff;     //清除尾轮脉冲数
    TIM4->CNT = 0x7fff;     //清除尾轮脉冲数

}*/
void  Robot_Encoder_Get_Vel(void)
{
    rt_int16_t left_rpm = encoder_measure_rpm(&(left_encoder->enc));
    rt_int16_t right_rpm = encoder_measure_rpm(&(right_encoder->enc));
    Back_Leftmoto.Current_Speed = (0.062 * Pi_v * left_rpm / 60) * kv;
    Back_Rightmoto.Current_Speed = (0.062 * Pi_v * right_rpm / 60) * kv;
//    rt_kprintf("left_rpm= %d,right_rpm= %d\n",left_rpm,right_rpm);
}


void Current_Speed_output(void)
{
    float temp;
    float vel;
    vel = (Back_Leftmoto.Current_Speed+Back_Rightmoto.Current_Speed)*0.5;
    if(vel>=0)
        rt_kprintf("Car vel is : %d.%d%d m/s\n",
                    (int)(vel),
                    (int)(vel*10)%10,
                    (int)(vel*100)%10);
    else {
        temp = -vel;
        rt_kprintf("Car vel is : -%d.%d%d m/s\n",
                            (int)(temp),
                            (int)(temp*10)%10,
                            (int)(temp*100)%10);
    }
}
/* USER CODE END 1 */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
