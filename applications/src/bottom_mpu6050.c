/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-08-22     21630       the first version
 */

#include "bottom_mpu6050.h"
//#include "bottom_uart.h"

extern uint8_t connect_first;




/*I2C_HandleTypeDef hi2c3;

 I2C3 init function
void MX_I2C3_Init(void)
{

  hi2c3.Instance = I2C3;
  hi2c3.Init.ClockSpeed = 400000;
  hi2c3.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c3.Init.OwnAddress1 = 0;
  hi2c3.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c3.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c3.Init.OwnAddress2 = 0;
  hi2c3.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c3.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c3) != HAL_OK)
  {
    Error_Handler();
  }

}

void HAL_I2C_MspInit(I2C_HandleTypeDef* i2cHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(i2cHandle->Instance==I2C3)
  {
   USER CODE BEGIN I2C3_MspInit 0

   USER CODE END I2C3_MspInit 0

    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    *I2C3 GPIO Configuration
    PC9     ------> I2C3_SDA
    PA8     ------> I2C3_SCL

    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF4_I2C3;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_8;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF4_I2C3;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

     I2C3 clock enable
    __HAL_RCC_I2C3_CLK_ENABLE();
   USER CODE BEGIN I2C3_MspInit 1

   USER CODE END I2C3_MspInit 1
  }
}

void HAL_I2C_MspDeInit(I2C_HandleTypeDef* i2cHandle)
{

  if(i2cHandle->Instance==I2C3)
  {
   USER CODE BEGIN I2C3_MspDeInit 0

   USER CODE END I2C3_MspDeInit 0
     Peripheral clock disable
    __HAL_RCC_I2C3_CLK_DISABLE();

    *I2C3 GPIO Configuration
    PC9     ------> I2C3_SDA
    PA8     ------> I2C3_SCL

    HAL_GPIO_DeInit(GPIOC, GPIO_PIN_9);

    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_8);

   USER CODE BEGIN I2C3_MspDeInit 1

   USER CODE END I2C3_MspDeInit 1
  }
}*/


float fast_atan_table[257] =
{
    0.000000e+00, 3.921549e-03, 7.842976e-03, 1.176416e-02,
    1.568499e-02, 1.960533e-02, 2.352507e-02, 2.744409e-02,
    3.136226e-02, 3.527947e-02, 3.919560e-02, 4.311053e-02,
    4.702413e-02, 5.093629e-02, 5.484690e-02, 5.875582e-02,
    6.266295e-02, 6.656816e-02, 7.047134e-02, 7.437238e-02,
    7.827114e-02, 8.216752e-02, 8.606141e-02, 8.995267e-02,
    9.384121e-02, 9.772691e-02, 1.016096e-01, 1.054893e-01,
    1.093658e-01, 1.132390e-01, 1.171087e-01, 1.209750e-01,
    1.248376e-01, 1.286965e-01, 1.325515e-01, 1.364026e-01,
    1.402496e-01, 1.440924e-01, 1.479310e-01, 1.517652e-01,
    1.555948e-01, 1.594199e-01, 1.632403e-01, 1.670559e-01,
    1.708665e-01, 1.746722e-01, 1.784728e-01, 1.822681e-01,
    1.860582e-01, 1.898428e-01, 1.936220e-01, 1.973956e-01,
    2.011634e-01, 2.049255e-01, 2.086818e-01, 2.124320e-01,
    2.161762e-01, 2.199143e-01, 2.236461e-01, 2.273716e-01,
    2.310907e-01, 2.348033e-01, 2.385093e-01, 2.422086e-01,
    2.459012e-01, 2.495869e-01, 2.532658e-01, 2.569376e-01,
    2.606024e-01, 2.642600e-01, 2.679104e-01, 2.715535e-01,
    2.751892e-01, 2.788175e-01, 2.824383e-01, 2.860514e-01,
    2.896569e-01, 2.932547e-01, 2.968447e-01, 3.004268e-01,
    3.040009e-01, 3.075671e-01, 3.111252e-01, 3.146752e-01,
    3.182170e-01, 3.217506e-01, 3.252758e-01, 3.287927e-01,
    3.323012e-01, 3.358012e-01, 3.392926e-01, 3.427755e-01,
    3.462497e-01, 3.497153e-01, 3.531721e-01, 3.566201e-01,
    3.600593e-01, 3.634896e-01, 3.669110e-01, 3.703234e-01,
    3.737268e-01, 3.771211e-01, 3.805064e-01, 3.838825e-01,
    3.872494e-01, 3.906070e-01, 3.939555e-01, 3.972946e-01,
    4.006244e-01, 4.039448e-01, 4.072558e-01, 4.105574e-01,
    4.138496e-01, 4.171322e-01, 4.204054e-01, 4.236689e-01,
    4.269229e-01, 4.301673e-01, 4.334021e-01, 4.366272e-01,
    4.398426e-01, 4.430483e-01, 4.462443e-01, 4.494306e-01,
    4.526070e-01, 4.557738e-01, 4.589307e-01, 4.620778e-01,
    4.652150e-01, 4.683424e-01, 4.714600e-01, 4.745676e-01,
    4.776654e-01, 4.807532e-01, 4.838312e-01, 4.868992e-01,
    4.899573e-01, 4.930055e-01, 4.960437e-01, 4.990719e-01,
    5.020902e-01, 5.050985e-01, 5.080968e-01, 5.110852e-01,
    5.140636e-01, 5.170320e-01, 5.199904e-01, 5.229388e-01,
    5.258772e-01, 5.288056e-01, 5.317241e-01, 5.346325e-01,
    5.375310e-01, 5.404195e-01, 5.432980e-01, 5.461666e-01,
    5.490251e-01, 5.518738e-01, 5.547124e-01, 5.575411e-01,
    5.603599e-01, 5.631687e-01, 5.659676e-01, 5.687566e-01,
    5.715357e-01, 5.743048e-01, 5.770641e-01, 5.798135e-01,
    5.825531e-01, 5.852828e-01, 5.880026e-01, 5.907126e-01,
    5.934128e-01, 5.961032e-01, 5.987839e-01, 6.014547e-01,
    6.041158e-01, 6.067672e-01, 6.094088e-01, 6.120407e-01,
    6.146630e-01, 6.172755e-01, 6.198784e-01, 6.224717e-01,
    6.250554e-01, 6.276294e-01, 6.301939e-01, 6.327488e-01,
    6.352942e-01, 6.378301e-01, 6.403565e-01, 6.428734e-01,
    6.453808e-01, 6.478788e-01, 6.503674e-01, 6.528466e-01,
    6.553165e-01, 6.577770e-01, 6.602282e-01, 6.626701e-01,
    6.651027e-01, 6.675261e-01, 6.699402e-01, 6.723452e-01,
    6.747409e-01, 6.771276e-01, 6.795051e-01, 6.818735e-01,
    6.842328e-01, 6.865831e-01, 6.889244e-01, 6.912567e-01,
    6.935800e-01, 6.958943e-01, 6.981998e-01, 7.004964e-01,
    7.027841e-01, 7.050630e-01, 7.073330e-01, 7.095943e-01,
    7.118469e-01, 7.140907e-01, 7.163258e-01, 7.185523e-01,
    7.207701e-01, 7.229794e-01, 7.251800e-01, 7.273721e-01,
    7.295557e-01, 7.317307e-01, 7.338974e-01, 7.360555e-01,
    7.382053e-01, 7.403467e-01, 7.424797e-01, 7.446045e-01,
    7.467209e-01, 7.488291e-01, 7.509291e-01, 7.530208e-01,
    7.551044e-01, 7.571798e-01, 7.592472e-01, 7.613064e-01,
    7.633576e-01, 7.654008e-01, 7.674360e-01, 7.694633e-01,
    7.714826e-01, 7.734940e-01, 7.754975e-01, 7.774932e-01,
    7.794811e-01, 7.814612e-01, 7.834335e-01, 7.853983e-01,
    7.853983e-01
};


//快速平方根算法
float my_sqrt(float number)
{
    long i;
    float x, y;
    const float f = 1.5F;
    x = number * 0.5F;
    y = number;
    i = * ( long * ) &y;
    i = 0x5f3759df - ( i >> 1 );

    y = * ( float * ) &i;
    y = y * ( f - ( x * y * y ) );
    y = y * ( f - ( x * y * y ) );
    return number * y;
}



#define MPU6050_I2C_BUS_NAME          "i2c3"  /* 传感器连接的I2C总线设备名称 */
static struct rt_i2c_bus_device *i2c_bus = RT_NULL;     /* I2C总线设备句柄 */

/* 写传感器寄存器 */
rt_err_t mpu6050_write_reg(struct rt_i2c_bus_device *bus, rt_uint8_t reg, rt_uint8_t data)
{
    rt_int8_t res = 0;
    struct rt_i2c_msg msgs;
    rt_uint8_t buf[2] = {reg, data};

    msgs.addr  = MPU6050_ADDR;    /* slave address */
    msgs.flags = RT_I2C_WR;        /* write flag */
    msgs.buf   = buf;              /* Send data pointer */
    msgs.len   = 2;

    if (rt_i2c_transfer(bus, &msgs, 1) == 1)
    {
        res = RT_EOK;
    }
    else
    {
        res = -RT_ERROR;
    }

    return res;
}


/* 读传感器寄存器数据 */
rt_err_t mpu6050_read_regs(struct rt_i2c_bus_device *bus, rt_uint8_t reg, rt_uint8_t len, rt_uint8_t *buf)
{
    rt_int8_t res = 0;
    struct rt_i2c_msg msgs[2];

    msgs[0].addr  = MPU6050_ADDR;    /* Slave address */
    msgs[0].flags = RT_I2C_WR;        /* Write flag */
    msgs[0].buf   = &reg;             /* Slave register address */
    msgs[0].len   = 1;                /* Number of bytes sent */

    msgs[1].addr  = MPU6050_ADDR;    /* Slave address */
    msgs[1].flags = RT_I2C_RD;        /* Read flag */
    msgs[1].buf   = buf;              /* Read data pointer */
    msgs[1].len   = len;              /* Number of bytes read */

    if (rt_i2c_transfer(bus, msgs, 2) == 2)
    {
        res = RT_EOK;
    }
    else
    {
        res = -RT_ERROR;
    }
    return res;
}


rt_uint8_t mpu6050_buffer[14];

void MPU6050_Read(struct rt_i2c_bus_device *bus)
{
    mpu6050_read_regs(bus, MPU6050_RA_ACCEL_XOUT_H, 14, mpu6050_buffer);
}

/**************************实现函数********************************************
*函数原型:      void MPU6050_writeBit(u8 dev, u8 reg, u8 bitNum, u8 data)
*功　　能:    读 修改 写 指定设备 指定寄存器一个字节 中的1个位
输入  dev  目标设备地址
reg    寄存器地址
bitNum  要修改目标字节的bitNum位
data  为0 时，目标位将被清0 否则将被置位
返回   成功 为1
失败为0
*******************************************************************************/
rt_uint8_t mpu6050_ok = 0;

void MPU6050_writeBit(struct rt_i2c_bus_device *bus, rt_uint8_t reg, rt_uint8_t bitNum, rt_uint8_t data)
{
    rt_uint8_t b;
    mpu6050_read_regs(bus, reg, 1, &b);
    b = (data != 0) ? (b | (1 << bitNum)) : (b & ~(1 << bitNum));
    mpu6050_write_reg(bus, reg, b);
}

/**************************实现函数********************************************
*函数原型:     void MPU6050_writeBits(u8 dev,u8 reg,u8 bitStart,u8 length,u8 data)
*功　　能:      读 修改 写 指定设备 指定寄存器一个字节 中的多个位
输入  dev  目标设备地址
reg    寄存器地址
bitStart  目标字节的起始位
length   位长度
data    存放改变目标字节位的值
返回   成功 为1
失败为0
*******************************************************************************/
void MPU6050_writeBits(struct rt_i2c_bus_device *bus,rt_uint8_t reg,rt_uint8_t bitStart,rt_uint8_t length,rt_uint8_t data)
{

    rt_uint8_t b,mask;
    mpu6050_read_regs(bus, reg, 1, &b);
    mask = (0xFF << (bitStart + 1)) | 0xFF >> ((8 - bitStart) + length - 1);
    data <<= (8 - length);
    data >>= (7 - bitStart);
    b &= mask;
    b |= data;
    mpu6050_write_reg(bus, reg, b);
}

/**************************实现函数********************************************
*函数原型:
*功　　能:      设置 采样率
*******************************************************************************/
void MPU6050_set_SMPLRT_DIV(struct rt_i2c_bus_device *bus, uint16_t hz)
{
    mpu6050_write_reg(bus, MPU6050_RA_SMPLRT_DIV,1000/hz - 1);
}


/**************************实现函数********************************************
*函数原型:      void MPU6050_setClockSource(uint8_t source)
*功　　能:      设置  MPU6050 的时钟源
* CLK_SEL | Clock Source
* --------+--------------------------------------
* 0       | Internal oscillator
* 1       | PLL with X Gyro reference
* 2       | PLL with Y Gyro reference
* 3       | PLL with Z Gyro reference
* 4       | PLL with external 32.768kHz reference
* 5       | PLL with external 19.2MHz reference
* 6       | Reserved
* 7       | Stops the clock and keeps the timing generator in reset
*******************************************************************************/
void MPU6050_setClockSource(struct rt_i2c_bus_device *bus, uint8_t source)
{
    MPU6050_writeBits(bus, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_CLKSEL_BIT, MPU6050_PWR1_CLKSEL_LENGTH, source);
}

/** Set full-scale gyroscope range.
* @param range New full-scale gyroscope range value
* @see getFullScaleRange()
* @see MPU6050_GYRO_FS_250
* @see MPU6050_RA_GYRO_CONFIG
* @see MPU6050_GCONFIG_FS_SEL_BIT
* @see MPU6050_GCONFIG_FS_SEL_LENGTH
*/
void MPU6050_setFullScaleGyroRange(struct rt_i2c_bus_device *bus, uint8_t range)
{
    MPU6050_writeBits(bus, MPU6050_RA_GYRO_CONFIG, MPU6050_GCONFIG_FS_SEL_BIT, MPU6050_GCONFIG_FS_SEL_LENGTH, range);
    MPU6050_writeBits(bus, MPU6050_RA_GYRO_CONFIG,7, 3, 0x00);   //不自检
}


/**************************实现函数********************************************
*函数原型:      void MPU6050_setFullScaleAccelRange(uint8_t range)
*功　　能:      设置  MPU6050 加速度计的最大量程
*******************************************************************************/
void MPU6050_setFullScaleAccelRange(struct rt_i2c_bus_device *bus, uint8_t range)
{
    MPU6050_writeBits(bus, MPU6050_RA_ACCEL_CONFIG, MPU6050_ACONFIG_AFS_SEL_BIT, MPU6050_ACONFIG_AFS_SEL_LENGTH, range);
    MPU6050_writeBits(bus, MPU6050_RA_ACCEL_CONFIG,7, 3, 0x00);   //不自检

}

/**************************实现函数********************************************
*函数原型:      void MPU6050_setSleepEnabled(uint8_t enabled)
*功　　能:      设置  MPU6050 是否进入睡眠模式
enabled =1   睡觉
enabled =0   工作
*******************************************************************************/
void MPU6050_setSleepEnabled(struct rt_i2c_bus_device *bus, uint8_t enabled)
{
    MPU6050_writeBit(bus, MPU6050_RA_PWR_MGMT_1, MPU6050_PWR1_SLEEP_BIT, enabled);
}

/**************************实现函数********************************************
*函数原型:      void MPU6050_setI2CMasterModeEnabled(uint8_t enabled)
*功　　能:      设置 MPU6050 是否为AUX I2C线的主机
*******************************************************************************/
void MPU6050_setI2CMasterModeEnabled(struct rt_i2c_bus_device *bus, uint8_t enabled)
{
    MPU6050_writeBit(bus, MPU6050_RA_USER_CTRL, MPU6050_USERCTRL_I2C_MST_EN_BIT, enabled);
}

/**************************实现函数********************************************
*函数原型:      void MPU6050_setI2CBypassEnabled(uint8_t enabled)
*功　　能:      设置 MPU6050 是否为AUX I2C线的主机
*******************************************************************************/
void MPU6050_setI2CBypassEnabled(struct rt_i2c_bus_device *bus,uint8_t enabled)
{
    MPU6050_writeBit(bus, MPU6050_RA_INT_PIN_CFG, MPU6050_INTCFG_I2C_BYPASS_EN_BIT, enabled);
}

/**************************实现函数********************************************
*函数原型:
*功　　能:      设置低通滤波截止频率
*******************************************************************************/
void MPU6050_setDLPF(struct rt_i2c_bus_device *bus,uint8_t mode)
{
    MPU6050_writeBits(bus, MPU6050_RA_CONFIG, MPU6050_CFG_DLPF_CFG_BIT, MPU6050_CFG_DLPF_CFG_LENGTH, mode);
}


/**************************实现函数********************************************
*函数原型:      void MPU6050_initialize(void)
*功　　能:      初始化     MPU6050 以进入可用状态。
*******************************************************************************/
uint8_t MPU_ID[5];
void MPU6050_Init(struct rt_i2c_bus_device *bus, uint16_t lpf)
{
    uint16_t default_filter = 1;

    switch(lpf)
    {
        case 5:
                default_filter = MPU6050_DLPF_BW_5;
                break;
        case 10:
                default_filter = MPU6050_DLPF_BW_10;
                break;
        case 20:
                default_filter = MPU6050_DLPF_BW_20;
                break;
        case 42:
                default_filter = MPU6050_DLPF_BW_42;
                break;
        case 98:
                default_filter = MPU6050_DLPF_BW_98;
                break;
        case 188:
                default_filter = MPU6050_DLPF_BW_188;
                break;
        case 256:
                default_filter = MPU6050_DLPF_BW_256;
                break;
        default:
                default_filter = MPU6050_DLPF_BW_20;
                break;
    }

    rt_thread_mdelay(10);
    //设备复位
    mpu6050_write_reg(bus,MPU6050_RA_PWR_MGMT_1, 0x80);
    rt_thread_mdelay(10);
    mpu6050_write_reg(bus,MPU6050_RA_PWR_MGMT_1, 0x00);
    rt_thread_mdelay(10);
//  IIC_Read_nByte(MPU6050_ADDR, 0x75, 1, &MPU_ID[0]);
//  Delay_ms(1);
    MPU6050_setSleepEnabled(bus,0); //进入工作状态
    rt_thread_mdelay(10);
    MPU6050_setClockSource(bus,MPU6050_CLOCK_PLL_ZGYRO); //设置时钟  0x6b   0x03
    rt_thread_mdelay(10);
    MPU6050_set_SMPLRT_DIV(bus,333);  //<1000hz！！！
    rt_thread_mdelay(10);
    MPU6050_setFullScaleGyroRange(bus,MPU6050_GYRO_FS_2000);//陀螺仪最大量程 +-2000度每秒
    rt_thread_mdelay(10);
    MPU6050_setFullScaleAccelRange(bus,MPU6050_ACCEL_FS_8); //加速度度最大量程 +-8G
    rt_thread_mdelay(10);
    MPU6050_setDLPF(bus,default_filter);  //21hz
    rt_thread_mdelay(10);
    MPU6050_setI2CMasterModeEnabled(bus,0);  //不让MPU6050 控制AUXI2C
    rt_thread_mdelay(10);
    MPU6050_setI2CBypassEnabled(bus,1);  //主控制器的I2C与    MPU6050的AUXI2C  直通。控制器可以直接访问HMC5883L
    rt_thread_mdelay(10);
    mpu6050_read_regs(bus, 0x75, 1, &MPU_ID[1]);
    rt_thread_mdelay(10);
}


_sensor_st sensor;
struct _save_param_st_pk IMU_Param;

void mpu_type(float x,float y,float z)//6050批次问题检测
{
    float length;
    length = my_sqrt(my_pow(x)+my_pow(y)+my_pow(z));

    if(length > 1500 && length < 2600)
    {
        IMU_Param.sensor_type = MPU_6050_1;
    }
    else
    {
        IMU_Param.sensor_type = MPU_6050_0;
    }

}



rt_int32_t sum_temp[7]={0,0,0,0,0,0,0};
rt_uint16_t acc_sum_cnt = 0,gyro_sum_cnt = 0;

float acc_3d_cali[6];

rt_uint8_t acc_3d_step;
rt_uint8_t acc_3d_calibrate_f;

void MPU6050_Data_Offset()
{
#ifdef ACC_CAL_EN

    if(sensor.acc_CALIBRATE == 1)
    {
        acc_sum_cnt++;
        sum_temp[A_X] += sensor.Acc_I16.x;
        sum_temp[A_Y] += sensor.Acc_I16.y;
        sum_temp[A_Z] += sensor.Acc_I16.z;// - 65535/16;   // +-8G
        sum_temp[TEM] += sensor.Tempreature;

    if( acc_sum_cnt >= OFFSET_AV_NUM )
        {
            IMU_Param.acc_offset.x = sum_temp[A_X]/OFFSET_AV_NUM;
            IMU_Param.acc_offset.y = sum_temp[A_Y]/OFFSET_AV_NUM;
            IMU_Param.acc_offset.z = sum_temp[A_Z]/OFFSET_AV_NUM;

            mpu_type(IMU_Param.acc_offset.x,IMU_Param.acc_offset.y,IMU_Param.acc_offset.z);//6050批次检测（量程不同）

            IMU_Param.acc_temprea_offset = sum_temp[TEM]/OFFSET_AV_NUM;
            acc_sum_cnt =0;
            sensor.acc_CALIBRATE = 0;
            sum_temp[A_X] = sum_temp[A_Y] = sum_temp[A_Z] = sum_temp[TEM] = 0;
        }
    }

#endif

    if(sensor.gyr_CALIBRATE)
    {
        gyro_sum_cnt++;
        sum_temp[G_X] += sensor.Gyro_I16.x;
        sum_temp[G_Y] += sensor.Gyro_I16.y;
        sum_temp[G_Z] += sensor.Gyro_I16.z;
        sum_temp[TEM] += sensor.Tempreature;

    if( gyro_sum_cnt >= OFFSET_AV_NUM )
        {
            IMU_Param.gyr_offset.x = (float)sum_temp[G_X]/OFFSET_AV_NUM;
            IMU_Param.gyr_offset.y = (float)sum_temp[G_Y]/OFFSET_AV_NUM;
            IMU_Param.gyr_offset.z = (float)sum_temp[G_Z]/OFFSET_AV_NUM;
            IMU_Param.gyr_temprea_offset = sum_temp[TEM]/OFFSET_AV_NUM;
            gyro_sum_cnt =0;
            sensor.gyr_CALIBRATE = 0;
            sum_temp[G_X] = sum_temp[G_Y] = sum_temp[G_Z] = sum_temp[TEM] = 0;
        }
    }
}

/*
传感器默认方向
     +x
     |
 +y--|--
     |

0:默认
1：传感器顺时针90 度
2：传感器顺时针180度
3：传感器顺时针270度
*/

void sensor_dir(rt_uint8_t dir,float itx,float ity,float itz,float *it_x,float *it_y,float *it_z)
{
    switch(dir)
    {
        case 1: //传感器顺时针90度
                *it_x = ity;
                *it_y = -itx;
                *it_z = itz;
        break;
        case 2://传感器顺时针180度
                *it_x = -itx;
                *it_y = -ity;
                *it_z = itz;
        break;
        case 3://传感器顺时针270度
                *it_x = -ity;
                *it_y = itx;
                *it_z = itz;
        break;
        default://传感器默认方向
            *it_x = itx;
            *it_y = ity;
            *it_z = itz;
        break;
    }

}

#define MPU_WINDOW_NUM 5
#define MPU_STEEPEST_NUM 5

#define MPU_WINDOW_NUM_ACC 40
#define MPU_STEEPEST_NUM_ACC 40

_steepest_st steepest_ax;
_steepest_st steepest_ay;
_steepest_st steepest_az;
_steepest_st steepest_gx;
_steepest_st steepest_gy;
_steepest_st steepest_gz;

rt_int32_t steepest_ax_arr[MPU_WINDOW_NUM_ACC ];
rt_int32_t steepest_ay_arr[MPU_WINDOW_NUM_ACC ];
rt_int32_t steepest_az_arr[MPU_WINDOW_NUM_ACC ];
rt_int32_t steepest_gx_arr[MPU_WINDOW_NUM ];
rt_int32_t steepest_gy_arr[MPU_WINDOW_NUM ];
rt_int32_t steepest_gz_arr[MPU_WINDOW_NUM ];



void steepest_descend(rt_int32_t arr[],rt_uint8_t len,_steepest_st *steepest,rt_uint8_t step_num,rt_int32_t in)
{
    rt_uint8_t updw = 1;//0 dw,1up
    rt_int16_t i;
    rt_uint8_t step_cnt=0;
    rt_uint8_t step_slope_factor=1;
    rt_uint8_t on = 1;
    rt_int8_t pn = 1;
    //float last = 0;
    float step = 0;
    rt_int32_t start_point = 0;
    rt_int32_t pow_sum = 0;

    steepest->lst_out = steepest->now_out;

    if( ++(steepest->cnt) >= len )
    {
        (steepest->cnt) = 0; //now
    }

    //last = arr[ (steepest->cnt) ];

    arr[ (steepest->cnt) ] = in;

    step = (float)(in - steepest->lst_out)/step_num ;//梯度

    if(ABS(step)<1)//整形数据<1的有效判定
    {
        if(ABS(step)*step_num<2)
        {
            step = 0;
        }
        else
        {
          step = (step > 0) ? 1 : -1;
        }
    }

    start_point = steepest->lst_out;
    do
    {
        //start_point = steepest->lst_out;
        for(i=0;i<len;i++)
        {
//          j = steepest->cnt + i + 1;
//          if( j >= len )
//          {
//              j = j - len; //顺序排列
//          }
            pow_sum += my_pow(arr[i] - start_point );// /step_num;//除法减小比例**

            //start_point += pn *(step_slope_factor *step/len);
        }

        if(pow_sum - steepest->lst_pow_sum > 0)
        {
            if(updw==0)
            {
                on = 0;
            }
            updw = 1;//上升了
            pn = (pn == 1 )? -1:1;

        }
        else
        {
            updw = 0; //正在下降
            if(step_slope_factor<step_num)
            {
                step_slope_factor++;
            }
        }

        steepest->lst_pow_sum = pow_sum;
        pow_sum = 0;
        start_point += pn *step;//调整

        if(++step_cnt > step_num)//限制计算次数
        {
            on = 0;
        }
            //////
            if(step_slope_factor>=2)//限制下降次数1次，节省时间，但会增大滞后，若cpu时间充裕可不用。
            {
                on = 0;

            }
            //////

    }
    while(on==1);

    steepest->now_out = start_point ;//0.5f *(start_point + steepest->lst_out);//

    steepest->now_velocity_xdt = steepest->now_out - steepest->lst_out;
}



//u32 test_time[5];
void MPU6050_Data_Prepare(struct rt_i2c_bus_device *bus, float T)
{
    float sensor_val[6];

    MPU6050_Read(bus);

    MPU6050_Data_Offset(); //校准函数

    /*读取buffer原始数据*/
    sensor.Acc_I16.x = ((((int16_t)mpu6050_buffer[0]) << 8) | mpu6050_buffer[1]) ;
    sensor.Acc_I16.y = ((((int16_t)mpu6050_buffer[2]) << 8) | mpu6050_buffer[3]) ;
    sensor.Acc_I16.z = ((((int16_t)mpu6050_buffer[4]) << 8) | mpu6050_buffer[5]) ;

    sensor.Gyro_I16.x = ((((int16_t)mpu6050_buffer[ 8]) << 8) | mpu6050_buffer[ 9]) ;
    sensor.Gyro_I16.y = ((((int16_t)mpu6050_buffer[10]) << 8) | mpu6050_buffer[11]) ;
    sensor.Gyro_I16.z = ((((int16_t)mpu6050_buffer[12]) << 8) | mpu6050_buffer[13]) ;

    sensor.Tempreature = ((((int16_t)mpu6050_buffer[6]) << 8) | mpu6050_buffer[7]); //tempreature
    sensor.Ftempreature = sensor.Tempreature/340.0f + 36.5f;


    /*得出校准后的数据*/
    if(IMU_Param.sensor_type == MPU_6050_0)
    {
        sensor_val[A_X] = sensor.Acc_I16.x - IMU_Param.acc_offset.x ;
        sensor_val[A_Y] = sensor.Acc_I16.y - IMU_Param.acc_offset.y ;
        sensor_val[A_Z] = sensor.Acc_I16.z - IMU_Param.acc_offset.z + 4096;
    }
    else if(IMU_Param.sensor_type == MPU_6050_1)
    {
        sensor_val[A_X] = 2 *(sensor.Acc_I16.x - IMU_Param.acc_offset.x) ;
        sensor_val[A_Y] = 2 *(sensor.Acc_I16.y - IMU_Param.acc_offset.y) ;
        sensor_val[A_Z] = 2 *(sensor.Acc_I16.z - IMU_Param.acc_offset.z + 2048);
    }
    else
    {
        sensor.acc_CALIBRATE = 1;
    }

    sensor_val[G_X] = sensor.Gyro_I16.x - IMU_Param.gyr_offset.x ;
    sensor_val[G_Y] = sensor.Gyro_I16.y - IMU_Param.gyr_offset.y ;
    sensor_val[G_Z] = sensor.Gyro_I16.z - IMU_Param.gyr_offset.z ;

//  test_time[0] = GetSysTime_us();
    /*梯度下降拟合数据*/
    steepest_descend(steepest_ax_arr ,MPU_WINDOW_NUM_ACC ,&steepest_ax ,MPU_STEEPEST_NUM_ACC,(rt_int32_t) sensor_val[A_X]);
    steepest_descend(steepest_ay_arr ,MPU_WINDOW_NUM_ACC ,&steepest_ay ,MPU_STEEPEST_NUM_ACC,(rt_int32_t) sensor_val[A_Y]);
    steepest_descend(steepest_az_arr ,MPU_WINDOW_NUM_ACC ,&steepest_az ,MPU_STEEPEST_NUM_ACC,(rt_int32_t) sensor_val[A_Z]);
    steepest_descend(steepest_gx_arr ,MPU_WINDOW_NUM ,&steepest_gx ,MPU_STEEPEST_NUM,(rt_int32_t) sensor_val[G_X]);
    steepest_descend(steepest_gy_arr ,MPU_WINDOW_NUM ,&steepest_gy ,MPU_STEEPEST_NUM,(rt_int32_t) sensor_val[G_Y]);
    steepest_descend(steepest_gz_arr ,MPU_WINDOW_NUM ,&steepest_gz ,MPU_STEEPEST_NUM,(rt_int32_t) sensor_val[G_Z]);
//  test_time[1] = GetSysTime_us();
//  test_time[2] = test_time[1] - test_time[0];
    /*传感器方向调整*/
    sensor_dir( 2,                                                  //加速度计方向
                (float)steepest_ax.now_out,
                (float)steepest_ay.now_out,//sensor_val[A_Z],//
                (float)steepest_az.now_out,
                &sensor.Acc.x ,
                &sensor.Acc.y ,
                &sensor.Acc.z );

    sensor_dir( 2,                                                  //陀螺仪方向
                (float)steepest_gx.now_out,
                (float)steepest_gy.now_out,
                (float)steepest_gz.now_out,
                &sensor.Gyro.x,
                &sensor.Gyro.y,
                &sensor.Gyro.z);

//======================================================================
    /*陀螺仪转换到度每秒*/
    sensor.Gyro_deg.x = sensor.Gyro.x *0.0610361f ;//  /65535 * 4000; +-2000度
    sensor.Gyro_deg.y = sensor.Gyro.y *0.0610361f ;
    sensor.Gyro_deg.z = sensor.Gyro.z *0.0610361f ;

    /*加速度计转换到毫米每平方秒*/
    sensor.Acc_mmss.x = sensor.Acc.x *2.392615 ;//   /65535 * 16*9800; +-8G
    sensor.Acc_mmss.y = sensor.Acc.y *2.392615 ;
    sensor.Acc_mmss.z = sensor.Acc.z *2.392615 ;
}

_imu_st imu_data =  {1,0,0,0,
                    {0,0,0},
                    {0,0,0},
                    {0,0,0},
                    {0,0,0},
                    {0,0,0},
                     0,0,0};

_lf_t err_lf_x;
_lf_t err_lf_y;
_lf_t err_lf_z;

_xyz_f_st vec_err_i;

void LPF_1(float hz,float time,float in,float *out)
{
    *out += ( 1 / ( 1 + 1 / ( hz *6.28f *time ) ) ) *( in - *out );

}

void limit_filter(float T,float hz,_lf_t *data,float in)
{
    float abs_t;
    LPF_1(hz,T,  in,&(data->lpf_1));
    abs_t = ABS(data->lpf_1);
    data->out = LIMIT(in,-abs_t,abs_t);

}

float my_abs(float f)
{
    if (f >= 0.0f)
    {
        return f;
    }

    return -f;
}

REAL fast_atan2(REAL y, REAL x)
{
    REAL x_abs, y_abs, z;
    REAL alpha, angle, base_angle;
    int index;

    /* don't divide by zero! */
    if ((y == 0.0f) || (x == 0.0f))//if ((y == 0.0f) && (x == 0.0f))
        angle = 0.0f;
    else
    {
        /* normalize to +/- 45 degree range */
        y_abs = my_abs(y);
        x_abs = my_abs(x);
        //z = (y_abs < x_abs ? y_abs / x_abs : x_abs / y_abs);
        if (y_abs < x_abs)
            z = y_abs / x_abs;
        else
            z = x_abs / y_abs;
        /* when ratio approaches the table resolution, the angle is */
        /*      best approximated with the argument itself...       */
        if (z < TAN_MAP_RES)
            base_angle = z;
        else
        {
            /* find index and interpolation value */
            alpha = z * (REAL) TAN_MAP_SIZE - .5f;
            index = (int) alpha;
            alpha -= (REAL) index;
            /* determine base angle based on quadrant and */
            /* add or subtract table value from base angle based on quadrant */
            base_angle = fast_atan_table[index];
            base_angle += (fast_atan_table[index + 1] - fast_atan_table[index]) * alpha;
        }

        if (x_abs > y_abs)
        {        /* -45 -> 45 or 135 -> 225 */
            if (x >= 0.0f)
            {           /* -45 -> 45 */
                if (y >= 0.0f)
                    angle = base_angle;   /* 0 -> 45, angle OK */
                else
                    angle = -base_angle;  /* -45 -> 0, angle = -angle */
            }
            else
            {                  /* 135 -> 180 or 180 -> -135 */
                angle = 3.14159265358979323846;

                if (y >= 0.0f)
                    angle -= base_angle;  /* 135 -> 180, angle = 180 - angle */
                else
                    angle = base_angle - angle;   /* 180 -> -135, angle = angle - 180 */
            }
        }
        else
        {                    /* 45 -> 135 or -135 -> -45 */
            if (y >= 0.0f)
            {           /* 45 -> 135 */
                angle = 1.57079632679489661923;

                if (x >= 0.0f)
                    angle -= base_angle;  /* 45 -> 90, angle = 90 - angle */
                else
                    angle += base_angle;  /* 90 -> 135, angle = 90 + angle */
            }
            else
            {                  /* -135 -> -45 */
                angle = -1.57079632679489661923;

                if (x >= 0.0f)
                    angle += base_angle;  /* -90 -> -45, angle = -90 + angle */
                else
                    angle -= base_angle;  /* -135 -> -90, angle = -90 - angle */
            }
        }
    }


#ifdef ZERO_TO_TWOPI
    if (angle < 0)
        return (angle + TWOPI);
    else
        return (angle);
#else
    return (angle);
#endif
}

void IMU_update(float dT,_xyz_f_st *gyr, _xyz_f_st *acc,_imu_st *imu)
{
    float kp = 0.6,ki = 0.2;

    float q0q1,q0q2,q1q1,q1q3,q2q2,q2q3,q3q3,q1q2,q0q3;//q0q0,
    float w_q,x_q,y_q,z_q;
    float acc_length,q_length;
    _xyz_f_st acc_norm;
    _xyz_f_st vec_err;
    _xyz_f_st d_angle;


    //
    w_q = imu->w;
    x_q = imu->x;
    y_q = imu->y;
    z_q = imu->z;

//      q0q0 = w_q * w_q;
        q0q1 = w_q * x_q;
        q0q2 = w_q * y_q;
        q1q1 = x_q * x_q;
        q1q3 = x_q * z_q;
        q2q2 = y_q * y_q;
        q2q3 = y_q * z_q;
        q3q3 = z_q * z_q;
        q1q2 = x_q * y_q;
        q0q3 = w_q * z_q;

    //

    // 加速度计的读数，单位化。
    acc_length = my_sqrt(my_pow(acc->x) + my_pow(acc->y) + my_pow(acc->z));
    acc_norm.x = acc->x / acc_length;
    acc_norm.y = acc->y / acc_length;
    acc_norm.z = acc->z / acc_length;
    //

    // 载体坐标下的x方向向量，单位化。
    imu->x_vec.x = 1 - (2*q2q2 + 2*q3q3);
    imu->x_vec.y = 2*q1q2 - 2*q0q3;
    imu->x_vec.z = 2*q1q3 + 2*q0q2;

    // 载体坐标下的y方向向量，单位化。
    imu->y_vec.x = 2*q1q2 + 2*q0q3;
    imu->y_vec.y = 1 - (2*q1q1 + 2*q3q3);
    imu->y_vec.z = 2*q2q3 - 2*q0q1;

    // 载体坐标下的z方向向量（等效重力向量、重力加速度向量），单位化。
    imu->z_vec.x = 2*q1q3 - 2*q0q2;
    imu->z_vec.y = 2*q2q3 + 2*q0q1;
    imu->z_vec.z = 1 - (2*q1q1 + 2*q2q2);

    // 计算载体坐标下的运动加速度。(与姿态解算无关)
    imu->a_acc.x = acc->x - 9800 *imu->z_vec.x;
    imu->a_acc.y = acc->y - 9800 *imu->z_vec.y;
    imu->a_acc.z = acc->z - 9800 *imu->z_vec.z;

    // 测量值与等效重力向量的叉积（计算向量误差）。
    vec_err.x =  (acc_norm.y * imu->z_vec.z - imu->z_vec.y * acc_norm.z);
    vec_err.y = -(acc_norm.x * imu->z_vec.z - imu->z_vec.x * acc_norm.z);
    vec_err.z = 0;// -(acc_norm.y * imu->z_vec.x - imu->z_vec.y * acc_norm.x);

    //截止频率1hz的低通限幅滤波
    limit_filter(dT,0.2f,&err_lf_x,vec_err.x);
    limit_filter(dT,0.2f,&err_lf_y,vec_err.y);
    limit_filter(dT,0.2f,&err_lf_z,vec_err.z);

    //误差积分
    vec_err_i.x += err_lf_x.out *dT *ki;
    vec_err_i.y += err_lf_y.out *dT *ki;
    vec_err_i.z += err_lf_z.out *dT *ki;

    // 构造增量旋转（含融合纠正）。
    d_angle.x = (gyr->x *RAD_PER_DEG + (err_lf_x.out + vec_err_i.x) * kp) * dT / 2 ;
    d_angle.y = (gyr->y *RAD_PER_DEG + (err_lf_y.out + vec_err_i.y) * kp) * dT / 2 ;
    d_angle.z = (gyr->z *RAD_PER_DEG + (err_lf_z.out + vec_err_i.z) * kp) * dT / 2 ;

    // 计算姿态。
    imu->w = w_q           - x_q*d_angle.x - y_q*d_angle.y - z_q*d_angle.z;
    imu->x = w_q*d_angle.x + x_q           + y_q*d_angle.z - z_q*d_angle.y;
    imu->y = w_q*d_angle.y - x_q*d_angle.z + y_q           + z_q*d_angle.x;
    imu->z = w_q*d_angle.z + x_q*d_angle.y - y_q*d_angle.x + z_q;

    q_length = my_sqrt(imu->w*imu->w + imu->x*imu->x + imu->y*imu->y + imu->z*imu->z);
    imu->w /= q_length;
    imu->x /= q_length;
    imu->y /= q_length;
    imu->z /= q_length;

    imu->pit = asin(2*q1q3 - 2*q0q2)*57.30f;
    imu->rol = fast_atan2(2*q2q3 + 2*q0q1, -2*q1q1-2*q2q2 + 1)*57.30f;
    imu->yaw = -fast_atan2(2*q1q2 + 2*q0q3, -2*q2q2-2*q3q3 + 1)*57.30f;


}



void IMU_raw_data_output(void)
{
    rt_kprintf("ax=%d.%d%d,ay=%d.%d%d,az=%d.%d%d,gx=%d.%d%d,gy=%d.%d%d,gz=%d.%d%d\n",
            (int)sensor.Acc_mmss.x,abs((int)(sensor.Acc_mmss.x*10))%10,abs((int)(sensor.Acc_mmss.x*100))%10,
            (int)sensor.Acc_mmss.y,abs((int)(sensor.Acc_mmss.y*10))%10,abs((int)(sensor.Acc_mmss.y*100))%10,
            (int)sensor.Acc_mmss.z,abs((int)(sensor.Acc_mmss.z*10))%10,abs((int)(sensor.Acc_mmss.z*100))%10,
            (int)sensor.Gyro_deg.x,abs((int)(sensor.Gyro_deg.x*10))%10,abs((int)(sensor.Gyro_deg.x*100))%10,
            (int)sensor.Gyro_deg.y,abs((int)(sensor.Gyro_deg.y*10))%10,abs((int)(sensor.Gyro_deg.y*100))%10,
            (int)sensor.Gyro_deg.z,abs((int)(sensor.Gyro_deg.z*10))%10,abs((int)(sensor.Gyro_deg.z*100))%10
            );
}

void IMU_final_data_output(void)
{
  /*
    rt_kprintf("Pitch=%d.%d%d,Roll=%d.%d%d,Yaw=%d.%d%d\r\n",
            (int)imu_data.pit,abs((int)(imu_data.pit*10))%10,abs((int)(imu_data.pit*100))%10,
            (int)imu_data.rol,abs((int)(imu_data.rol*10))%10,abs((int)(imu_data.rol*100))%10,
            (int)imu_data.yaw,abs((int)(imu_data.yaw*10))%10,abs((int)(imu_data.yaw*100))%10);
    rt_kprintf("imu_x=%d.%d%d,imu_y=%d.%d%d,imu_z=%d.%d%d,imu_w=%d.%d%d\r\n",
                (int)imu_data.x,abs((int)(imu_data.x*10))%10,abs((int)(imu_data.x*100))%10,
                (int)imu_data.y,abs((int)(imu_data.y*10))%10,abs((int)(imu_data.y*100))%10,
                (int)imu_data.z,abs((int)(imu_data.z*10))%10,abs((int)(imu_data.z*100))%10,
                (int)imu_data.w,abs((int)(imu_data.w*10))%10,abs((int)(imu_data.w*100))%10);
  */
    rt_kprintf("%d.%d%d\n",
               (int)imu_data.yaw,abs((int)(imu_data.yaw*10))%10,abs((int)(imu_data.yaw*100))%10);
}


static rt_thread_t tid_imu = RT_NULL;
uint32_t time_before=0,time_now=0,time_delta=0;
static void IMU_thread_entry(void *parameter)
{

    /* 查找I2C总线设备，获取I2C总线设备句柄 */
    i2c_bus = (struct rt_i2c_bus_device *)rt_device_find(MPU6050_I2C_BUS_NAME);
    if (i2c_bus == RT_NULL)
    {
        rt_kprintf("can't find %s device!\n", MPU6050_I2C_BUS_NAME);
    }
    else
    {
        rt_kprintf(" %s device open succeed!\n", MPU6050_I2C_BUS_NAME);
    }

    MPU6050_Init(i2c_bus, 20);
    rt_thread_mdelay(200);
    connect_first = 0;
    sensor.acc_CALIBRATE = 1;
    sensor.gyr_CALIBRATE = 1;

    time_before = rt_tick_get();
    while(1)
    {
        if(connect_first==1)
        {

            MPU6050_Init(i2c_bus, 20);
            rt_thread_mdelay(200);
            time_before = rt_tick_get();
            connect_first = 0;
            sensor.acc_CALIBRATE = 1;
            sensor.gyr_CALIBRATE = 1;

        }
        time_now = rt_tick_get();
        MPU6050_Data_Prepare(i2c_bus, 0.005);
        if(time_now<time_before)
        {
            time_delta = 0xffffffff + time_now - time_before;
        }
        else
        {
            time_delta = time_now - time_before;
        }
        IMU_update(time_delta*0.001f,&(sensor.Gyro_deg), &(sensor.Acc_mmss),&imu_data); //姿态解算

        time_before = time_now;
        rt_thread_mdelay(5);
    }
}
int IMU_thread_start(void)
{
    /* 静态创建线程 */

    /* 初始化线程 1，名称是 thread1，入口是 thread1_entry*/
    tid_imu = rt_thread_create("IMU",
            IMU_thread_entry,
                   RT_NULL,
                   1024,
                   30,
                   5);
        /* 启动线程 */
        if (tid_imu != RT_NULL)
            rt_thread_startup(tid_imu);

    return 0;
}

INIT_APP_EXPORT(IMU_thread_start);










