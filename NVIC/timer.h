#ifndef TIMER_H__
#define TIMER_H__

#include "system.h"

void timer_init(void);
void MytimerHandler(void);
void zdt_over_time_jc(void);//�Ŵ�ͷ��ʱ���
uint8_t zdt_motor_stop_wait(uint8_t motor_1, uint8_t motor_2, uint8_t motor_3, uint8_t motor_4);                    //���е���˶���??
void zuobiao(int32_t motor_pos_1, int32_t motor_pos_2, int32_t motor_pos_3, int32_t motor_pos_4);
void zdt_stop_read(void);
#endif



