/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-08-10     10023       the first version
 */
#ifndef APPLICATIONS_INC_BOTTOM_ENCODE_H_
#define APPLICATIONS_INC_BOTTOM_ENCODE_H_

#include <rtthread.h>
#include <board.h>
#include <rtdevice.h>
#include <rtdbg.h>
#include <stdlib.h>
#include <string.h>
#include <bottom_pwm.h>

#define ENCODER_TTL_COUNT_VALUE     933.0f
#define ROBOT_INITIATIVE_DIAMETER   0.067f  //Ö÷¶¯ÂÖÖ±¾¶
#define CONTROL_TIMER_CYCLE         0.05f
#define Pi_v                        3.141592653f
#define Base_Width                  0.168f
#define kv                          1.0f//1.53f //1.32f

// ENCODER
#define LEFT_ENCODER_A_PHASE_PIN    GET_PIN(E, 9)
#define LEFT_ENCODER_B_PHASE_PIN    GET_PIN(E, 11)
#define RIGHT_ENCODER_A_PHASE_PIN   GET_PIN(D, 12)
#define RIGHT_ENCODER_B_PHASE_PIN   GET_PIN(D, 13)
#define LEFT_PULSE_PER_REVOL           1560      // Real value 2000
#define RIGHT_PULSE_PER_REVOL          1560      // Real value 2000
#define ENCODER_SAMPLE_TIME         20



enum encoder_direction
{
    ENCODER_DIR_FORWARD,
    ENCODER_DIR_BACKWARD,
};

typedef struct encoder *encoder_t;

struct encoder
{
    rt_int32_t              pulse_count;    /* absolute pulse number in total */
    rt_uint16_t             pulse_revol;    /* pulse number per revolution */
    rt_uint16_t             sample_time;    /* sample time in microseconds for speed measurement */
    rt_tick_t               last_time;
    rt_int32_t              last_count;
    rt_int16_t              cps;
    enum encoder_direction  dir;
    rt_err_t                (*enable)(void *enc);
    rt_err_t                (*disable)(void *enc);
    rt_err_t                (*destroy)(void *enc);
};

encoder_t       encoder_create(rt_size_t size, rt_uint16_t sample_time);
rt_err_t        encoder_destroy(encoder_t enc);
rt_err_t        encoder_enable(encoder_t enc);                                      /* start measurement */
rt_err_t        encoder_disable(encoder_t enc);                                     /* stop measurement */
rt_err_t        encoder_reset(encoder_t enc);                                       /* set pulse_count to 0 */

rt_err_t        encoder_set_sample_time(encoder_t enc, rt_uint16_t sample_time);    /* set sample time */

/** rpm = pulse_count / sample_time(ms) / pulse_revol * 1000 * 60 **/
rt_int32_t      encoder_read(encoder_t enc);                                        /* return pulse_count */
rt_int16_t      encoder_measure_cps(encoder_t enc);                                 /* pulse_count per second */
rt_int16_t      encoder_measure_rpm(encoder_t enc);


struct ab_phase_encoder;
typedef struct ab_phase_encoder *ab_phase_encoder_t;

ab_phase_encoder_t ab_phase_encoder_create(rt_base_t pin_a, rt_base_t pin_b, rt_uint16_t pulse_revol, rt_uint16_t sample_time);

void Robot_Encoder_Start(void);
void Robot_Encoder_Get_Vel(void);
void Current_Speed_output(void);


#endif /* APPLICATIONS_INC_BOTTOM_ENCODE_H_ */
