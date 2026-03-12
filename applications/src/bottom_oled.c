#include <rtthread.h>
#include <rtdevice.h>
#include <codetab.h>
#include <stdio.h>
#include <string.h>

#include <bottom_adc.h>
#include <bottom_oled.h>
#include "bottom_steering.h"
#include "bottom_uart.h"

#define THREAD_PRIORITY         25
#define THREAD_STACK_SIZE       512
#define THREAD_TIMESLICE        5

#define OLED_I2C_BUS_NAME          "i2c1"  /* 传感器连接的I2C总线设备名称 */
#define OLED_ADDR                  0x78>>1    /* 从机地址 */
#define OLED_CALIBRATION_CMD       0xE1    /* 校准命令 */
#define OLED_NORMAL_CMD            0xA8    /* 一般命令 */
#define OLED_GET_DATA              0xAC    /* 获取数据命令 */

static struct rt_i2c_bus_device *i2c_bus = RT_NULL;     /* I2C总线设备句柄 */
static rt_bool_t initialized = RT_FALSE;                /* 传感器初始化状态 */

extern struct raspi_info_str rasp_info;

/* 写传感器寄存器 */
static rt_err_t write_reg(struct rt_i2c_bus_device *bus, rt_uint8_t reg, rt_uint8_t data)
{
    rt_uint8_t buf[2];
    struct rt_i2c_msg msgs;

    buf[0] = reg; //cmd
    buf[1] = data;

    msgs.addr = OLED_ADDR;
    msgs.flags = RT_I2C_WR;
    msgs.buf = buf;
    msgs.len = 2;

    /* 调用I2C设备接口传输数据 */
    if (rt_i2c_transfer(bus, &msgs, 1) == 1)
    {
        return RT_EOK;
    }
    else
    {
        return -RT_ERROR;
    }
}

void OLED_init(const char *name)
{
    rt_uint8_t temp[2] = {0, 0};

    /* 查找I2C总线设备，获取I2C总线设备句柄 */
    i2c_bus = (struct rt_i2c_bus_device *)rt_device_find(name);

    if (i2c_bus == RT_NULL)
    {
        rt_kprintf("can't find %s device!\n", name);
    }
    else
    {
        write_reg(i2c_bus, OLED_NORMAL_CMD, temp);
        rt_thread_mdelay(400);

        temp[0] = 0x08;
        temp[1] = 0x00;
        write_reg(i2c_bus, OLED_CALIBRATION_CMD, temp);
        rt_thread_mdelay(400);
        initialized = RT_TRUE;
    }
}

void WriteCmd(unsigned char I2C_Command)//写命令
{
  //I2C_WriteByte(0x00, I2C_Command);
  write_reg(i2c_bus, 0x00, I2C_Command);
}

void WriteDat(unsigned char I2C_Data)//写数据
{
  //I2C_WriteByte(0x40, I2C_Data);
  write_reg(i2c_bus, 0x40, I2C_Data);
}

void OLED_Init(void)
{
    //DelayMs(100); //这里的延时很重要
    rt_thread_mdelay(500);

    WriteCmd(0xAE); //display off
    WriteCmd(0x20); //Set Memory Addressing Mode
    WriteCmd(0x10); //00,Horizontal Addressing Mode;01,Vertical Addressing Mode;10,Page Addressing Mode (RESET);11,Invalid
    WriteCmd(0xb0); //Set Page Start Address for Page Addressing Mode,0-7
    WriteCmd(0xc8); //Set COM Output Scan Direction
    WriteCmd(0x00); //---set low column address
    WriteCmd(0x10); //---set high column address
    WriteCmd(0x40); //--set start line address
    WriteCmd(0x81); //--set contrast control register
    WriteCmd(0xff); //亮度调节 0x00~0xff
    WriteCmd(0xa1); //--set segment re-map 0 to 127
    WriteCmd(0xa6); //--set normal display
    WriteCmd(0xa8); //--set multiplex ratio(1 to 64)
    WriteCmd(0x3F); //
    WriteCmd(0xa4); //0xa4,Output follows RAM content;0xa5,Output ignores RAM content
    WriteCmd(0xd3); //-set display offset
    WriteCmd(0x00); //-not offset
    WriteCmd(0xd5); //--set display clock divide ratio/oscillator frequency
    WriteCmd(0xf0); //--set divide ratio
    WriteCmd(0xd9); //--set pre-charge period
    WriteCmd(0x22); //
    WriteCmd(0xda); //--set com pins hardware configuration
    WriteCmd(0x12);
    WriteCmd(0xdb); //--set vcomh
    WriteCmd(0x20); //0x20,0.77xVcc
    WriteCmd(0x8d); //--set DC-DC enable
    WriteCmd(0x14); //
    WriteCmd(0xaf); //--turn on oled panel
}

void OLED_SetPos(unsigned char x, unsigned char y) //设置起始点坐标
{
    WriteCmd(0xb0+y);
    WriteCmd(((x&0xf0)>>4)|0x10);
    WriteCmd((x&0x0f)|0x01);
}

void OLED_Fill(unsigned char fill_Data)//全屏填充
{
    unsigned char m,n;
    for(m=0;m<8;m++)
    {
        WriteCmd(0xb0+m);       //page0-page1
        WriteCmd(0x00);     //low column start address
        WriteCmd(0x10);     //high column start address
        for(n=0;n<128;n++)
            {
                WriteDat(fill_Data);
            }
    }
}

void OLED_CLS(void)//清屏
{
    OLED_Fill(0x00);
}

//--------------------------------------------------------------
// Prototype      : void OLED_ON(void)
// Calls          :
// Parameters     : none
// Description    : 将OLED从休眠中唤醒
//--------------------------------------------------------------
void OLED_ON(void)
{
    WriteCmd(0X8D);  //设置电荷泵
    WriteCmd(0X14);  //开启电荷泵
    WriteCmd(0XAF);  //OLED唤醒
}

//--------------------------------------------------------------
// Prototype      : void OLED_OFF(void)
// Calls          :
// Parameters     : none
// Description    : 让OLED休眠--休眠模式下，OLED功耗不到10uA
//--------------------------------------------------------------
void OLED_OFF(void)
{
    WriteCmd(0X8D);  //设置电荷泵
    WriteCmd(0X10);  //关闭电荷泵
    WriteCmd(0XAE);  //OLED休眠
}

//--------------------------------------------------------------
// Prototype      : void OLED_ShowChar(unsigned char x, unsigned char y, unsigned char ch[], unsigned char TextSize)
// Calls          :
// Parameters     : x,y -- 起始点坐标(x:0~127, y:0~7); ch[] -- 要显示的字符串; TextSize -- 字符大小(1:6*8 ; 2:8*16)
// Description    : 显示codetab.h中的ASCII字符,有6*8和8*16可选择
//--------------------------------------------------------------
void OLED_ShowStr(unsigned char x, unsigned char y, char ch[], unsigned char TextSize)
{
    unsigned char c = 0,i = 0,j = 0;

    switch(TextSize)
    {
        case 1:
        {
            while(ch[j] != '\0')
            {
                c = ch[j] - 32;
                if(x > 126)
                {
                    x = 0;
                    y++;
                }
                OLED_SetPos(x,y);
                for(i=0;i<6;i++)
                    WriteDat(F6x8[c][i]);
                x += 6;
                j++;
            }
        }break;
        case 2:
        {
            while(ch[j] != '\0')
            {
                c = ch[j] - 32;
                if(x > 120)
                {
                    x = 0;
                    y++;
                }
                OLED_SetPos(x,y);
                for(i=0;i<8;i++)
                    WriteDat(F8X16[c*16+i]);
                OLED_SetPos(x,y+1);
                for(i=0;i<8;i++)
                    WriteDat(F8X16[c*16+i+8]);
                x += 8;
                j++;
            }
        }break;
    }
}

//--------------------------------------------------------------
// Prototype      : void OLED_ShowCN(unsigned char x, unsigned char y, unsigned char N)
// Calls          :
// Parameters     : x,y -- 起始点坐标(x:0~127, y:0~7); N:汉字在codetab.h中的索引
// Description    : 显示codetab.h中的汉字,16*16点阵
//--------------------------------------------------------------
void OLED_ShowCN(unsigned char x, unsigned char y, unsigned char N)
{
    unsigned char wm=0;
    unsigned int  adder=32*N;
    OLED_SetPos(x , y);
    for(wm = 0;wm < 16;wm++)
    {
        WriteDat(F16x16[adder]);
        adder += 1;
    }
    OLED_SetPos(x,y + 1);
    for(wm = 0;wm < 16;wm++)
    {
        WriteDat(F16x16[adder]);
        adder += 1;
    }
}

//--------------------------------------------------------------
// Prototype      : void OLED_DrawBMP(unsigned char x0,unsigned char y0,unsigned char x1,unsigned char y1,unsigned char BMP[]);
// Calls          :
// Parameters     : x0,y0 -- 起始点坐标(x0:0~127, y0:0~7); x1,y1 -- 起点对角线（结束点）的坐标(x1:1~128,y1:1~8)
// Description    : 显示BMP位图
//--------------------------------------------------------------
void OLED_DrawBMP(unsigned char x0,unsigned char y0,unsigned char x1,unsigned char y1,unsigned char BMP[])
{
    unsigned int j=0;
    unsigned char x,y;

  if(y1%8==0)
        y = y1/8;
  else
        y = y1/8 + 1;
    for(y=y0;y<y1;y++)
    {
        OLED_SetPos(x0,y);
    for(x=x0;x<x1;x++)
        {
            WriteDat(BMP[j++]);
        }
    }
}



//static rt_thread_t tid_imu = RT_NULL;
static rt_thread_t tid_oled = RT_NULL;

//uint32_t time_before=0,time_now=0,time_delta=0;

char str_f[6];


static void OLED_thread_entry(void *parameter)
{
    //OLED_init(OLED_I2C_BUS_NAME);
    /* 查找I2C总线设备，获取I2C总线设备句柄 */
    i2c_bus = (struct rt_i2c_bus_device *)rt_device_find(OLED_I2C_BUS_NAME);
    if (i2c_bus == RT_NULL)
    {
        rt_kprintf("can't find %s device!\n", OLED_I2C_BUS_NAME);
    }
    else
    {
        rt_kprintf(" %s device open succeed!\n", OLED_I2C_BUS_NAME);
    }

    unsigned char i,screen=0;
    extern const unsigned char BMP1[];

    OLED_Init();
    rt_thread_mdelay(200);


//    connect_first = 0;
//    sensor.acc_CALIBRATE = 1;
//    sensor.gyr_CALIBRATE = 1;
    //int j=0;
//    time_before = rt_tick_get();
    while(1)
    {
//        OLED_Fill(0xFF);//全屏点亮
//        //DelayS(2);
//        rt_thread_mdelay(2000);
//        OLED_Fill(0x00);//全屏灭
//        //DelayS(2);
//        rt_thread_mdelay(2000);
//        for(i=0;i<5;i++)
//        {
//            OLED_ShowCN(22+i*16,0,i);//测试显示中文
//        }
//        //DelayS(2);
//        rt_thread_mdelay(2000);
//        OLED_ShowStr(0,3,"HelTec Automation",1);//测试6*8字符
//        OLED_ShowStr(0,4,"Hello Tech",2);       //测试8*16字符
//        //DelayS(2);
//        rt_thread_mdelay(2000);
//        OLED_CLS();//清屏
//        OLED_OFF();//测试OLED休眠
//        //DelayS(2);
//        rt_thread_mdelay(2000);
//        OLED_ON();//测试OLED休眠后唤醒
//        OLED_DrawBMP(0,0,128,8,(unsigned char *)BMP1);//测试BMP位图显示
//        //DelayS(2);
//        rt_thread_mdelay(2000);
//        unsigned char str[10];
//        //j++;
//        str[10] = "fffff";
        if(screen==0)
        {
            OLED_CLS();//清屏
            OLED_ShowStr(0,0,">>  Raspi IP  <<",2);       //测试8*16字符
            OLED_ShowStr(0,3,"Wlan mode:",1);       //测试8*16字符
            if(rasp_info.wlan_mode == WIFI_MODE_AP)
                OLED_ShowStr(62,3,"AP",1);       //测试8*16字符
            else if(rasp_info.wlan_mode == WIFI_MODE_CLIENT)
                OLED_ShowStr(62,3,"Client",1);       //测试8*16字符
            else
                OLED_ShowStr(62,3,"NaN",1);       //测试8*16字符
            OLED_ShowStr(0,5,"Wifi:",1);       //测试8*16字符
            sprintf(str_f,"%d.%d.%d.%d",rasp_info.wlan_ip[3],rasp_info.wlan_ip[2],rasp_info.wlan_ip[1],rasp_info.wlan_ip[0]);
            OLED_ShowStr(31,5,str_f,1);       //测试8*16字符
            OLED_ShowStr(0,7,"eth:",1);       //测试8*16字符
            sprintf(str_f,"%d.%d.%d.%d",rasp_info.eth_ip[3],rasp_info.eth_ip[2],rasp_info.eth_ip[1],rasp_info.eth_ip[0]);
            OLED_ShowStr(31,7,str_f,1);       //测试8*16字符
            screen ++;
            rt_thread_mdelay(3000);
        }
        if(screen==1)
        {
            if(rasp_info.wlan_mode == WIFI_MODE_AP || rasp_info.wlan_mode == WIFI_MODE_NAN)
            {
                OLED_CLS();//清屏
                OLED_ShowStr(0,0,">>  Raspi AP  <<",2);       //测试8*16字符
                OLED_ShowStr(0,4,"Wifi: NCUT-EPRobot",1);       //测试8*16字符
                OLED_ShowStr(0,6,"Psd: 12345678",1);       //测试8*16字符
                rt_thread_mdelay(3000);
            }
            screen ++;
        }
        if(screen==2)
        {
            OLED_CLS();//清屏
            OLED_ShowStr(0,0,">>SSH Connect<<",2);       //测试8*16字符
            if(rasp_info.wlan_ip[3]!=0 && rasp_info.eth_ip[3]!=0)
                OLED_ShowStr(0,3,"-Both wlan & eth OK-",1);       //测试8*16字符
            else if(rasp_info.wlan_ip[3]==0 && rasp_info.eth_ip[3]!=0)
                OLED_ShowStr(0,3,"-Only eth OK-",1);       //测试8*16字符
            else if(rasp_info.wlan_ip[3]!=0 && rasp_info.eth_ip[3]==0)
                OLED_ShowStr(0,3,"-Only wlan OK-",1);       //测试8*16字符
            else if(rasp_info.wlan_ip[3]==0 && rasp_info.eth_ip[3]==0)
                OLED_ShowStr(0,3,"-192.168.12.1-",1);       //测试8*16字符
            OLED_ShowStr(0,5,"usr: EPRobot",1);       //测试8*16字符
            OLED_ShowStr(0,7,"psd: ncut1234",1);       //测试8*16字符
            screen ++;
            rt_thread_mdelay(3000);
        }
        if(screen==3)
        {
            OLED_CLS();//清屏
            OLED_ShowStr(0,0,">>> EPRobot <<<",2);       //测试8*16字符
            OLED_ShowStr(0,3,"Bat_vol: ",1);       //测试8*16字符
            OLED_ShowStr(88,3,"V",1);
            OLED_ShowStr(0,5,"Speed_now: ",1);
            OLED_ShowStr(100,5,"m/s",1);
            OLED_ShowStr(0,7,"Steer_now: ",1);
            OLED_ShowStr(100,7,"rad",1);
            screen ++;
            for(i=0;i<15;i++)
            {
                sprintf(str_f,"%.2f",vol_bat_temp[0]);
                OLED_ShowStr(56,3,str_f,1);
                sprintf(str_f,"%.2f",(Back_Leftmoto.Current_Speed+Back_Rightmoto.Current_Speed)/2);
                OLED_ShowStr(68,5,str_f,1);
                sprintf(str_f,"%.2f",DiversionAngleVal/180);
                OLED_ShowStr(68,7,str_f,1);
                rt_thread_mdelay(200);
            }

        }
        if(screen==4)
        {
           OLED_CLS();//清屏
           OLED_ShowStr(0,0,">> Raspi CPU <<",2);       //测试8*16字符
           OLED_ShowStr(0,3,"CPU_Temp: ",1);       //测试8*16字符
           OLED_ShowStr(92,3,"C",1);
           OLED_ShowStr(0,5,"CPU_Used: ",1);
           OLED_ShowStr(92,5,"%",1);
           OLED_ShowStr(0,7,"MCU_Temp: ",1);
           OLED_ShowStr(92,7,"C",1);
           screen ++;
           for(i=0;i<15;i++)
           {
               sprintf(str_f,"%.2f",rasp_info.cpu_temperature);
               OLED_ShowStr(58,3,str_f,1);
               sprintf(str_f,"%.1f",rasp_info.cpu_used);
               OLED_ShowStr(59,5,str_f,1);
               sprintf(str_f,"%.2f",vol_bat_temp[1]);
               OLED_ShowStr(58,7,str_f,1);
               rt_thread_mdelay(200);
           }
        }
        if(screen==5)
        {
           OLED_CLS();//清屏
           OLED_ShowStr(0,0,">> Raspi RAM <<",2);       //测试8*16字符
           OLED_ShowStr(0,3,"RAM_Total: ",1);       //测试8*16字符
           OLED_ShowStr(100,3,"MB",1);
           OLED_ShowStr(0,5,"RAM_Used: ",1);
           OLED_ShowStr(100,5,"MB",1);
           OLED_ShowStr(0,7,"RAM_Perc: ",1);
           OLED_ShowStr(100,7,"%",1);
           screen ++;
           for(i=0;i<15;i++)
           {
               sprintf(str_f,"%d",rasp_info.ram_total);
               OLED_ShowStr(68,3,str_f,1);
               sprintf(str_f,"%d",rasp_info.ram_used);
               OLED_ShowStr(68,5,str_f,1);
               sprintf(str_f,"%.1f",(float)(rasp_info.ram_used*100.0/rasp_info.ram_total));
               OLED_ShowStr(68,7,str_f,1);
               rt_thread_mdelay(200);
           }
       }
        if(screen==6)
        {
           OLED_CLS();//清屏
           OLED_ShowStr(0,0,">> Raspi DISK <<",2);       //测试8*16字符
           OLED_ShowStr(0,3,"DISK_Total: ",1);       //测试8*16字符
           OLED_ShowStr(92,3,"GB",1);
           OLED_ShowStr(0,5,"DISK_Used: ",1);
           OLED_ShowStr(92,5,"GB",1);
           OLED_ShowStr(0,7,"DISK_Perc: ",1);
           OLED_ShowStr(102,7,"%",1);
           screen = 0;
           for(i=0;i<15;i++)
           {
               sprintf(str_f,"%d",rasp_info.disk_total);
               OLED_ShowStr(70,3,str_f,1);
               sprintf(str_f,"%d",rasp_info.disk_used);
               OLED_ShowStr(70,5,str_f,1);
               sprintf(str_f,"%.1f",(float)(rasp_info.disk_used*100.0/rasp_info.disk_total));
               OLED_ShowStr(70,7,str_f,1);
               rt_thread_mdelay(200);
           }
       }
    }
}


int OLED_thread_start(void)
{
    /* 静态创建线程 */

    /* 初始化线程 1，名称是 thread1，入口是 thread1_entry*/
    tid_oled = rt_thread_create("OLED",
            OLED_thread_entry,
                   RT_NULL,
                   1024,
                   30,
                   5);
        /* 启动线程 */
        if (tid_oled != RT_NULL)
            rt_thread_startup(tid_oled);

    return 0;
}

INIT_APP_EXPORT(OLED_thread_start);





