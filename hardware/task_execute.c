#include "task_execute.h"
#include "system.h"

void run_mode_zero(void)
{
    //任务0代码
    if(ctrl_flag == 0)
    {
        zuobiao(0,3200,0,3200);
        ctrl_flag = 1;
    }
}

void run_mode_one(void)
{
    //任务1代码
}

void run_mode_two(void)
{
    //任务2代码
}

void run_mode_three(void)
{
    //任务3代码
}

void run_mode_four(void)
{
    //任务4代码
}

void run_mode_five(void)
{
    //任务5代码
}

void run_mode_six(void)
{
    //任务6代码
}

