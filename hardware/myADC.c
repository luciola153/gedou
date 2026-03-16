#include "myADC.h"
#include "system.h"


// 电池电压采样函数 - 封装为独立函数
static float battery_voltage = 0.0f;  // 静态变量，不污染外部代码

/**
 * 读取电池电压 - 使用分压电路（100k + 10k），通过ADC2的PA1引脚
 * @return 电池电压值（单位：伏特）
 */
float read_battery_voltage(void)
{
    uint8_t i = 0;
    uint32_t total_adc = 0;

    for(i = 0; i < 200; i++) // 对PA1上的电池分压进行200次采样
    {
        HAL_ADC_Start(&hadc2);  // 启动ADC2转换（PA1连接到ADC2_IN1）

        if(HAL_ADC_PollForConversion(&hadc2, HAL_MAX_DELAY) == HAL_OK)  // 等待转换完成
        {
            total_adc += HAL_ADC_GetValue(&hadc2);  // 获取ADC值并累加
        }

        HAL_ADC_Stop(&hadc2);  // 停止ADC2转换
        delay_us(100);  // 短暂延时，避免连续转换过快
    }

    // 计算平均ADC值
    uint32_t avg_adc = total_adc / 200;

    // 根据分压电路计算实际电池电压
    // 分压比 = (100k + 10k) / 10k = 11倍
    battery_voltage = (avg_adc * 3.3f / 4095.0f) * 11.0f;  // 3.3V参考电压，12位ADC，分压比11

    return battery_voltage;
}

/**
 * 获取上次采样的电池电压值
 * @return 电池电压值（单位：伏特）
 */
float get_last_battery_voltage(void)
{
    return battery_voltage;
}
