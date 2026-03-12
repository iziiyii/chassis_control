/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2021-03-11     21630       the first version
 */

#include <rtthread.h>

#include "bottom_delay.h"
#include "board.h"

int delay_thread_entry(void)
{
    while (1)
    {
        rt_thread_mdelay(500);
    }
}



