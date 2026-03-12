
/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-08-11     10023       the first version
 */
#include <rtthread.h>
#include "board.h"

rt_uint16_t bat_low_cnt = 0,bat_mid_cnt = 0;
/*
 @ describetion: Board valtage LED show
 @ param: float valtage
 @ return: none
 @ author: Zhai weifeng
 @ date : 2020-9-9
 @ note:
 @ function void BAT_show_init(float valtage)
*/

void BAT_show_init(void)
{
    rt_pin_mode(BAT_LED1_PIN, PIN_MODE_OUTPUT);
    rt_pin_mode(BAT_LED2_PIN, PIN_MODE_OUTPUT);
    rt_pin_mode(BAT_LED3_PIN, PIN_MODE_OUTPUT);
    rt_pin_mode(BEEP_PIN, PIN_MODE_OUTPUT);
    rt_pin_mode(POWER_ON_PIN, PIN_MODE_OUTPUT);

    rt_pin_write(POWER_ON_PIN, PIN_HIGH);

}

rt_uint8_t EPRobot_BAT_Show(float valtage)
{

    if(valtage >= BAT_LIMIT_MAX)    //大于12.0v
    {
        //LED1 = LED2 = LED3 = 0;
        rt_pin_write(BAT_LED1_PIN, PIN_LOW);
        rt_pin_write(BAT_LED2_PIN, PIN_LOW);
        rt_pin_write(BAT_LED3_PIN, PIN_LOW);
        rt_pin_write(BEEP_PIN, PIN_LOW);
        bat_low_cnt = 0;
        bat_mid_cnt = 0;
        return BAT_STA_FULL;
    }
    if((valtage >= BAT_LIMIT_MIDDLE) && (valtage <= BAT_LIMIT_MAX))     //12.0v---11.0v
    {
        //LED1 = 1;
        //LED2 = LED3 = 0;
        rt_pin_write(BAT_LED1_PIN, PIN_HIGH);
        rt_pin_write(BAT_LED2_PIN, PIN_LOW);
        rt_pin_write(BAT_LED3_PIN, PIN_LOW);
        rt_pin_write(BEEP_PIN, PIN_LOW);
        bat_low_cnt = 0;
        bat_mid_cnt = 0;
        return BAT_STA_FULL;
    }
    if((valtage >= BAT_LIMIT_MIN) && (valtage <= BAT_LIMIT_MIDDLE))     //10.5---11.0
    {
        //LED1 = LED2 = 1;
        //LED3 = 0;
        rt_pin_write(BAT_LED1_PIN, PIN_HIGH);
        rt_pin_write(BAT_LED2_PIN, PIN_HIGH);
        rt_pin_write(BAT_LED3_PIN, PIN_LOW);
        rt_pin_write(BEEP_PIN, PIN_LOW);
        if(bat_mid_cnt++>200)
        {
            bat_mid_cnt = 201;
            return BAT_STA_MID;
        }
        else
        {
            return BAT_STA_FULL;
        }

    }
    if(valtage <= BAT_LIMIT_MIN)    //<10.5v
    {
        //LED1 = LED2 = LED3 = 1;
        rt_pin_write(BAT_LED1_PIN, PIN_HIGH);
        rt_pin_write(BAT_LED2_PIN, PIN_HIGH);
        rt_pin_write(BAT_LED3_PIN, PIN_HIGH);
        rt_pin_write(BEEP_PIN, PIN_HIGH);
        if(bat_low_cnt++>200)
        {
            bat_low_cnt = 201;
            return BAT_STA_LOW;
        }
        else
        {
            return BAT_STA_FULL;
        }
    }

}


