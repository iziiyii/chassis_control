/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-08-11     10023       the first version
 */
#ifndef APPLICATIONS_INC_BOTTOM_LED_H_
#define APPLICATIONS_INC_BOTTOM_LED_H_


#include <rtthread.h>
#include <board.h>
#include <rtdevice.h>
#include <rtdbg.h>
#include <stdlib.h>
#include <string.h>
#include <drivers/pin.h>


#define ON  1
#define OFF 0


#define BAT_LIMIT_MAX       12.0f
#define BAT_LIMIT_MIDDLE    11.0f
#define BAT_LIMIT_MIN       10.5f
#define BAT_LIMIT_10V       10.2f       //电压为10V自动断电

#define BAT_STA_FULL        0
#define BAT_STA_MID         1
#define BAT_STA_LOW         2

#define BEEP_ON_FULL        0
#define BEEP_CYCLE_FULL     100
#define BEEP_ON_MID         2
#define BEEP_CYCLE_MID      80
#define BEEP_ON_LOW         10
#define BEEP_CYCLE_LOW      30

#define POWER_ON_PIN     GET_PIN(D, 3)
#define BAT_LED1_PIN     GET_PIN(D, 4)
#define BAT_LED2_PIN     GET_PIN(D, 5)
#define BAT_LED3_PIN     GET_PIN(D, 6)
#define BEEP_PIN         GET_PIN(D, 7)

int led_init(void);                     //LED 灯初始化
int led_on(void);                       //LED 灯亮
int led_off(void);                      //LED 灯灭
int led_toggle(void);                   //LED 灯亮灭状态翻转
rt_uint8_t EPRobot_BAT_Show(float valtage);
void BAT_show_init(void);

#endif
