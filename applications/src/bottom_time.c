/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-08-13     10023       the first version
 */

#include <rtthread.h>
#include <bottom_encode.h>
#include <bottom_time.h>
#include <bottom_uart.h>

/* 定时器的控制块 */
static rt_timer_t timer1;
//static int cnt = 0;

/* 定时器 1 超时函数 */
static void timeout1(void *parameter)
{
//    rt_kprintf("periodic timer is timeout\n");
    Robot_Encoder_Get_Vel();
    ConnectCD();

}


int timer_sample(void)
{
    Robot_Encoder_Start();
    /* 创建定时器 1  周期定时器 */
    timer1 = rt_timer_create("timer1", timeout1,
                             RT_NULL, 20,
                             RT_TIMER_FLAG_PERIODIC);

    /* 启动定时器 1 */
    if (timer1 != RT_NULL)
        rt_timer_start(timer1);
    return 0;
}

/* 导出到 msh 命令列表中 */
MSH_CMD_EXPORT(timer_sample, timer sample);
