#include "APP_MAIN.h"
#include "system.h"



void APP_Init(void)        //状态机初始化
{
    timer_init();
    UART_DMA_Init();
    OLED_Init();
    Motor_Init();
    motor_all_enable();
    dir_control();
    zdt_Pos_mode(1, 0, 0, 0);
    delay_ms(2000);

}

void APP_MAIN(void)        //状态机主函数
{
    OLED_Show();
    motor_speed_calculate(speed1, speed2, speed3, speed4);
    test_all_task();
    main_loop();
    voltage = read_battery_voltage(); // 直接读取并返回最新值
}

void test_all_task(void)   //任务切换函数
{
    switch (run_mode)
    {
        case 0:
            run_mode_zero();
            break;

        case 1:
            run_mode_one();
            break;

        case 2:
            run_mode_two();
            break;

        case 3:
            run_mode_three();
            break;

        case 4:
            run_mode_four();
            break;

        case 5:
            run_mode_five();
            break;

        case 6:
            run_mode_six();
            break;

    }
}

//OLED显示函数
void OLED_Show(void)
{
    if(OLED_Update_flag == 1)
    {
        OLED_Clear();
        //OLED_ShowNum(0, 0, time, 4, OLED_8X16);
        OLED_ShowString(0, 0, "vol:", OLED_8X16);
        OLED_ShowFloatNum(32, 0, voltage, 2, 2, OLED_8X16); //显示电池电压
        OLED_Update();
        OLED_Update_flag = 0;
    }

}


