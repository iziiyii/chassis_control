/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-08-10     RT-Thread    first version
 */

#include <rtthread.h>
#include "board.h"
//#include "MPU6050.h"

#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

int main(void)
{
    rt_uint32_t cnt_led = 0,cnt_beep = 0;
    rt_uint32_t cnt_led_on,cnt_led_cycle,cnt_beep_on,cnt_beep_cycle;
    rt_uint8_t bat_sta;

    BAT_show_init();
    MX_DMA_Init();
    MX_ADC1_Init();
    adc_dma_start();
    timer_sample();

    while (1)
    {
        //set_PWM3_pulse(0);
//        LOG_D("Hello RT-Thread!");
        bat_sta = adc_vol_sample();
//        rt_kprintf("bat_sta = %d\n",bat_sta);
//        rt_kprintf("Laser_status = %d\n",Laser_status);
        //Current_Speed_output();
        //IMU_raw_data_output();
//        IMU_final_data_output();
        //MFAC_DATA_output();
//        rt_kprintf("kp=%d,ki=%d,kd=%d\r\n",(int)(Kp*10),(int)(Ki*10),(int)(Kd*10));
//        rt_kprintf("left_vc=%d,left_vt=%d,right_vc=%d,right_vt=%d,Back_Left_Lerr=%d,Back_Left_LLerr=%d,left_pwm=%d\r\n",
//                (short)(Back_Leftmoto.Current_Speed*1000),(short)(Back_Leftmoto.Target_Speed*1000),
//                (short)(Back_Rightmoto.Current_Speed*1000),(short)(Back_Rightmoto.Target_Speed*1000),
//                (short)(Back_Leftmoto.L_Error*1000),(short)(Back_Leftmoto.LL_Error*1000),
//                Back_Leftmoto.ESC_Output_PWM);
//        IMU_final_data_output();


        if(IfConnect() > 0)
        {
            cnt_led_on = 1;
            cnt_led_cycle = 3;
            if(Laser_status==2)
                EPRobot_Set_Laser_Max();
            else if(Laser_status==1)
                EPRobot_Set_Laser_Eco();
            else
                EPRobot_Set_Laser_Stop();
        }
        else
        {
            cnt_led_on = 20;
            cnt_led_cycle = 60;
            EPRobot_Set_Laser_Stop();
        }

        if(cnt_led++ % cnt_led_cycle < cnt_led_on)
        {
            rt_pin_write(POWER_ON_PIN, PIN_LOW);
        }
        else if(cnt_led++ % cnt_led_cycle < cnt_led_cycle)
        {
            rt_pin_write(POWER_ON_PIN, PIN_HIGH);
        }

        if(bat_sta == BAT_STA_FULL)
        {
            cnt_beep_on = BEEP_ON_FULL;
            cnt_beep_cycle = BEEP_CYCLE_FULL;
        }
        else if(bat_sta == BAT_STA_MID)
        {
            cnt_beep_on = BEEP_ON_MID;
            cnt_beep_cycle = BEEP_CYCLE_MID;
        }
        else if(bat_sta == BAT_STA_LOW)
        {
            cnt_beep_on = BEEP_ON_LOW;
            cnt_beep_cycle = BEEP_CYCLE_LOW;
        }


        if(cnt_beep++ % cnt_beep_cycle < cnt_beep_on)
        {
            rt_pin_write(BEEP_PIN, PIN_HIGH);
        }
        else if(cnt_beep++ % cnt_beep_cycle < cnt_beep_cycle)
        {
            rt_pin_write(BEEP_PIN, PIN_LOW);
        }

        rt_thread_mdelay(50);

    }

    return RT_EOK;
}
