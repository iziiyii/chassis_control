#include <bottom_mfac.h>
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



//short pwm_back;

//float Set_speed;
//float Kp = 22.6,Ki = 16.5,Kd = 11.0;
/*
 @ describetion: Moto speed PID control function
 @ param: float current_speed,float target_speed, unsigned char Moto_ID
 @ return: none
 @ author: Zhai weifeng
 @ date : 2019-4-14
 @ function : void EPRobot_moto_Control_speed(float current_speed,float target_speed, unsigned char Moto_ID)
*/
//#define _Debug_LineShow_
void EPRobot_moto_MFAC_Control_speed(float current_speed,float target_speed,rt_uint8_t motor_id)
{

	//float nu=1;
    float eita =1;
    float miu =1;
    float rou=0.5;//越大效果越好
    float lamda =0.000003;//因为在此处fai的值是小于1的所以此处lamda要尽可能的小，越小效果越好（非常关键，关系到响应的快慢）

    if(motor_id == MOTO_LEFT)
    {
        //伪偏导数估计 fai(k,1:nu)=fai(k-1,1:nu)+eita*(y(k)-y(k-1)-fai(k-1,1:nu)*du(k-1,1:nu))*du(k-1,1:nu)/(miu+du(k-1,1:nu)*du(k-1,1:nu));
        Back_Leftmoto.fai=Back_Leftmoto.L_fai+eita*(Back_Leftmoto.L_ESC_Output_PWM-Back_Leftmoto.LL_ESC_Output_PWM)*(Back_Leftmoto.Current_Speed-Back_Leftmoto.L_Current_Speed-Back_Leftmoto.L_fai*(Back_Leftmoto.L_ESC_Output_PWM - Back_Leftmoto.LL_ESC_Output_PWM))/(miu+(Back_Leftmoto.L_ESC_Output_PWM-Back_Leftmoto.LL_ESC_Output_PWM)*(Back_Leftmoto.L_ESC_Output_PWM-Back_Leftmoto.LL_ESC_Output_PWM));
        if ((Back_Leftmoto.fai<pow(10,-5)) || pow(((Back_Leftmoto.L_ESC_Output_PWM-Back_Leftmoto.LL_ESC_Output_PWM)*(Back_Leftmoto.L_ESC_Output_PWM-Back_Leftmoto.LL_ESC_Output_PWM)),0.5)<pow(10,-5))
            Back_Leftmoto.fai=0.003;//参数不合适会是曲线震荡严重（超调后再次接近目标值后fai值会突变，导致pwm值迅速增加或减少，也就是产生震荡）

        //控制率算法 u(k) = u(k-1)+rou*fai(k,1)*(yd(k+1)-y(k))/(lamda+fai(k,1).^2);
		Back_Leftmoto.ESC_Output_PWM = Back_Leftmoto.L_ESC_Output_PWM + rou * Back_Leftmoto.fai*(Back_Leftmoto.Target_Speed - Back_Leftmoto.Current_Speed)/(lamda+Back_Leftmoto.fai*Back_Leftmoto.fai);//lamda+

		/* 避开PWM驱动电机的死区 -250 至 250 */
		if ((Back_Leftmoto.ESC_Output_PWM > 50 &&Back_Leftmoto.ESC_Output_PWM < PWM_BASE)||(Back_Leftmoto.ESC_Output_PWM>=-50&&Back_Leftmoto.ESC_Output_PWM<0))
		    Back_Leftmoto.ESC_Output_PWM = -PWM_BASE;
		else if ((Back_Leftmoto.ESC_Output_PWM > -PWM_BASE && Back_Leftmoto.ESC_Output_PWM < -50)||(Back_Leftmoto.ESC_Output_PWM>0 && Back_Leftmoto.ESC_Output_PWM<=50))
		    Back_Leftmoto.ESC_Output_PWM = PWM_BASE;

		//停车时直接停车，不用再计算。
		if (target_speed == 0)
		    Back_Leftmoto.ESC_Output_PWM = 0;

		//非线性系统线性化，计算下一时刻输出值  y(k+1)=y(k)+fai(k)(u(k)-u(k-1))
		Back_Leftmoto.N_Current_Speed = Back_Leftmoto.Current_Speed + Back_Leftmoto.fai*(Back_Leftmoto.ESC_Output_PWM-Back_Leftmoto.L_ESC_Output_PWM);

		//输入输出及中间数据更新
		Back_Leftmoto.L_Current_Speed = Back_Leftmoto.Current_Speed;
		Back_Leftmoto.Current_Speed = Back_Leftmoto.N_Current_Speed;
		Back_Leftmoto.LL_ESC_Output_PWM = Back_Leftmoto.L_ESC_Output_PWM;
        Back_Leftmoto.L_ESC_Output_PWM = Back_Leftmoto.ESC_Output_PWM;
		Back_Leftmoto.L_fai = Back_Leftmoto.fai;

		//限制电机正反转PWM的最大值
        if(Back_Leftmoto.ESC_Output_PWM > ESC_output_PWM_LIMT)  Back_Leftmoto.ESC_Output_PWM = ESC_output_PWM_LIMT;
        else if(Back_Leftmoto.ESC_Output_PWM < -ESC_output_PWM_LIMT)    Back_Leftmoto.ESC_Output_PWM = -ESC_output_PWM_LIMT;

    }

    else if(motor_id == MOTO_RIGHT)
    {
        //伪偏导数估计 fai(k,1:nu)=fai(k-1,1:nu)+eita*(y(k)-y(k-1)-fai(k-1,1:nu)*du(k-1,1:nu))*du(k-1,1:nu)/(miu+du(k-1,1:nu)*du(k-1,1:nu));
        Back_Rightmoto.fai=Back_Rightmoto.L_fai+eita*(Back_Rightmoto.Current_Speed-Back_Rightmoto.L_Current_Speed-Back_Rightmoto.L_fai*(Back_Rightmoto.L_ESC_Output_PWM - Back_Rightmoto.LL_ESC_Output_PWM))*(Back_Rightmoto.L_ESC_Output_PWM-Back_Rightmoto.LL_ESC_Output_PWM)/(miu+(Back_Rightmoto.L_ESC_Output_PWM-Back_Rightmoto.LL_ESC_Output_PWM)*(Back_Rightmoto.L_ESC_Output_PWM-Back_Rightmoto.LL_ESC_Output_PWM));
        if ((Back_Rightmoto.fai<pow(10,-5)) || pow(((Back_Rightmoto.L_ESC_Output_PWM-Back_Rightmoto.LL_ESC_Output_PWM)*(Back_Rightmoto.L_ESC_Output_PWM-Back_Rightmoto.LL_ESC_Output_PWM)),0.5)<pow(10,-5))
            Back_Rightmoto.fai=0.003;

        //控制率算法 u(k) = u(k-1)+rou*fai(k,1)*(yd(k+1)-y(k))/(lamda+fai(k,1).^2);
		Back_Rightmoto.ESC_Output_PWM = Back_Rightmoto.L_ESC_Output_PWM + rou * Back_Rightmoto.fai*(Back_Rightmoto.Target_Speed - Back_Rightmoto.Current_Speed)/(lamda+Back_Rightmoto.fai*Back_Rightmoto.fai);//lamda+

        /* 避开PWM驱动电机的死区 -320 至 320 */
        if ((Back_Rightmoto.ESC_Output_PWM >= 0 &&Back_Rightmoto.ESC_Output_PWM < PWM_BASE)||(Back_Rightmoto.ESC_Output_PWM>=-50&&Back_Rightmoto.ESC_Output_PWM<0))
            Back_Rightmoto.ESC_Output_PWM = -PWM_BASE;
        else if ((Back_Rightmoto.ESC_Output_PWM > -PWM_BASE && Back_Rightmoto.ESC_Output_PWM < 0)||(Back_Rightmoto.ESC_Output_PWM>0 && Back_Rightmoto.ESC_Output_PWM<=50))
            Back_Rightmoto.ESC_Output_PWM = PWM_BASE;

        //停车时直接停车，不用再计算。
        if (target_speed == 0)
            Back_Rightmoto.ESC_Output_PWM = 0;
		//非线性系统线性化，计算下一时刻输出值 y(k+1)=y(k)+fai(k)(u(k)-u(k-1))
		Back_Rightmoto.N_Current_Speed = Back_Rightmoto.Current_Speed + Back_Rightmoto.fai*(Back_Rightmoto.ESC_Output_PWM-Back_Rightmoto.L_ESC_Output_PWM);

		//输入输出及中间数据更新
		Back_Rightmoto.L_Current_Speed = Back_Rightmoto.Current_Speed;
		Back_Rightmoto.Current_Speed = Back_Rightmoto.N_Current_Speed;
		Back_Rightmoto.LL_ESC_Output_PWM = Back_Rightmoto.L_ESC_Output_PWM;
        Back_Rightmoto.L_ESC_Output_PWM = Back_Rightmoto.ESC_Output_PWM;
		Back_Rightmoto.L_fai = Back_Rightmoto.fai;

		//限制电机正反转PWM的最大值
        if(Back_Rightmoto.ESC_Output_PWM > ESC_output_PWM_LIMT)  Back_Rightmoto.ESC_Output_PWM = ESC_output_PWM_LIMT;
        else if(Back_Rightmoto.ESC_Output_PWM < -ESC_output_PWM_LIMT)    Back_Rightmoto.ESC_Output_PWM = -ESC_output_PWM_LIMT;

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
    //EPRobot_PWM_Output(Back_Leftmoto.ESC_Output_PWM+base,Back_Rightmoto.ESC_Output_PWM+base);
	EPRobot_PWM_Output(Back_Leftmoto.ESC_Output_PWM,Back_Rightmoto.ESC_Output_PWM);
    //EPRobot_PWM_Output(100, 100);
}

void MFAC_DATA_output(void)
{
    int ESC_Output_PWM;
    float Fai;
    float Fai_temp;
    float current_speed;
    float target_speed;
    float target_temp;
    float current_temp;
    ESC_Output_PWM = Back_Leftmoto.ESC_Output_PWM;
    Fai = Back_Leftmoto.fai;
    target_speed = Back_Leftmoto.Target_Speed;
    current_speed = Back_Leftmoto.Current_Speed;
    if (Fai>=0 && target_speed>=0)
      {
        if (current_speed>=0)
            rt_kprintf("ESC_Output_PWM: %d, fai: %d.%d%d, Target_Speed: %d.%d%d, Current_Speed: %d.%d%d\n",
                ESC_Output_PWM,
                (int)(Fai),
                (int)(Fai*10)%10,
                (int)(Fai*100)%10,
                (int)(target_speed),
                (int)(target_speed*10)%10,
                (int)(target_speed*100)%10,
                (int)(current_speed),
                (int)(current_speed*10)%10,
                (int)(current_speed*100)%10);
        else if (current_speed < 0)
            {
                current_temp = -current_speed;
                rt_kprintf("ESC_Output_PWM: %d, fai: %d.%d%d, Target_Speed: %d.%d%d, Current_Speed: -%d.%d%d\n",
                    ESC_Output_PWM,
                    (int)(Fai),
                    (int)(Fai*10)%10,
                    (int)(Fai*100)%10,
                    (int)(target_speed),
                    (int)(target_speed*10)%10,
                    (int)(target_speed*100)%10,
                    (int)(current_temp),
                    (int)(current_temp*10)%10,
                    (int)(current_temp*100)%10);
            }
      }

    else if(Fai<0 && target_speed>=0)
      {
        if (current_speed>=0)
            {
                Fai_temp = -Fai;
                rt_kprintf("ESC_Output_PWM: %d, fai: -%d.%d%d, Target_Speed: %d.%d%d, Current_Speed: %d.%d%d\n",
                        ESC_Output_PWM,
                        (int)(Fai_temp),
                        (int)(Fai_temp*10)%10,
                        (int)(Fai_temp*100)%10,
                        (int)(target_speed),
                        (int)(target_speed*10)%10,
                        (int)(target_speed*100)%10,
                        (int)(current_speed),
                        (int)(current_speed*10)%10,
                        (int)(current_speed*100)%10);
            }
        else if (current_speed < 0)
            {
                current_temp = -current_speed;
                Fai_temp = -Fai;
                rt_kprintf("ESC_Output_PWM: %d, fai: -%d.%d%d, Target_Speed: %d.%d%d, Current_Speed: -%d.%d%d\n",
                        ESC_Output_PWM,
                        (int)(Fai_temp),
                        (int)(Fai_temp*10)%10,
                        (int)(Fai_temp*100)%10,
                        (int)(target_speed),
                        (int)(target_speed*10)%10,
                        (int)(target_speed*100)%10,
                        (int)(current_temp),
                        (int)(current_temp*10)%10,
                        (int)(current_temp*100)%10);
            }
      }

    else if(Fai<0 && target_speed<0)
      {
        if (current_speed>=0)
            {
                Fai_temp = -Fai;
                target_temp = -target_speed;
                rt_kprintf("ESC_Output_PWM: %d, fai: -%d.%d%d, Target_Speed: -%d.%d%d, Current_Speed: %d.%d%d\n",
                        ESC_Output_PWM,
                        (int)(Fai_temp),
                        (int)(Fai_temp*10)%10,
                        (int)(Fai_temp*100)%10,
                        (int)(target_temp),
                        (int)(target_temp*10)%10,
                        (int)(target_temp*100)%10,
                        (int)(current_speed),
                        (int)(current_speed*10)%10,
                        (int)(current_speed*100)%10);
            }
        else if (current_speed < 0)
            {
                current_temp = -current_speed;
                Fai_temp = -Fai;
                target_temp = -target_speed;
                rt_kprintf("ESC_Output_PWM: %d, fai: -%d.%d%d, Target_Speed: -%d.%d%d, Current_Speed: -%d.%d%d\n",
                        ESC_Output_PWM,
                        (int)(Fai_temp),
                        (int)(Fai_temp*10)%10,
                        (int)(Fai_temp*100)%10,
                        (int)(target_temp),
                        (int)(target_temp*10)%10,
                        (int)(target_temp*100)%10,
                        (int)(current_temp),
                        (int)(current_temp*10)%10,
                        (int)(current_temp*100)%10);
            }
      }

    else if(Fai>=0 && target_speed<0)
      {
        if (current_speed>=0)
            {
                target_temp = -target_speed;
                rt_kprintf("ESC_Output_PWM: %d, fai: %d.%d%d, Target_Speed: -%d.%d%d, Current_Speed: %d.%d%d\n",
                        ESC_Output_PWM,
                        (int)(Fai),
                        (int)(Fai*10)%10,
                        (int)(Fai*100)%10,
                        (int)(target_temp),
                        (int)(target_temp*10)%10,
                        (int)(target_temp*100)%10,
                        (int)(current_speed),
                        (int)(current_speed*10)%10,
                        (int)(current_speed*100)%10);
            }
        else if (current_speed < 0)
            {
                current_temp = -current_speed;
                target_temp = -target_speed;
                rt_kprintf("ESC_Output_PWM: %d, fai: %d.%d%d, Target_Speed: -%d.%d%d, Current_Speed: -%d.%d%d\n",
                        ESC_Output_PWM,
                        (int)(Fai),
                        (int)(Fai*10)%10,
                        (int)(Fai*100)%10,
                        (int)(target_temp),
                        (int)(target_temp*10)%10,
                        (int)(target_temp*100)%10,
                        (int)(current_temp),
                        (int)(current_temp*10)%10,
                        (int)(current_temp*100)%10);
            }
      }
}


static rt_thread_t tid1 = RT_NULL;
static void MFAC_thread1_entry(void *parameter)
{
//    Back_Leftmoto.L_Current_Speed = 0;
//    Back_Leftmoto.L_Current_Speed = 0.01;
//    Back_Leftmoto.LL_ESC_Output_PWM = 0;
//    Back_Leftmoto.L_ESC_Output_PWM = PWM_BASE;
//    Back_Leftmoto.L_fai = 0.002;
//
//    Back_Rightmoto.L_Current_Speed = 0;
//    Back_Rightmoto.L_Current_Speed = 0.01;
//    Back_Rightmoto.LL_ESC_Output_PWM = 0;
//    Back_Rightmoto.L_ESC_Output_PWM = PWM_BASE;
//    Back_Rightmoto.L_fai = 0.002;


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
        EPRobot_moto_MFAC_Control_speed(Back_Leftmoto.Current_Speed, Back_Leftmoto.Target_Speed,MOTO_LEFT);//需要改参数
        EPRobot_moto_MFAC_Control_speed(Back_Rightmoto.Current_Speed, Back_Rightmoto.Target_Speed,MOTO_RIGHT);//需要改参数
//        EPRobot_moto_Control_speed(Back_Leftmoto.Current_Speed, 1.2,MOTO_LEFT);//需要改参数
//        EPRobot_moto_Control_speed(Back_Rightmoto.Current_Speed, 1.2,MOTO_RIGHT);//需要改参数
        rt_thread_mdelay(30);
    }
}

int MFAC_thread_start(void)
{
    /* 静态创建线程 */

    /* 初始化线程 1，名称是 thread1，入口是 thread1_entry*/
    tid1 = rt_thread_create("MFAC",
                   MFAC_thread1_entry,
                   RT_NULL,
                   512,
                   25,
                   5);
        /* 启动线程 */
        if (tid1 != RT_NULL)
            rt_thread_startup(tid1);

    return 0;
}

//INIT_APP_EXPORT(MFAC_thread_start);
