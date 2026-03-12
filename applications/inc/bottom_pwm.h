/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-08-11     10023       the first version
 */
#ifndef APPLICATIONS_INC_BOTTOM_PWM_H_
#define APPLICATIONS_INC_BOTTOM_PWM_H_

#include <rtthread.h>
#include <board.h>
#include <rtdevice.h>
#include <rtdbg.h>
#include <stdlib.h>
#include <string.h>


#define LASER_MAX       20000
#define LASER_ECO       5200
#define LASER_STOP      0

//extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim5;
extern TIM_HandleTypeDef htim8;

extern rt_uint16_t Laser_status;


typedef struct _Moto_
{
//    uint64_t Encoder_Value;
//    float Current_Speed;
//    float Target_Speed;
//    int ESC_Output_PWM;
//    float L_Error;
//    float LL_Error;

    float N_Current_Speed;
    float Current_Speed;//
    float L_Current_Speed;

    float Target_Speed;//

    int ESC_Output_PWM;//
    int L_ESC_Output_PWM;
    int LL_ESC_Output_PWM;

    float fai;
    float L_fai;
    float LL_fai;

    uint64_t Encoder_Value;//
    float L_Error;//
    float LL_Error;//

}_Moto_Str;

typedef struct _Steer_
{
    float Receive_Angle;
    int ESC_Output_PWM;
    float L_Error;
    float LL_Error;
}_Steer_Str;


extern _Moto_Str Back_Leftmoto,Back_Rightmoto;;
extern _Steer_Str Forward_steer;

//void MX_TIM1_Init(void);
void MX_TIM2_Init(void);
void MX_TIM3_Init(void);
void MX_TIM5_Init(void);
void MX_TIM8_Init(void);

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

//void MX_TIM3_Init(void);
//void MX_TIM8_Init(void);

//void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);
//static int pwm_output(int argc, char *argv[]);

void pwm_init(void);
void EPRobot_action_output(signed short Moto_Left,signed short Moto_Right,signed short Steer_Forword);
void EPRobot_steering_Output(signed short angle);
void EPRobot_PWM_Output(signed short Moto_Left,signed short Moto_Right);
void EPRobot_Set_Laser_Max(void);
void EPRobot_Set_Laser_Eco(void);
void EPRobot_Set_Laser_Stop(void);


int thread2_sample(void);

#endif /* APPLICATIONS_INC_BOTTOM_PWM_H_ */
