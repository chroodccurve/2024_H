#include "Control.h"
#include "Sensor.h"
#include "wit.h"

/* ========== PWM 限幅 ========== */
#define PWM_LIMIT_MAX       3800

/* ========== PID 参数 ========== */
/* 速度环 PID（增量式） */
#define SPD_Kp     40.0f
#define SPD_Ki     0.15f
#define SPD_Kd     0.02f

/* 弯道巡线 PID（用于 BC/DA 弧线段） */
#define TURN_Kp    2.0f
#define TURN_Ki    0.05f
#define TURN_Kd    0.5f

/* 陀螺仪姿态 PID */
#define GYRO_Kp    1.0f
#define GYRO_Ki    0.0f
#define GYRO_Kd    0.0f

/* ========== 速度设定 ========== */
#define SPEED_FAST      30.0f    // 直道快速
#define SPEED_SLOW      15.0f    // 弧道慢速
#define SPEED_FAST_MAX  60.0f    // 直道限幅
#define SPEED_SLOW_MAX  30.0f    // 弧道限幅
#define SPEED_MIN       0.0f

/* 弯道减速触发阈值 */
#define BIAS_TURN_THRESHOLD  5

/* 题目1计时限制（15秒），防止卡死 */
#define MODE1_TIMEOUT_MS    18000UL
/* 题目3 A→C 直行延时（3秒后开始转向） */
#define CROSS_AB_STRAIGHT_MS 2380UL
#define CROSS_CD_STRAIGHT_MS 2150UL

/* ========== 全局变量 ========== */
float Speed_Middle_Fast = SPEED_FAST;
float Speed_Middle_Slow = SPEED_SLOW;
int   Motor_Left, Motor_Right;

extern float Yaw;
// extern float yaw;
extern uint32_t num;
extern volatile int mode;
extern volatile int flag;
extern volatile int32_t EncoderA_VEL, EncoderB_VEL;

/* PID 状态保持 */
static float Bias_ang = 0.0f, Last_bias_ang = 0.0f, Last2_bias_ang = 0.0f, Pwm_ang = 0.0f;
static float Bias_Turn = 0.0f, Last_bias_Turn = 0.0f, Last2_bias_Turn = 0.0f, Pwm_Turn = 0.0f;
static float Bias_A = 0.0f, Last_bias_A = 0.0f, Last2_bias_A = 0.0f, Pwm_A = 0.0f;
static float Bias_B = 0.0f, Last_bias_B = 0.0f, Last2_bias_B = 0.0f, Pwm_B = 0.0f;

/* 模式1超时计数 */
static unsigned long mode1_start_ms = 0;

/* 题目3 AB段直行计时（检测进入AB段后，前N秒直行再转向） */
static unsigned long cross_ab_start_ms = 0;
static int           cross_ab_last_flag = -1;

/* 题目3 CD段拐弯计时（检测进入CD段后，前N秒大拐弯再回正） */
static unsigned long cross_cd_start_ms = 0;
static int           cross_cd_last_flag = -1;

/* ===========================================================
 *  Control — 主控制函数
 *  在定时器中断中周期调用（约 100Hz）
 * =========================================================== */
void Control(void)
{
    extern float TargetA, TargetB;
    float bias = 0.0f;          // 巡线/陀螺仪偏差

    /* ---------- 题目1：A→B 直行 ---------- */
    if (mode == MODE_A2B)
    {
        if (flag == SEG_AB)
        {
            bias = GYRO_Control(wit_data.yaw - Yaw, 0.0f);

            /* 超时保护：15秒还没到B则停车 */
            unsigned long now;
            get_clock_ms(&now);
            if (now - mode1_start_ms > MODE1_TIMEOUT_MS)
            {
                flag = SEG_STOP;
                Set_Pwm(0, 0);
                return;
            }
        }
        else
        {
            Set_Pwm(0, 0);
            return;
        }

        TargetA = PWM_Limit(SPEED_FAST + PWM_Limit(bias, 30.0f, -30.0f), SPEED_FAST_MAX, SPEED_MIN);
        TargetB = PWM_Limit(SPEED_FAST - PWM_Limit(bias, 30.0f, -30.0f), SPEED_FAST_MAX, SPEED_MIN);
    }

    /* ---------- 题目2：A→B→C→D→A（正向一圈） ---------- */
    else if (mode == MODE_LAP_1)
    {
        if (flag == SEG_AB)
        {
            /* A→B：陀螺仪直行 */
            bias = GYRO_Control(wit_data.yaw - Yaw, 0.0f);
        }
        else if (flag == SEG_BC)
        {
            /* B→C：弧线，右侧贴线循迹 */
            bias = (float)GetLineBias_BC_DA();
        }
        else if (flag == SEG_CD)
        {
            /* C→D：180°掉头后直行 */
            bias = GYRO_Control(wit_data.yaw - Yaw, -178.0f);
        }
        else if (flag == SEG_DA)
        {
            /* D→A：弧线，右侧贴线循迹 */
            bias = (float)GetLineBias_BC_DA();
        }
        else
        {
            Set_Pwm(0, 0);
            return;
        }

        /* 根据偏差大小自适应速度（弯道减速） */
        float abs_bias = (bias < 0) ? -bias : bias;
        if (abs_bias > BIAS_TURN_THRESHOLD)
        {
            /* 大偏差 = 弯道，使用慢速 */
            Speed_Middle_Fast = SPEED_SLOW;
            TargetA = PWM_Limit(Speed_Middle_Fast + PWM_Limit(bias, 10.0f, -10.0f), SPEED_SLOW_MAX, SPEED_MIN);
            TargetB = PWM_Limit(Speed_Middle_Fast - PWM_Limit(bias, 10.0f, -10.0f), SPEED_SLOW_MAX, SPEED_MIN);
        }
        else
        {
            /* 小偏差 = 直道，使用快速 */
            Speed_Middle_Fast = SPEED_FAST;
            TargetA = PWM_Limit(Speed_Middle_Fast + PWM_Limit(bias, 30.0f, -30.0f), SPEED_FAST_MAX, SPEED_MIN);
            TargetB = PWM_Limit(Speed_Middle_Fast - PWM_Limit(bias, 30.0f, -30.0f), SPEED_FAST_MAX, SPEED_MIN);
        }
    }

    /* ---------- 题目3：A→C→B→D→A（交叉一圈） ---------- */
    else if (mode == MODE_CROSS)
    {
        if (flag == SEG_AB)
        {
            /* A→C：先大角度左转80°持续3秒，再回正直行 */

            /* 检测进入 AB 段 → 记录起始时间 */
            if (cross_ab_last_flag != SEG_AB)
            {
                get_clock_ms(&cross_ab_start_ms);
                cross_ab_last_flag = SEG_AB;
            }

            unsigned long now;
            get_clock_ms(&now);

            if (now - cross_ab_start_ms < CROSS_AB_STRAIGHT_MS)
            {
                /* 前3秒：猛左转80°，快速偏离B点方向 */
                bias = GYRO_Control(wit_data.yaw - Yaw, -60.0f);
            }
            else
            {
                /* 3秒后：回正直行，朝C点方向前进 */
                bias = GYRO_Control(wit_data.yaw - Yaw, 0.0f);
            }
        }
        else if (flag == SEG_BC)
        {
            /* C→B：弧线，右侧贴线循迹 */
            bias = (float)GetLineBias_BC_DA();
        }
        else if (flag == SEG_CD)
        {
            /* B→D：先大角度右转80°持续3秒，再回正直行 */

            /* 检测进入 CD 段 → 记录起始时间 */
            if (cross_cd_last_flag != SEG_CD)
            {
                get_clock_ms(&cross_cd_start_ms);
                cross_cd_last_flag = SEG_CD;
            }

            unsigned long now;
            get_clock_ms(&now);

            if (now - cross_cd_start_ms < CROSS_CD_STRAIGHT_MS)
            {
                /* 前3秒：大拐弯，快速偏离C点方向 */
                bias = GYRO_Control(wit_data.yaw - Yaw, 180.0f + 68.0f);
            }
            else
            {
                /* 3秒后：回正直行，朝D点方向 */
                bias = GYRO_Control(wit_data.yaw - Yaw, 180.0f);
            }
        }
        else if (flag == SEG_DA)
        {
            /* D→A：弧线（特殊路径） */
            bias = (float)GetLineBias_BC_DA();
        }
        else
        {
            Set_Pwm(0, 0);
            return;
        }

        /* 同样根据偏差自适应速度 */
        // abs_bias = (bias < 0) ? -bias : bias;
        if (flag == SEG_AB || flag == SEG_CD)
        {
            /* 直道段，快速 */
            Speed_Middle_Fast = SPEED_FAST;
            TargetA = PWM_Limit(Speed_Middle_Fast + PWM_Limit(bias, 30.0f, -30.0f), SPEED_FAST_MAX, SPEED_MIN);
            TargetB = PWM_Limit(Speed_Middle_Fast - PWM_Limit(bias, 30.0f, -30.0f), SPEED_FAST_MAX, SPEED_MIN);
        }
        else
        {
            /* 弧线段，慢速 */
            Speed_Middle_Fast = SPEED_SLOW;
            TargetA = PWM_Limit(Speed_Middle_Fast + PWM_Limit(bias, 10.0f, -10.0f), SPEED_SLOW_MAX, SPEED_MIN);
            TargetB = PWM_Limit(Speed_Middle_Fast - PWM_Limit(bias, 10.0f, -10.0f), SPEED_SLOW_MAX, SPEED_MIN);
        }
    }

    /* ---------- 题目4：交叉路径4圈 ---------- */
    else if (mode == MODE_4LAP)
    {
        if (flag == SEG_AB)
        {
            /* A→C：先大角度左转80°持续3秒，再回正直行 */

            /* 检测进入 AB 段 → 记录起始时间 */
            if (cross_ab_last_flag != SEG_AB)
            {
                get_clock_ms(&cross_ab_start_ms);
                cross_ab_last_flag = SEG_AB;
            }

            unsigned long now;
            get_clock_ms(&now);

            if (now - cross_ab_start_ms < CROSS_AB_STRAIGHT_MS)
            {
                /* 前3秒：猛左转80°，快速偏离B点方向 */
                bias = GYRO_Control(wit_data.yaw - Yaw, -60.0f);
            }
            else
            {
                /* 3秒后：回正直行，朝C点方向前进 */
                bias = GYRO_Control(wit_data.yaw - Yaw, 0.0f);
            }
        }
        else if (flag == SEG_BC)
        {
            bias = (float)GetLineBias_BC_DA();
        }
        else if (flag == SEG_CD)
        {
            /* B→D：先大角度右转80°持续3秒，再回正直行 */

            /* 检测进入 CD 段 → 记录起始时间 */
            if (cross_cd_last_flag != SEG_CD)
            {
                get_clock_ms(&cross_cd_start_ms);
                cross_cd_last_flag = SEG_CD;
            }

            unsigned long now;
            get_clock_ms(&now);

            if (now - cross_cd_start_ms < CROSS_CD_STRAIGHT_MS)
            {
                /* 前3秒：大拐弯，快速偏离C点方向 */
                bias = GYRO_Control(wit_data.yaw - Yaw, 180.0f + 68.0f);
            }
            else
            {
                /* 3秒后：回正直行，朝D点方向 */
                bias = GYRO_Control(wit_data.yaw - Yaw, 180.0f);
            }
        }
        else if (flag == SEG_DA)
        {
            bias = (float)GetLineBias_BC_DA();
        }
        else
        {
            Set_Pwm(0, 0);
            return;
        }

        /* 题目4要求尽可能快，但在弧线段仍需减速保证循迹 */
        // abs_bias = (bias < 0) ? -bias : bias;
        if (flag == SEG_AB || flag == SEG_CD)
        {
            /* 直道段：全速 */
            Speed_Middle_Fast = SPEED_FAST;
            TargetA = PWM_Limit(Speed_Middle_Fast + PWM_Limit(bias, 30.0f, -30.0f), SPEED_FAST_MAX, SPEED_MIN);
            TargetB = PWM_Limit(Speed_Middle_Fast - PWM_Limit(bias, 30.0f, -30.0f), SPEED_FAST_MAX, SPEED_MIN);
        }
        else
        {
            /* 弧线段：慢速保循迹 */
            Speed_Middle_Fast = SPEED_SLOW;
            TargetA = PWM_Limit(Speed_Middle_Fast + PWM_Limit(bias, 10.0f, -10.0f), SPEED_SLOW_MAX, SPEED_MIN);
            TargetB = PWM_Limit(Speed_Middle_Fast - PWM_Limit(bias, 10.0f, -10.0f), SPEED_SLOW_MAX, SPEED_MIN);
        }
    }
    else
    {
        /* 未知模式，停车 */
        Set_Pwm(0, 0);
        return;
    }

    /* 执行电机控制（速度环 PID） */
    Motor_Left  = (int)PWM_Limit(PID_A((float)EncoderA_VEL, TargetA), (float)PWM_LIMIT_MAX, (float)-PWM_LIMIT_MAX);
    Motor_Right = (int)PWM_Limit(PID_B((float)EncoderB_VEL, TargetB), (float)PWM_LIMIT_MAX, (float)-PWM_LIMIT_MAX);
    Set_Pwm(Motor_Left, Motor_Right);
}

/* ===========================================================
 *  记录模式1启动时间
 *  由 main() 在启动模式1时调用
 * =========================================================== */
void Control_Mode1_Start(void)
{
    get_clock_ms(&mode1_start_ms);
}

/* ===========================================================
 *  陀螺仪角度 PID（增量式 + 角度归一化 + 输出限幅）
 *  now   : 当前角度差（wit_data.yaw - Yaw，无需预归一化）
 *  target: 目标角度（°）
 *  GYRO_Control 内部自动对 (target - now) 做最短路径归一化
 *  返回  : 偏差输出（±30 限幅）
 * =========================================================== */
float GYRO_Control(float now, float target)
{
    /* 计算归一化误差（保证在 ±180° 内，消除 yaw 跳变影响） */
    Bias_ang = Angle_Normalize(target - now);

    /* 增量式 PID，先累加 */
    Pwm_ang += GYRO_Kp * (Bias_ang - Last_bias_ang)
             + GYRO_Ki * Bias_ang
             + GYRO_Kd * (Bias_ang - 2.0f * Last_bias_ang + Last2_bias_ang);

    /* 输出限幅（与调用处 PWM_Limit(bias, 30, -30) 一致） */
    // if (Pwm_ang > 30.0f)  Pwm_ang = 30.0f;
    // if (Pwm_ang < -30.0f) Pwm_ang = -30.0f;

    Last2_bias_ang = Last_bias_ang;
    Last_bias_ang  = Bias_ang;
    return Pwm_ang;
}

/* ===========================================================
 *  重置陀螺仪 PID 所有累积状态
 *  模式切换 / 重新启动时调用，防止旧 PID 累积值干扰
 * =========================================================== */
void GYRO_Control_Reset(void)
{
    Bias_ang            = 0.0f;
    Last_bias_ang       = 0.0f;
    Last2_bias_ang      = 0.0f;
    Pwm_ang             = 0.0f;
    cross_ab_last_flag  = -1;
    cross_cd_last_flag  = -1;
}

/* ===========================================================
 *  跨圈重置 AB/CD 段计时标志
 *  每圈进入 AB/CD 段前调用，使边缘检测能重新触发
 *  不重置 PID 累积量（陀螺仪/速度环保持连续）
 * =========================================================== */
void Control_Lap_Reset(void)
{
    cross_ab_last_flag = -1;
    cross_cd_last_flag = -1;
}

/* ===========================================================
 *  弯道 PID（增量式）
 * =========================================================== */
float PID_Turn(float Pos, float Target)
{
    Bias_Turn = Target - Pos;
    Pwm_Turn += TURN_Kp * (Bias_Turn - Last_bias_Turn)
              + TURN_Ki * Bias_Turn
              + TURN_Kd * (Bias_Turn - 2.0f * Last_bias_Turn + Last2_bias_Turn);

    /* 输出限幅，防止积分饱和 */
    if (Pwm_Turn > 30.0f)  Pwm_Turn = 30.0f;
    if (Pwm_Turn < -30.0f) Pwm_Turn = -30.0f;

    Last2_bias_Turn = Last_bias_Turn;
    Last_bias_Turn  = Bias_Turn;
    return Pwm_Turn;
}

/* ===========================================================
 *  PWM 设置
 *  Left/Right > 0 正转，< 0 反转
 * =========================================================== */
void Set_Pwm(int Left, int Right)
{
    if (Left < 0)
    {
        AIN1_High;
        AIN2_Low;
    }
    else
    {
        AIN1_Low;
        AIN2_High;
    }
    DL_Timer_setCaptureCompareValue(PWM_0_INST, myabs(Left), DL_TIMER_CC_0_INDEX);

    if (Right < 0)
    {
        BIN1_High;
        BIN2_Low;
    }
    else
    {
        BIN1_Low;
        BIN2_High;
    }
    DL_Timer_setCaptureCompareValue(PWM_0_INST, myabs(Right), DL_TIMER_CC_1_INDEX);
}


/* ===========================================================
 *  左轮速度 PID（增量式）
 * =========================================================== */
float PID_A(float Encoder, float Target)
{
    Bias_A = Target - Encoder;
    Pwm_A += SPD_Kp * (Bias_A - Last_bias_A)
           + SPD_Ki * Bias_A
           + SPD_Kd * (Bias_A - 2.0f * Last_bias_A + Last2_bias_A);

    /* 输出限幅，防止积分饱和 */
    if (Pwm_A > (float)PWM_LIMIT_MAX)  Pwm_A = (float)PWM_LIMIT_MAX;
    if (Pwm_A < -(float)PWM_LIMIT_MAX) Pwm_A = -(float)PWM_LIMIT_MAX;

    Last2_bias_A = Last_bias_A;
    Last_bias_A  = Bias_A;
    return Pwm_A;
}

/* ===========================================================
 *  右轮速度 PID（增量式）
 * =========================================================== */
float PID_B(float Encoder, float Target)
{
    Bias_B = Target - Encoder;
    Pwm_B += SPD_Kp * (Bias_B - Last_bias_B)
           + SPD_Ki * Bias_B
           + SPD_Kd * (Bias_B - 2.0f * Last_bias_B + Last2_bias_B);

    /* 输出限幅，防止积分饱和 */
    if (Pwm_B > (float)PWM_LIMIT_MAX)  Pwm_B = (float)PWM_LIMIT_MAX;
    if (Pwm_B < -(float)PWM_LIMIT_MAX) Pwm_B = -(float)PWM_LIMIT_MAX;

    Last2_bias_B = Last_bias_B;
    Last_bias_B  = Bias_B;
    return Pwm_B;
}


/* ===========================================================
 *  限幅函数
 * =========================================================== */
float PWM_Limit(float IN, float max, float min)
{
    float OUT = IN;
    if (OUT > max)  OUT = max;
    if (OUT < min)  OUT = min;
    return OUT;
}
