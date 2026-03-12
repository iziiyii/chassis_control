/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-08-11     10023       the first version
 */
#ifndef APPLICATIONS_INC_BOTTOM_PID_H_
#define APPLICATIONS_INC_BOTTOM_PID_H_

#include <rtthread.h>
#include <board.h>
#include <rtdevice.h>
#include <rtdbg.h>
#include <stdlib.h>
#include <string.h>


#define MOTO_LEFT       2
#define MOTO_RIGHT      3


#define MOTO_BACK       2
#define STEER_FORWARD   3

#define MOTO_FORWARD_INIT_PWM      1530
#define MOTO_BACK_INIT_PWM         1385
#define STEER_MID_PWM                   1500

#define PWM_once_LIMT                   20
#define PWM_BASE                        200
#define ESC_output_PWM_LIMT             980
#define ESC_angle_PWM_LIMIT             400
#define MOTO_DEAD_TIMER_COMPENSATION    200

extern float Set_speed;
extern float Kp,Ki,Kd;

void Huanyu_moto_MFAC_Control_speed(float current_speed,float target_speed);
void MFAC_DATA_output();

int thread1_sample(void);

#endif /* APPLICATIONS_INC_BOTTOM_PID_H_ */
