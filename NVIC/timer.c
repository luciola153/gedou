#include "timer.h"
#include "system.h"
void timer_init(void)
{
    HAL_TIM_Base_Start_IT(&htim6);

}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim->Instance == htim6.Instance)
	{
		//10ms响应区域
		time++;
		Time_100ms++;
		Time_1s++;

		//100ms响应区域
		if (Time_100ms >= 10)
		{

			Time_100ms = 0;

		}

		//1s响应区域
		if (Time_1s >= 100)
		{

			Time_1s = 0;
		}

		//OLED刷新率配置(20Hz)
		if(OLED_Update_flag != 1 && OLED_Update_time < 5)
		{
			OLED_Update_time++;
		}

		else if(OLED_Update_flag != 1 && OLED_Update_time >= 5)
		{
			OLED_Update_flag = 1;
			OLED_Update_time = 0;
		}
		//张大头超时检测
		zdt_over_time_jc();
	}

}

void zdt_over_time_jc(void)//张大头超时检测
{
	if(zdt_over_time[1] >=0 && zdt_run_flag[1] == 1)
	{
		zdt_over_time[1]-=0.01;
	}
	else if(zdt_over_time[1]<0 && zdt_run_flag[1] == 1)
	{
		zdt_run_flag[1]=0;
	}

	if(zdt_over_time[2] >=0 && zdt_run_flag[2] == 1)
	{
		zdt_over_time[2]-=0.01;
	}
	else if(zdt_over_time[2]<0 && zdt_run_flag[2] == 1)
	{
		zdt_run_flag[2]=0;
	}

	if(zdt_over_time[3] >=0 && zdt_run_flag[3] == 1)
	{
		zdt_over_time[3]-=0.01;
	}
	else if(zdt_over_time[3]<0 && zdt_run_flag[3] == 1)
	{
		zdt_run_flag[3]=0;
	}

    if(zdt_over_time[4] >=0 && zdt_run_flag[4] == 1)
    {
        zdt_over_time[4]-=0.01;
    }
    else if(zdt_over_time[4]<0 && zdt_run_flag[4] == 1)
    {
        zdt_run_flag[4]=0;
    }
}

uint8_t zdt_motor_stop_wait(uint8_t motor_1, uint8_t motor_2, uint8_t motor_3, uint8_t motor_4)                    //所有电机运动完??
{
	uint8_t wait = 1;
	wait = ( (motor_1 & zdt_run_flag[1] ) | (motor_2 & zdt_run_flag[2] ) | (motor_3 & zdt_run_flag[3] ) | (motor_4 & zdt_run_flag[4] ) );
	return wait;
}

void zuobiao(int32_t motor_pos_1, int32_t motor_pos_2, int32_t motor_pos_3, int32_t motor_pos_4)
{

	if(motor_pos_1 > now_pos[1])
	{
		zdt_Pos_mode(1, 250, 236, motor_pos_1 - now_pos[1]);
		delay_ms(3);
	}

	else if(motor_pos_1 < now_pos[1])
	{
		zdt_Pos_mode(1, -250, 236, now_pos[1] - motor_pos_1);
		delay_ms(3);
	}

	if(motor_pos_2 > now_pos[2])
	{
		zdt_Pos_mode(2, 250, 236, motor_pos_2 - now_pos[2]);
		delay_ms(3);
	}

	else if(motor_pos_2 < now_pos[2])
	{
		zdt_Pos_mode(2, -250, 236, now_pos[2] - motor_pos_2);
		delay_ms(3);
	}

	if(motor_pos_3 > now_pos[3])
	{
		zdt_Pos_mode(3, 20, 50, motor_pos_3 - now_pos[3]);
		delay_ms(3);
	}

	else if(motor_pos_3 < now_pos[3])
	{
		zdt_Pos_mode(3, -20, 50, now_pos[3] - motor_pos_3);
		delay_ms(3);
	}

    if(motor_pos_4 > now_pos[4])
    {
        zdt_Pos_mode(4, 250, 236, motor_pos_4 - now_pos[4]);
        delay_ms(3);
    }

    else if(motor_pos_4 < now_pos[4])
    {
        zdt_Pos_mode(4, -250, 236, now_pos[4] - motor_pos_4);
        delay_ms(3);
    }


	now_pos[1] = motor_pos_1;
	now_pos[2] = motor_pos_2;
	now_pos[3] = motor_pos_3;
    now_pos[4] = motor_pos_4;
}

void zdt_stop_read(void)
{
    if (RXdata_4[1].Rx[RXdata_4[1].number_finall - 2] == 0x9F && RXdata_4[1].Rx[RXdata_4[1].number_finall - 3] == 0xFD)
    {
        zdt_run_flag[RXdata_4[1].Rx[RXdata_4[1].number_finall - 4]] = 0;
    }
}


