/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-08-10     10023       the first version
 */
#ifndef APPLICATIONS_INC_BOTTOM_ADC_H_
#define APPLICATIONS_INC_BOTTOM_ADC_H_

#include <rtthread.h>
#include <rtdevice.h>
#include "board.h"

#define FACTOR_ADC 0.81534
#define REFER_VOLTAGE       330         /* �ο���ѹ 3.3V,���ݾ��ȳ���100����2λС��*/
#define CONVERT_BITS        (1 << 12)   /* ת��λ��Ϊ12λ */

extern ADC_HandleTypeDef hadc1;

extern float vol_bat_temp[2];

void MX_ADC1_Init(void);
void MX_DMA_Init(void);
void adc_dma_start(void);
void HAL_ADC_MspInit(ADC_HandleTypeDef* adcHandle);
void HAL_ADC_MspDeInit(ADC_HandleTypeDef* adcHandle);

rt_uint8_t adc_vol_sample(void);


#endif /* APPLICATIONS_INC_BOTTOM_ADC_H_ */
