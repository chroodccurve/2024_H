#include "ti_msp_dl_config.h"

#include "Control.h"
#include "Encoder.h"
#include "wit.h"
#include "Sensor.h"
#include "sys.h"
#include "Serial.h"
#include "OLED.h"

/* ========== 全局状态标志 ========== */
volatile int flag    = 0;    // 行驶段：0-停止，1-AB，2-BC，3-CD，4-DA
volatile int mode    = 0;    // 运行模式：0-暂停，1-题目1，2-题目2，3-题目3，4-题目4
volatile int flag_en = 0;    // 使能位：0-不使能，1-使能

/* ========== 编码器 ========== */
volatile uint32_t EncoderA_Port, EncoderB_Port;
volatile int32_t  EncoderA_CNT = 0, EncoderB_CNT = 0;
volatile int32_t  EncoderA_VEL = 0, EncoderB_VEL = 0;

/* ========== 控制目标 ========== */
float TargetA = 0.0f, TargetB = 0.0f;

/* ========== 姿态 ========== */
volatile float Yaw = 0.0f;

/* ========== 声光控制 ========== */
volatile int   LED_CNT    = 0;
volatile bool  flag_LED   = 0;

/* ========== 传感器数据缓冲区 ========== */
uint16_t Sensor_data[GRAYSCALE_SENSOR_CHANNELS];

/* LED 闪烁时长控制 */
#define LED_BLINK_COUNT  100

/* ========== OLED 显示刷新 ========== */
#define OLED_REFRESH_MS  50     // 50ms 刷新一次

/* ========== 函数声明 ========== */
void Key_Scan(void);
void LED_Sound(void);
void OLED_Display_Status(void);

/* ========== 主函数 ========== */
int main(void)
{
    SYSCFG_DL_init();

    Encoder_Init();        /* 编码器及 PWM 初始化 */
    WIT_Init();
    OLED_Init();
    Serial_Init();

    NVIC_EnableIRQ(GPIO_EncoderA_INT_IRQN);
    NVIC_EnableIRQ(GPIO_EncoderB_INT_IRQN);

    /* 使能控制定时器 */
    NVIC_EnableIRQ(TIMER_0_INST_INT_IRQN);
    DL_Timer_startCounter(TIMER_0_INST);

    // /* 启动延时，等待 MPU6050 稳定 */
    // for (int i = 0; i < 16; i++)
    // {
    //     delay_ms(1000);
    //     OLED_Printf(0, 0, OLED_6X8, "%d", i);
    //     OLED_Printf(0, 33, OLED_6X8, "y:%+4.1f", wit_data.yaw);
    //     OLED_Update();
    // }

    /* 记录初始偏航角 */
    delay_ms(2000);
    Yaw = wit_data.yaw;

    unsigned long last_oled_tick = 0;
    get_clock_ms(&last_oled_tick);

    while (1)
    {
        Key_Scan();                     /* 按键扫描 */
        Sensor_Read_All(Sensor_data);   /* 读取灰度传感器 */

        /* ---- OLED 刷新（50ms 间隔） ---- */
        unsigned long now;
        get_clock_ms(&now);
        if (now - last_oled_tick >= OLED_REFRESH_MS)
        {
            OLED_Display_Status();
            OLED_Update();
            last_oled_tick = now;
        }

        // /* ---- 串口调试输出 ---- */
        // Serial_Printf("[plot, %d, %d, %d, %d]",
        //               (int)TargetA, EncoderA_VEL,
        //               (int)TargetB, EncoderB_VEL);

        // delay_ms(20);

        /* ---- 控制使能 ---- */
        if (flag_en)
        {
            Follow_Route();     /* 路径控制（更新 flag） */
            LED_Sound();        /* 声光提示 */
        }
    }
}

/* ===========================================================
 *  OLED 显示状态
 *  显示：传感器状态、flag/mode/圈数、姿态角、速度
 * =========================================================== */
void OLED_Display_Status(void)
{
    /* 第1行：8路灰度传感器值 */
    OLED_Printf(0,  0, OLED_6X8, "%d", P1);
    OLED_Printf(7,  0, OLED_6X8, "%d", P2);
    OLED_Printf(13, 0, OLED_6X8, "%d", P3);
    OLED_Printf(19, 0, OLED_6X8, "%d", P4);
    OLED_Printf(25, 0, OLED_6X8, "%d", P5);
    OLED_Printf(31, 0, OLED_6X8, "%d", P6);
    OLED_Printf(37, 0, OLED_6X8, "%d", P7);
    OLED_Printf(43, 0, OLED_6X8, "%d", P8);

    /* 状态标志 */
    OLED_Printf(55, 0,  OLED_6X8, "flag:%d",  flag);
    OLED_Printf(55, 9,  OLED_6X8, "mode:%d",  mode);
    OLED_Printf(55, 17, OLED_6X8, "en:%d",    flag_en);
    OLED_Printf(55, 33, OLED_6X8, "Yaw:%d",   Yaw);


    /* 圈数显示（题目3/4时有效） */
    if (mode == MODE_CROSS)
    {
        OLED_Printf(55, 25, OLED_6X8, "Lap:1/1");
    }
    else if (mode == MODE_4LAP)
    {
        OLED_Printf(55, 25, OLED_6X8, "Lap:%d/4", g_lap_count);
    }
    else
    {
        /* 题目1/2 不显示圈数 */
        OLED_Printf(55, 25, OLED_6X8, "       ");
    }

    /* 姿态角 */
    OLED_Printf(0,  17, OLED_6X8, "p:%+4.1f", wit_data.pitch);
    OLED_Printf(0,  25, OLED_6X8, "r:%+4.1f", wit_data.roll);
    OLED_Printf(0,  33, OLED_6X8, "y:%+4.1f", wit_data.yaw);

    /* 电机速度 */
    OLED_Printf(0,  49, OLED_6X8, "%+6d", EncoderA_VEL);
    OLED_Printf(0,  57, OLED_6X8, "%+6d", EncoderB_VEL);
}

/* ===========================================================
 *  定时器0中断 — 周期控制
 * =========================================================== */
void TIMER_0_INST_IRQHandler(void)
{
    switch (DL_TimerA_getPendingInterrupt(TIMER_0_INST))
    {
        case DL_TIMERA_IIDX_ZERO:
            if (flag == SEG_STOP || flag_en == 0 || mode == MODE_STOP)
            {
                Set_Pwm(0, 0);
            }
            else if (flag_en)
            {
                Control();
            }
            break;

        default:
            break;
    }
}

/* ===========================================================
 *  GPIO 中断 — MPU6050 数据就绪 + 编码器
 * =========================================================== */
void GROUP1_IRQHandler(void)
{
    Encodering();
    switch (DL_Interrupt_getPendingGroup(DL_INTERRUPT_GROUP_1))
    {
        #if defined GPIO_MULTIPLE_GPIOA_INT_IIDX
        case GPIO_MULTIPLE_GPIOA_INT_IIDX:
            switch (DL_GPIO_getPendingInterrupt(GPIOA))
            {
                case GPIO_MPU6050_PIN_MPU6050_INT_IIDX:
                    Read_Quad();
                    break;

                default:
                    break;
            }
        #endif

        default:
            break;
    }
}

/* ===========================================================
 *  按键扫描
 *  S2 : 切换 mode（0→1→2→3→4→0）
 *  EN : 使能/停止
 * =========================================================== */
void Key_Scan(void)
{
    /* 模式切换按键 S2 */
    if (DL_GPIO_readPins(KEY_PORT, KEY_S2_PIN) == 0)
    {
        delay_ms(10);
        if (DL_GPIO_readPins(KEY_PORT, KEY_S2_PIN) == 0)
        {
            while (DL_GPIO_readPins(KEY_PORT, KEY_S2_PIN) == 0);  // 等待释放

            /* 先停止当前运行 */
            if (flag_en)
            {
                flag_en = 0;
                flag    = SEG_STOP;
            }

            mode = (mode + 1) % 5;

            /* 重置所有 PID 和圈数状态 */
            GYRO_Control_Reset();
            g_lap_count    = 0;
            g_target_laps  = 0;
            g_seg_pass_flag = 0;

            /* 根据模式设定目标圈数 */
            if (mode == MODE_CROSS)    g_target_laps = 1;
            if (mode == MODE_4LAP)     g_target_laps = 4;
        }
    }

    /* 使能按键 EN */
    if (DL_GPIO_readPins(KEY_PORT, KEY_EN_PIN) == 0)
    {
        delay_ms(10);
        if (DL_GPIO_readPins(KEY_PORT, KEY_EN_PIN) == 0)
        {
            while (DL_GPIO_readPins(KEY_PORT, KEY_EN_PIN) == 0);  // 等待释放

            flag_en = 1 - flag_en;

            if (flag_en == 1)
            {
                /* 启动时重置状态 */
                flag            = SEG_AB;      // 从 AB 段开始
                g_lap_count     = 0;
                g_seg_pass_flag = 0;
                GYRO_Control_Reset();

                /* 记录初始 Yaw（如果还没记录或偏差较大） */
                Yaw = wit_data.yaw;

                /* 模式1特殊：记录启动时间 */
                if (mode == MODE_A2B)
                {
                    /* 重置 PID 积累量 */
                    Control_Mode1_Start();
                }
            }
            else
            {
                flag = SEG_STOP;
                Set_Pwm(0, 0);
            }
        }
    }
}


/* ===========================================================
 *  声光提示
 *  每经过一个路径检测点（flag 切换时）闪烁 LED + 蜂鸣器
 * =========================================================== */
void LED_Sound(void)
{
    if (flag_LED)
    {
        LED_High;
        Buzzer_High;
        LED_CNT = LED_CNT + 1;
        if (LED_CNT >= LED_BLINK_COUNT)
        {
            LED_Low;
            Buzzer_Low;
            LED_CNT    = 0;
            flag_LED   = 0;
            g_seg_pass_flag = 0;
        }
    }
}