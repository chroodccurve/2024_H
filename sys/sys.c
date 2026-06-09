#include "sys.h"

volatile unsigned long tick_ms;

/* ===========================================================
 *  设定指定定时器通道的占空比
 * =========================================================== */
void Set_Duty(GPTIMER_Regs *PWMA, DL_TIMER_CC_INDEX Channel, int ARR, float duty)
{
    uint32_t CompareValue;
    CompareValue = ARR * duty;
    DL_Timer_setCaptureCompareValue(PWMA, CompareValue, Channel);
}

/* ===========================================================
 *  设定指定定时器频率
 * =========================================================== */
void Set_Freq(GPTIMER_Regs *PWMA, uint32_t CLK_FREQ, uint32_t freq)
{
    uint32_t period;
    period = CLK_FREQ / freq;
    DL_Timer_setLoadValue(PWMA, period);
}

/* ===========================================================
 *  毫秒级延时（阻塞）
 * =========================================================== */
void delay_ms(uint32_t ms)
{
    while (ms--)
        delay_cycles(CPUCLK_FREQ / 1000);
}

/* ===========================================================
 *  微秒级延时（阻塞）
 * =========================================================== */
void delay_us(uint32_t us)
{
    while (us--)
        delay_cycles(CPUCLK_FREQ / 1000000);
}

/* ===========================================================
 *  获取系统时钟计数（毫秒）
 *  由 SysTick 中断更新
 * =========================================================== */
int get_clock_ms(unsigned long *count)
{
    if (!count)
        return 1;
    *count = tick_ms;
    return 0;
}

/* ===========================================================
 *  绝对值
 * =========================================================== */
int myabs(int x)
{
    return (x < 0) ? -x : x;
}

/* ===========================================================
 *  角度归一化  [-180, +180]
 *  将任意角度（如 yaw 差值）归一化到 -180° ~ +180°
 *  解决 JY901B yaw 在 ±180° 跳变导致的 360° 数值跳变
 * =========================================================== */
float Angle_Normalize(float angle)
{
    while (angle > 180.0f)  angle -= 360.0f;
    while (angle < -180.0f) angle += 360.0f;
    return angle;
}

/* ===========================================================
 *  SysTick 中断（1ms）
 * =========================================================== */
void SysTick_Handler(void)
{
    tick_ms++;
}
