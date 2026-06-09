#ifndef __SYS_H
#define __SYS_H

#include "ti_msp_dl_config.h"
#include "stdio.h"
#include "string.h"
#include "math.h"


/* ========== 电机方向控制 ========== */
#define AIN1_High       DL_GPIO_setPins(DIR_PORT, DIR_AIN1_PIN)
#define AIN1_Low        DL_GPIO_clearPins(DIR_PORT, DIR_AIN1_PIN)
#define AIN2_High       DL_GPIO_setPins(DIR_PORT, DIR_AIN2_PIN)
#define AIN2_Low        DL_GPIO_clearPins(DIR_PORT, DIR_AIN2_PIN)
#define BIN1_High       DL_GPIO_setPins(DIR_PORT, DIR_BIN1_PIN)
#define BIN1_Low        DL_GPIO_clearPins(DIR_PORT, DIR_BIN1_PIN)
#define BIN2_High       DL_GPIO_setPins(DIR_PORT, DIR_BIN2_PIN)
#define BIN2_Low        DL_GPIO_clearPins(DIR_PORT, DIR_BIN2_PIN)

/* ========== LED & 蜂鸣器 ========== */
#define LED_High        DL_GPIO_clearPins(LED_PIN_LED_PORT, LED_PIN_LED_PIN)
#define Buzzer_High     DL_GPIO_clearPins(LED_PIN_Buzzer_PORT, LED_PIN_Buzzer_PIN)
#define LED_Low         DL_GPIO_setPins(LED_PIN_LED_PORT, LED_PIN_LED_PIN)
#define Buzzer_Low      DL_GPIO_setPins(LED_PIN_Buzzer_PORT, LED_PIN_Buzzer_PIN)

/* ========== 工具函数 ========== */
void    delay_ms(uint32_t ms);
void    delay_us(uint32_t us);
int     get_clock_ms(unsigned long *count);
void    Set_Duty(GPTIMER_Regs *PWMA, DL_TIMER_CC_INDEX Channel, int ARR, float duty);
void    Set_Freq(GPTIMER_Regs *PWMA, uint32_t CLK_FREQ, uint32_t freq);
int     myabs(int x);
float   Angle_Normalize(float angle);

#endif /* __SYS_H */
