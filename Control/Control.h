#ifndef __CONTROL_H
#define __CONTROL_H

#include "sys.h"

/* 主控制函数（定时器中断中调用） */
void    Control(void);

/* 模式1启动计时（由 main 调用） */
void    Control_Mode1_Start(void);

/* 跨圈重置 AB/CD 段计时标志（不重置 PID 累积量） */
void    Control_Lap_Reset(void);

/* PWM 设置 */
void    Set_Pwm(int Left, int Right);

/* PID 计算函数 */
float   PID_A(float Encoder, float Target);
float   PID_B(float Encoder, float Target);
float   GYRO_Control(float now, float target);
void    GYRO_Control_Reset(void);
float   PID_Turn(float Pos, float Target);

/* 限幅工具 */
float   PWM_Limit(float IN, float max, float min);

#endif