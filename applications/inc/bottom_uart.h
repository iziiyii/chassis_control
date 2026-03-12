/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-08-11     10023       the first version
 */
#ifndef APPLICATIONS_INC_BOTTOM_UART_H_
#define APPLICATIONS_INC_BOTTOM_UART_H_

#include <rtthread.h>
#include <board.h>
#include <rtdevice.h>
#include <rtdbg.h>
#include <stdlib.h>
#include <string.h>


#define SAMPLE_UART_NAME       "uart4"
#define COM_MAX_CNT     20

#define WIFI_MODE_NAN       0
#define WIFI_MODE_AP        1
#define WIFI_MODE_CLIENT    2

struct raspi_info_str
{
    float cpu_temperature;
    float cpu_used;
    rt_uint16_t ram_total;
    rt_uint16_t ram_used;
    rt_uint16_t disk_total;
    rt_uint16_t disk_used;
    rt_uint8_t wlan_mode;
    rt_uint8_t wlan_ip[4];
    rt_uint8_t eth_ip[4];
};



//static rt_err_t uart_input(rt_device_t dev, rt_size_t size);
//static void serial_thread_entry(void *parameter);
//static int uart_sample(int argc, char *argv[]);

void ConnectReset(void);
void ConnectCD(void);
uint16_t IfConnect(void);

extern uint8_t connect_first;

#endif /* APPLICATIONS_INC_BOTTOM_UART_H_ */
