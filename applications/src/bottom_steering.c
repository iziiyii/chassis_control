/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-09-09     21630       the first version
 */
#include "bottom_steering.h"
#include "bottom_pwm.h"
#include <math.h>

/*
 @ describetion: Steering angle control
 @ param: angle: wheel angle
 @ return: none
 @ author: Zhai weifeng
 @ date : 2020-9-9
 @ function : void  EPRobot_Steering_position(float angle)
*/
float DiversionAngleVal = 0.0;
void  EPRobot_Steering_position(float angle)
{
    unsigned short Pwm_Output = 0;
    angle = angle * 180.0 / PI * P_STEER_WHEEL;

    if(angle > STEERING_MAX_ANGLE) angle = STEERING_MAX_ANGLE;      //左右角度限制
    else if (angle < -STEERING_MAX_ANGLE) angle = -STEERING_MAX_ANGLE;

    //for testing car Steering
//    angle = STEERING_MAX_ANGLE;
    //for testing car Steering

    Pwm_Output = fabs(angle) * 11;          //每一度增加11的pwm值
    DiversionAngleVal = angle;              //用于上传前轮的转向角度
    if(angle>0)
        Forward_steer.ESC_Output_PWM = STEERING_MIDDLE_VALE - Pwm_Output;
    else
        Forward_steer.ESC_Output_PWM = STEERING_MIDDLE_VALE + Pwm_Output;
    EPRobot_steering_Output(Forward_steer.ESC_Output_PWM);
}


//后轮电子差速实现
//两个后轮速度是关于转向角度和当前车速的函数
/*
 @ describetion: Electronic differential realization
 @ param: Diversion: wheel Diversion
          LinearX: X speed
 @ return: none
 @ author: Zhai weifeng
 @ date : 2020-9-9
 @ function : void  void Ackerman_Kinematics(float Diversion, float LinearX)
 @ Vin  = U - U*B/2 / L/tan(Omega)
 @ Vout = U + U*B/2 / L/tan(Omega)
*/
void Ackerman_Kinematics(float DiversionAngle, float LinearX)
{
    float Vin, Vout;
    float rotateRadius,dif;

    EPRobot_Steering_position(DiversionAngle);

    if(DiversionAngle == 0)
    {
        Back_Leftmoto.Target_Speed = Back_Rightmoto.Target_Speed = LinearX;
        return;
    }
    rotateRadius = L / tan(fabs(DiversionAngleVal));  //前轮的实际转向角度
    dif = LinearX * HALF_B / rotateRadius;
    if(dif>LinearX)
        dif = LinearX;
    if(LinearX>0)
    {
        Vin  = LinearX + dif*0.2;
        Vout = LinearX - dif*0.2;
    }
    else
    {
        Vin  = LinearX - dif*0.2;
        Vout = LinearX + dif*0.2;
    }


    (DiversionAngle > 0)?(Back_Leftmoto.Target_Speed  = Vin, Back_Rightmoto.Target_Speed = Vout)\
                        :(Back_Leftmoto.Target_Speed  = Vout, Back_Rightmoto.Target_Speed = Vin);
}


