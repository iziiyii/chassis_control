#include <bottom_pid.h>
#include <rtthread.h>
#include <rtdbg.h>
#include <bottom_pwm.h>
#include <bottom_uart.h>
#include "bottom_steering.h"
/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-08-11     10023       the first version
 */


short pwm_back;

float Set_speed;
float Kp = 22.6,Ki = 16.5,Kd = 11.0;
/*
 @ describetion: Moto speed PID control function
 @ param: float current_speed,float target_speed, unsigned char Moto_ID
 @ return: none
 @ author: Zhai weifeng
 @ date : 2019-4-14
 @ function : void EPRobot_moto_Control_speed(float current_speed,float target_speed, unsigned char Moto_ID)
*/
//#define _Debug_LineShow_
void EPRobot_moto_Control_speed(float current_speed,float target_speed,rt_uint8_t motor_id)
{
    float Error   = 0;
    float P_Error = 0;
    float I_Error = 0;
    float D_Error = 0;
    float add     = 0;
    int base = 0;

    if(motor_id == MOTO_LEFT)
    {

        Error = target_speed - current_speed;
        //Update the current one-two third-order error for the current proportional integral and differential calculation
        I_Error = Error;
        P_Error = Error - Back_Leftmoto.L_Error;
        D_Error = Error - 2*Back_Leftmoto.L_Error + Back_Leftmoto.LL_Error;

        //calculation current proportional integral and differential
        add = Kp * P_Error + Ki * I_Error + Kd * D_Error;
        if(add>PWM_once_LIMT)
           add = PWM_once_LIMT;
        else if(add<-PWM_once_LIMT)
           add = -PWM_once_LIMT;
        if(Back_Leftmoto.ESC_Output_PWM + add <=ESC_output_PWM_LIMT)
            Back_Leftmoto.ESC_Output_PWM += add;
        else
            Back_Leftmoto.ESC_Output_PWM = ESC_output_PWM_LIMT;

        if(Back_Leftmoto.ESC_Output_PWM + add >= -ESC_output_PWM_LIMT)
            Back_Leftmoto.ESC_Output_PWM += add;
        else
            Back_Leftmoto.ESC_Output_PWM = -ESC_output_PWM_LIMT;



        Back_Leftmoto.LL_Error = Back_Leftmoto.L_Error;
        Back_Leftmoto.L_Error = Error;

        if(Back_Leftmoto.ESC_Output_PWM > ESC_output_PWM_LIMT)  Back_Leftmoto.ESC_Output_PWM = ESC_output_PWM_LIMT;
        else if(Back_Leftmoto.ESC_Output_PWM < -ESC_output_PWM_LIMT)    Back_Leftmoto.ESC_Output_PWM = -ESC_output_PWM_LIMT;
        if(Error == 0 && Set_speed == 0)
        {
            Back_Leftmoto.L_Error = 0 ;
            Back_Leftmoto.LL_Error = 0;
            Back_Leftmoto.ESC_Output_PWM = 0;
        }
        if(Back_Leftmoto.ESC_Output_PWM>0)
            base =PWM_BASE;
        else if(Back_Leftmoto.ESC_Output_PWM<0)
            base =-PWM_BASE;

    }
    else if(motor_id == MOTO_RIGHT)
    {
        Error = target_speed - current_speed;
        //Update the current one-two third-order error for the current proportional integral and differential calculation
        I_Error = Error;
        P_Error = Error - Back_Rightmoto.L_Error;
        D_Error = Error - 2*Back_Rightmoto.L_Error + Back_Rightmoto.LL_Error;

        //calculation current proportional integral and differential
        add = Kp * P_Error + Ki * I_Error + Kd * D_Error;
        if(add>PWM_once_LIMT)
            add = PWM_once_LIMT;
        else if(add<-PWM_once_LIMT)
            add = -PWM_once_LIMT;

        if(Back_Rightmoto.ESC_Output_PWM + add <=ESC_output_PWM_LIMT)
            Back_Rightmoto.ESC_Output_PWM += add;
        else
            Back_Rightmoto.ESC_Output_PWM = ESC_output_PWM_LIMT;

        if(Back_Rightmoto.ESC_Output_PWM + add >= -ESC_output_PWM_LIMT)
            Back_Rightmoto.ESC_Output_PWM += add;
        else
            Back_Rightmoto.ESC_Output_PWM = -ESC_output_PWM_LIMT;

        Back_Rightmoto.LL_Error = Back_Rightmoto.L_Error;
        Back_Rightmoto.L_Error = Error;

        if(Back_Rightmoto.ESC_Output_PWM > ESC_output_PWM_LIMT)  Back_Rightmoto.ESC_Output_PWM = ESC_output_PWM_LIMT;
        else if(Back_Rightmoto.ESC_Output_PWM < -ESC_output_PWM_LIMT)    Back_Rightmoto.ESC_Output_PWM = -ESC_output_PWM_LIMT;
        if(Error == 0 && Set_speed == 0)
        {
            Back_Rightmoto.L_Error = 0 ;
            Back_Rightmoto.LL_Error = 0;
            Back_Rightmoto.ESC_Output_PWM = 0;
        }
        if(Back_Rightmoto.ESC_Output_PWM>0)
            base =PWM_BASE;
        else if(Back_Rightmoto.ESC_Output_PWM<0)
            base =-PWM_BASE;

    }



    #ifdef _Debug_LineShow_
    {
        send_data[0] = current_speed*1000;
        send_data[1] = target_speed*1000;
        send_data[2] = add;
        send_data[3] = Right_moto.ESC_Output_PWM;

        shanwai_send_data1((uint8_t*)&send_data,sizeof(send_data));
    }
    #endif
    // moto control function
    EPRobot_PWM_Output(Back_Leftmoto.ESC_Output_PWM+base,Back_Rightmoto.ESC_Output_PWM+base);
//    EPRobot_PWM_Output(500, 500);
}


static rt_thread_t tid1 = RT_NULL;
static void PID_thread1_entry(void *parameter)
{
    //rt_uint32_t count = 0;
    pwm_init();
    while (1)
    {
        if(IfConnect()==0)
        {
            Set_speed = 0;
            Forward_steer.Receive_Angle = 0;
        }
        Ackerman_Kinematics(Forward_steer.Receive_Angle, Set_speed);
        EPRobot_moto_Control_speed(Back_Leftmoto.Current_Speed, Back_Leftmoto.Target_Speed,MOTO_LEFT);//需要改参数
        EPRobot_moto_Control_speed(Back_Rightmoto.Current_Speed, Back_Rightmoto.Target_Speed,MOTO_RIGHT);//需要改参数
        rt_thread_mdelay(25);
    }
}

int PID_thread_start(void)
{
    /* 静态创建线程 */

    /* 初始化线程 1，名称是 thread1，入口是 thread1_entry*/
    tid1 = rt_thread_create("PID",
                   PID_thread1_entry,
                   RT_NULL,
                   512,
                   25,
                   5);
        /* 启动线程 */
        if (tid1 != RT_NULL)
            rt_thread_startup(tid1);

    return 0;
}

INIT_APP_EXPORT(PID_thread_start);
