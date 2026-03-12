/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-09-09     21630       the first version
 */
#ifndef APPLICATIONS_INC_BOTTOM_STEERING_H_
#define APPLICATIONS_INC_BOTTOM_STEERING_H_

/**
high    0.5ms     1ms      1.5ms     2ms        2.5ms
angle    0         45       90       135         180
pwm     500       1000     1500      2000       2500
*/

#define STEERING_MIDDLE_VALE        1500
#define STEERING_POSITION_INIT      TIM_SetCompare1(TIM1,STEERING_MIDDLE_VALE)      //90


#define STEERING_MAX_ANGLE          24          // 舵机旋转的最大角度，左边和右边和右边各40°  30
//#define WHEEL_ANGLE_MAX           32          // 车轮相对于正前方的最大转动角度

#define P_STEER_WHEEL               1.0f        //  舵机旋转的最大角度/车轮相对于正前方的最大转动角度



#define     L           0.145f                  // 前后轮之间的距离，也叫轴距，单位m
#define     B           0.155f                  // 两个后轮的距离，也叫轮距， 单位m
#define     HALF_B      0.155f/2.0f
#define     PI          3.14159265f


extern float DiversionAngleVal;

void Ackerman_Kinematics(float DiversionAngle, float LinearX);

#endif /* APPLICATIONS_INC_BOTTOM_STEERING_H_ */
