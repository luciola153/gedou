#include "system.h"
#include <stdio.h>
/* ========== 关闭特定警告 ========== */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-braces"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
/* ================================== */

//定时器节点控制
uint32_t time;    //系统运行时间，单位：10ms
uint16_t Time_100ms; //100ms定时器
uint16_t Time_1s;    //1s定时器

//OLED更新标志位
uint8_t OLED_Update_flag;   //OLED更新标志位
uint8_t OLED_Update_time;   //OLED更新计时器

//状态跳转参数
uint8_t run_mode;             //运行模式选择

//电机控制参数
float speed1, speed2, speed3, speed4; //四个电机速度值

//张大头通讯控制电机运动标志位
uint8_t zdt_run_flag[5];

//张大头运行超时时间
float zdt_over_time[5];
float zdt_over_time_max[5];

//当前坐标
int now_pos[5];
//目标坐标
int tar_pos[5];

//控制标志位
uint8_t ctrl_flag;

//电机标志位
uint8_t motor_flag;

//
float voltage = 0.0f; //电池电压值

//红外距离检测
uint8_t distance;
 
u32 myabs(const long int a)
{ 		   
	  u32 temp;
	  if(a<0)  temp=-a;
	  else temp=a;
	  return temp;
}

// 重定向 printf 到 USART3
int fputc(int ch, FILE *f __attribute__((unused)))  // 使用 attribute 关闭警告
{
	// 等待发送寄存器空
	while ((USART3->SR & USART_SR_TXE) == 0);
	USART3->DR = (ch & 0xFF);
	return ch;
}

// 重定向输入（可选）
int fgetc(FILE *f __attribute__((unused)))
{
	while ((USART3->SR & USART_SR_RXNE) == 0);
	return (uint8_t)(USART3->DR & 0xFF);
}


/* ========== 恢复警告 ========== */
#pragma GCC diagnostic pop
/* ============================== */
