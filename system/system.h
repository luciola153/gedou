#ifndef SYSTEM_H
#define SYSTEM_H

/* ========== 关闭特定警告 ========== */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-braces"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
/* ================================== */

#define subdivision 16
#define PI 3.14159265358979323846f
#define Log 1

#include "gpio.h"
#include "stm32f4xx_hal.h"
#include "usart.h"
#include "main.h"
#include "tim.h"

#include "UART_NVIC.h"
#include "OLED.h"
#include "sys.h"
#include "app_main.h"
#include "delay.h"
#include "timer.h"
#include "task_execute.h"
#include "bsp_motor.h"
#include "uart_execute.h"
#include "Emm_V5.h"
#include "myADC.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stdarg.h"
#include "stdbool.h"

extern uint32_t time;                //系统运行时间，单位：10ms
extern uint16_t Time_100ms;          //100ms定时器
extern uint16_t Time_1s;             //1s定时器
extern uint8_t OLED_Update_flag;   //OLED更新标志位
extern uint8_t OLED_Update_time;   //OLED更新计时器
extern uint8_t run_mode;             //运行模式选择
extern float speed1, speed2, speed3, speed4; //四个电机速度值
extern uint8_t zdt_run_flag[5];      //张大头通讯控制电机运动标志位
extern float zdt_over_time[5];      //张大头运行超时时间
extern float zdt_over_time_max[5];   //张大头最大运行超时时间
extern int now_pos[5];               //当前坐标
extern int zdt_pos[5];               //目标坐标
extern uint8_t ctrl_flag;
extern uint8_t motor_flag;
extern float voltage; //电池电压值
extern uint8_t distance;


u32 myabs(long int a);

/* ========== 恢复警告 ========== */
#pragma GCC diagnostic pop
/* ============================== */

#endif 
