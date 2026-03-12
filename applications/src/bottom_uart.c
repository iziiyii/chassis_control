#include <bottom_uart.h>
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
#include <bottom_pwm.h>
#include <bottom_adc.h>
#include <bottom_pid.h>
#include <bottom_mfac.h>

#define SAMPLE_UART_NAME       "uart4"
struct serial_configure config4 = RT_SERIAL_CONFIG_DEFAULT;  /* 初始化配置参数 */

/* 用于接收消息的信号量 */
static struct rt_semaphore rx_sem;
static rt_device_t serial;

unsigned char buffer[100];
int32_t ptr_uart=0;
uint8_t pack_len=0;
uint8_t cmd;

uint16_t connect_cnt = COM_MAX_CNT;
uint8_t connect_first = 1;


extern float vol_bat_temp[2];
extern int pwm_back;


struct raspi_info_str rasp_info;


void ConnectReset(void)
{
    connect_cnt = COM_MAX_CNT;
}
void ConnectCD(void)
{
    if(connect_cnt>0)
        connect_cnt --;
}
uint16_t IfConnect(void)
{
    return connect_cnt;
}


/* 计算校验值函数 */
unsigned char CRC8Calculate(unsigned char *pBuf ,unsigned int pBufSize)
{
    unsigned char retCRCValue=0x00;
    unsigned char *pData;
    int i=0;
    unsigned char pDataBuf=0;
    pData=(unsigned char *)pBuf;

     while(pBufSize--)
     {
         pDataBuf=*pData++;
         for(i=0;i<8;i++)
         {
             if((retCRCValue^(pDataBuf))&0x01)
             {
                 retCRCValue^=0x18;
                 retCRCValue>>=1;
                 retCRCValue|=0x80;
             }
             else
             {
                   retCRCValue>>=1;
             }
            pDataBuf>>=1;
         }
     }
     return retCRCValue;
}


/* 接收数据回调函数 */
static rt_err_t uart_input(rt_device_t dev, rt_size_t size)
{
    /* 串口接收到数据后产生中断，调用此回调函数，然后发送接收信号量 */

    rt_device_read(serial, 0, &buffer[ptr_uart], size);
    if(buffer[0]==0x5a)
        ptr_uart += size;
    else
    {
        buffer[0] = 0;
        ptr_uart = 0;
    }
    if(ptr_uart>2 && ptr_uart>=buffer[1])
    {
        pack_len = buffer[1];
        cmd = buffer[3];
        if(CRC8Calculate(buffer, pack_len-1) == buffer[pack_len-1])
        {
            ptr_uart = 0;
            rt_sem_release(&rx_sem);
        }
        else {
            rt_kprintf("err! %x,%x\n",buffer[pack_len-1],CRC8Calculate(buffer, pack_len-1));
            rt_memset(buffer,0,50);
            ptr_uart = 0;
        }
    }
    return RT_EOK;
}

static void serial_thread_entry(void *parameter)
{

    unsigned char send_buf[50] = {0x5a,0x00,0x01};
//    unsigned char buf2[10] = {0x5a,0x0a,0x01,0x08,0x00,0x00,0x00,0x00,0x00,0x00};

    while (1)
    {
      /* 阻塞等待接收信号量，等到信号量后再次读取数据 */
      rt_sem_take(&rx_sem, RT_WAITING_FOREVER);
      if(IfConnect()==0)
      {
          connect_first = 1;
      }
      connect_cnt = COM_MAX_CNT;
      switch (cmd) {
        //获取上位机速度指令
        case 0x01:
            Set_speed = (float)(((short)(buffer[4]*256+buffer[5]))/1000.0);
            Forward_steer.Receive_Angle = (float)(((short)(buffer[8]*256+buffer[9]))/1000.0);
            Kp = (float)(((short)(buffer[10]*256+buffer[11]))/10.0);
            Ki = (float)(((short)(buffer[12]*256+buffer[13]))/10.0);
            Kd = (float)(((short)(buffer[14]*256+buffer[15]))/10.0);
            rt_memset(buffer,0,50);
            break;
        //查询速度信息
        case 0x03:
            send_buf[1] = 0x0c;
            send_buf[3] = cmd+1;
            send_buf[4] = ((short)((Back_Leftmoto.Current_Speed+Back_Rightmoto.Current_Speed)*0.5 * 1000))>>8;
            send_buf[5] = ((short)((Back_Leftmoto.Current_Speed+Back_Rightmoto.Current_Speed)*0.5 * 1000))&0xff;
            send_buf[6] = (short)(Back_Leftmoto.ESC_Output_PWM)>>8;
            send_buf[7] = (short)(Back_Leftmoto.ESC_Output_PWM)&0xff;
            send_buf[8] = Forward_steer.ESC_Output_PWM>>8;
            send_buf[9] = Forward_steer.ESC_Output_PWM&0xff;
            send_buf[send_buf[1]-1] = CRC8Calculate(send_buf, send_buf[1]-2);
            rt_device_write(serial, 0, &send_buf, send_buf[1]);
            rt_memset(buffer,0,50);
            break;
        //查询电池信息
        case 0x07:
            send_buf[1] = 0x0a;
            send_buf[3] = cmd+1;
            send_buf[4] = ((short)(vol_bat_temp[0] * 1000))>>8;
            send_buf[5] = ((short)(vol_bat_temp[0] * 1000))&0xff;
            send_buf[send_buf[1]-1] = CRC8Calculate(send_buf, send_buf[1]-2);
            rt_device_write(serial, 0, &send_buf, send_buf[1]);
            rt_memset(buffer,0,50);
            break;
        //查询里程信息
        case 0x09:
            Laser_status = buffer[4];
            send_buf[1] = 0x0c;
            send_buf[3] = cmd+1;
            send_buf[4] = ((short)((Back_Leftmoto.Current_Speed+Back_Rightmoto.Current_Speed)*0.5 * 1000))>>8;
            send_buf[5] = ((short)((Back_Leftmoto.Current_Speed+Back_Rightmoto.Current_Speed)*0.5 * 1000))&0xff;
            send_buf[6] = ((short)(imu_data.yaw * 100))>>8;
            send_buf[7] = ((short)(imu_data.yaw * 100))&0xff;
            send_buf[8] = ((short)(sensor.Gyro_deg.z*100))>>8;
            send_buf[9] = ((short)(sensor.Gyro_deg.z*100))&0xff;
            send_buf[send_buf[1]-1] = CRC8Calculate(send_buf, send_buf[1]-2);
            rt_device_write(serial, 0, &send_buf, send_buf[1]);
            rt_memset(buffer,0,50);
            break;
        //查询imu数据
        case 0x13:
            send_buf[1] = 38;
            send_buf[3] = cmd+1;
            send_buf[4] = (((rt_int32_t)(sensor.Gyro_deg.x*100000))>>24)&0xff;
            send_buf[5] = (((rt_int32_t)(sensor.Gyro_deg.x*100000))>>16)&0xff;
            send_buf[6] = (((rt_int32_t)(sensor.Gyro_deg.x*100000))>>8)&0xff;
            send_buf[7] = ((rt_int32_t)(sensor.Gyro_deg.x*100000))&0xff;
            send_buf[8] = (((rt_int32_t)(sensor.Gyro_deg.y*100000))>>24)&0xff;
            send_buf[9] = (((rt_int32_t)(sensor.Gyro_deg.y*100000))>>16)&0xff;
            send_buf[10] = (((rt_int32_t)(sensor.Gyro_deg.y*100000))>>8)&0xff;
            send_buf[11] = ((rt_int32_t)(sensor.Gyro_deg.y*100000))&0xff;
            send_buf[12] = (((rt_int32_t)(sensor.Gyro_deg.z*100000))>>24)&0xff;
            send_buf[13] = (((rt_int32_t)(sensor.Gyro_deg.z*100000))>>16)&0xff;
            send_buf[14] = (((rt_int32_t)(sensor.Gyro_deg.z*100000))>>8)&0xff;
            send_buf[15] = ((rt_int32_t)(sensor.Gyro_deg.z*100000))&0xff;
            send_buf[16] = (((rt_int32_t)(sensor.Acc_mmss.x*100000))>>24)&0xff;
            send_buf[17] = (((rt_int32_t)(sensor.Acc_mmss.x*100000))>>16)&0xff;
            send_buf[18] = (((rt_int32_t)(sensor.Acc_mmss.x*100000))>>8)&0xff;
            send_buf[19] = ((rt_int32_t)(sensor.Acc_mmss.x*100000))&0xff;
            send_buf[20] = (((rt_int32_t)(sensor.Acc_mmss.y*100000))>>24)&0xff;
            send_buf[21] = (((rt_int32_t)(sensor.Acc_mmss.y*100000))>>16)&0xff;
            send_buf[22] = (((rt_int32_t)(sensor.Acc_mmss.y*100000))>>8)&0xff;
            send_buf[23] = ((rt_int32_t)(sensor.Acc_mmss.y*100000))&0xff;
            send_buf[24] = (((rt_int32_t)(sensor.Acc_mmss.z*100000))>>24)&0xff;
            send_buf[25] = (((rt_int32_t)(sensor.Acc_mmss.z*100000))>>16)&0xff;
            send_buf[26] = (((rt_int32_t)(sensor.Acc_mmss.z*100000))>>8)&0xff;
            send_buf[27] = ((rt_int32_t)(sensor.Acc_mmss.z*100000))&0xff;
            send_buf[28] = (((rt_int32_t)(imu_data.w*10000))>>8)&0xff;
            send_buf[29] = ((rt_int32_t)(imu_data.w*10000))&0xff;
            send_buf[30] = (((rt_int32_t)(imu_data.x*10000))>>8)&0xff;
            send_buf[31] = ((rt_int32_t)(imu_data.x*10000))&0xff;
            send_buf[32] = (((rt_int32_t)(imu_data.y*10000))>>8)&0xff;
            send_buf[33] = ((rt_int32_t)(imu_data.y*10000))&0xff;
            send_buf[34] = (((rt_int32_t)(imu_data.z*10000))>>8)&0xff;
            send_buf[35] = ((rt_int32_t)(imu_data.z*10000))&0xff;
            send_buf[send_buf[1]-1] = CRC8Calculate(send_buf, send_buf[1]-2);
            rt_device_write(serial, 0, &send_buf, send_buf[1]);
            rt_memset(buffer,0,50);
            break;
        //发送树莓派信息
        case 0x21:
            rasp_info.cpu_temperature = (float)(((rt_uint16_t)(buffer[4]*256+buffer[5]))/100.0);
            rasp_info.cpu_used = (float)((rt_uint16_t)(buffer[6]*256+buffer[7])/10.0);
            rasp_info.ram_total = (rt_uint16_t)(buffer[8]*256+buffer[9]);
            rasp_info.ram_used = (rt_uint16_t)(buffer[10]*256+buffer[11]);
            rasp_info.disk_total = (rt_uint16_t)(buffer[12]*256+buffer[13]);
            rasp_info.disk_used = (rt_uint16_t)(buffer[14]*256+buffer[15]);
            rasp_info.wlan_mode = buffer[17];
            rt_memcpy(rasp_info.wlan_ip, &buffer[18], 4);
            rt_memcpy(rasp_info.eth_ip, &buffer[22], 4);
            rt_memset(buffer,0,50);
//            rt_kprintf("get data:\n");
//            rt_kprintf("cpu_temp=%d.%d ℃ , ",(rt_uint16_t)rasp_info.cpu_temperature,(rt_uint16_t)(rasp_info.cpu_temperature*10)%10);
//            rt_kprintf("cpu_used=%d.%d %\n",(rt_uint16_t)rasp_info.cpu_used,(rt_uint16_t)(rasp_info.cpu_used*10)%10);
//            rt_kprintf("ram_total=%d MB , ",rasp_info.ram_total);
//            rt_kprintf("ram_used=%d MB \n",rasp_info.ram_used);
//            rt_kprintf("disk_total=%d GB , ",rasp_info.disk_total);
//            rt_kprintf("disk_used=%d GB \n",rasp_info.disk_used);
//            rt_kprintf("wlan_mode=%d\n",rasp_info.wlan_mode);
//            rt_kprintf("wlan_ip=%d.%d.%d.%d\n",rasp_info.wlan_ip[3],rasp_info.wlan_ip[2],rasp_info.wlan_ip[1],rasp_info.wlan_ip[0]);
//            rt_kprintf("eth_ip=%d.%d.%d.%d\n",rasp_info.eth_ip[3],rasp_info.eth_ip[2],rasp_info.eth_ip[1],rasp_info.eth_ip[0]);
            break;
        default:
            break;
      }
    }
}

int uart_sample(void)
{
    rt_err_t ret = RT_EOK;
    char uart_name[RT_NAME_MAX];

    /* 查找系统中的串口设备 */
    serial = rt_device_find(SAMPLE_UART_NAME);
    if (!serial)
    {
        rt_kprintf("find %s failed!\n", uart_name);
        return RT_ERROR;
    }
    /* step2：修改串口配置参数 */
    config4.baud_rate = BAUD_RATE_115200;        //修改波特率为 115200
    config4.data_bits = DATA_BITS_8;           //数据位 8
    config4.stop_bits = STOP_BITS_1;           //停止位 1
    config4.bufsz     = 128;                   //修改缓冲区 buff size 为 128
    config4.parity    = PARITY_NONE;           //无奇偶校验位

    /* step3：控制串口设备。通过控制接口传入命令控制字，与控制参数 */
    rt_device_control(serial, RT_DEVICE_CTRL_CONFIG, &config4);

    /* 初始化信号量 */
    rt_sem_init(&rx_sem, "rx_sem", 0, RT_IPC_FLAG_FIFO);
    /* 以中断接收及轮询发送模式打开串口设备 */
    rt_device_open(serial, RT_DEVICE_FLAG_INT_RX|RT_DEVICE_OFLAG_RDWR);
    /* 设置接收回调函数 */
    rt_device_set_rx_indicate(serial, uart_input);
    /* 发送字符串 */
//    rt_device_write(serial, 0, str, (sizeof(str) - 1));

    /* 创建 serial 线程 */
    rt_thread_t thread = rt_thread_create("serial", serial_thread_entry, RT_NULL, 1024, 10, 10);
    /* 创建成功则启动线程 */
    if (thread != RT_NULL)
    {
        rt_thread_startup(thread);
    }
    else
    {
        ret = RT_ERROR;
    }

    return ret;
}

INIT_APP_EXPORT(uart_sample);
