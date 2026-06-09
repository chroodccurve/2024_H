#include "Sensor.h"
#include "sys.h"
#include "Control.h"

/* ========== 消抖计数阈值 ========== */
#define BLACK_CNT_A2B    1    // 题目1：A→B 黑线持续次数
#define BLACK_CNT_LAP    1    // 题目2：各段黑线持续次数
#define WHITE_CNT_LAP    250   // 题目2：白线持续次数（跨弧线用）
#define WHITE_CNT_LAP2   250   // 题目2：DA段终点白线持续次数

#define BLACK_CNT_CROSS  1    // 题目3/4：黑线持续次数
#define WHITE_CNT_CROSS  400   // 题目3/4：白线持续次数

/* ========== 全局变量 ========== */
float pos = 0.0, last_pos = 4.0;

extern volatile int flag;                                   //flag状态位：0-暂停；1-AB；2-BC；3-CD；4-DA；
extern volatile bool flag_LED;
extern volatile int mode;                                   //mode状态位：0-暂停；

volatile int g_lap_count    = 0;                            // 当前已完成圈数
volatile int g_target_laps  = 0;                            // 目标圈数
volatile int g_seg_pass_flag = 0;                           // 段通过标志（非0时声光提示）

/* 静态计数器，每段内消抖 */
static int cnt_black = 0;
static int cnt_white = 0;


/* ===========================================================
 *  Follow_Route — 路径控制总入口
 *  在每个主循环中由 main() 调用
 * =========================================================== */
int Follow_Route(void)
{
    /* ---------- 题目1：A→B 直行停车 ---------- */
    if (mode == MODE_A2B)
    {
        if (flag == SEG_AB)
        {
            /* 检测到黑线 = 到达 B 点 */
            if (P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8)
            {
                cnt_black++;
                if (cnt_black > BLACK_CNT_A2B)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    flag          = SEG_STOP;
                    cnt_black     = 0;
                }
            }
            else
            {
                cnt_black = 0;
            }
        }
    }

    /* ---------- 题目2：正向1圈 A→B→C→D→A ---------- */
    else if (mode == MODE_LAP_1)
    {
        /* B点判定：从A出发，直行到B（检测黑线） */
        if (flag == SEG_AB)
        {
            if (P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8)
            {
                cnt_black++;
                if (cnt_black > BLACK_CNT_LAP)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    flag          = SEG_BC;
                    cnt_black     = 0;
                }
            }
            else cnt_black = 0;
        }
        /* C点判定：沿弧线到C（检测到白线 = 弧线结束进入直道） */
        else if (flag == SEG_BC)
        {
            if (!(P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8))
            {
                cnt_white++;
                if (cnt_white > WHITE_CNT_LAP)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    flag          = SEG_CD;
                    cnt_white     = 0;
                }
            }
            else cnt_white = 0;
        }
        /* D点判定：直行到D（检测黑线 = 弧线入口） */
        else if (flag == SEG_CD)
        {
            if (P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8)
            {
                cnt_black++;
                if (cnt_black > BLACK_CNT_LAP)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    flag          = SEG_DA;
                    cnt_black     = 0;
                }
            }
            else cnt_black = 0;
        }
        /* A点判定：沿弧线回A（检测白线 = 回到起点，一圈完成） */
        else if (flag == SEG_DA)
        {
            if (!(P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8))
            {
                cnt_white++;
                if (cnt_white > WHITE_CNT_LAP2)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    g_lap_count++;           // 圈数+1
                    flag          = SEG_STOP; // 一圈完成，停车
                    cnt_white     = 0;
                }
            }
            else cnt_white = 0;
        }
    }

    /* ---------- 题目3：交叉1圈 A→C→B→D→A ---------- */
    else if (mode == MODE_CROSS)
    {
        if (flag == SEG_AB)
        {
            /* 检测黑线 = 到达 C 点（绕过B点） */
            if (P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8)
            {
                cnt_black++;
                if (cnt_black > BLACK_CNT_CROSS)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    flag          = SEG_BC;
                    cnt_black     = 0;
                }
            }
            else cnt_black = 0;
        }
        /* B点判定：弧线到B（白线 = 弧结束） */
        else if (flag == SEG_BC)
        {
            if (!(P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8))
            {
                cnt_white++;
                if (cnt_white > WHITE_CNT_CROSS)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    flag          = SEG_CD;
                    cnt_white     = 0;
                }
            }
            else cnt_white = 0;
        }
        /* D点判定：从B直行到D（检测黑线 = 到D） */
        else if (flag == SEG_CD)
        {
            if (P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8)
            {
                cnt_black++;
                if (cnt_black > BLACK_CNT_CROSS)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    flag          = SEG_DA;
                    cnt_black     = 0;
                }
            }
            else cnt_black = 0;
        }
        /* A点判定：弧线回A（白线 = 回到起点） */
        else if (flag == SEG_DA)
        {
            if (!(P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8))
            {
                cnt_white++;
                if (cnt_white > WHITE_CNT_CROSS)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    g_lap_count++;
                    flag          = SEG_STOP; // 一圈完成
                    cnt_white     = 0;
                }
            }
            else cnt_white = 0;
        }
    }

    /* ---------- 题目4：交叉路径4圈 ---------- */
    else if (mode == MODE_4LAP)
    {
        if (flag == SEG_AB)
        {
            if (P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8)
            {
                cnt_black++;
                if (cnt_black > BLACK_CNT_CROSS)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    flag          = SEG_BC;
                    cnt_black     = 0;
                }
            }
            else cnt_black = 0;
        }
        else if (flag == SEG_BC)
        {
            if (!(P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8))
            {
                cnt_white++;
                if (cnt_white > WHITE_CNT_CROSS)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    flag          = SEG_CD;
                    cnt_white     = 0;
                }
            }
            else cnt_white = 0;
        }
        else if (flag == SEG_CD)
        {
            if (P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8)
            {
                cnt_black++;
                if (cnt_black > BLACK_CNT_CROSS)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    flag          = SEG_DA;
                    cnt_black     = 0;
                }
            }
            else cnt_black = 0;
        }
        else if (flag == SEG_DA)
        {
            if (!(P1 || P2 || P3 || P4 || P5 || P6 || P7 || P8))
            {
                cnt_white++;
                if (cnt_white > WHITE_CNT_CROSS)
                {
                    flag_LED      = 1;
                    g_seg_pass_flag = 1;
                    g_lap_count++;          // 完成一圈

                    /* 判断是否达到目标圈数 */
                    if (g_lap_count >= g_target_laps)
                    {
                        flag = SEG_STOP;    // 全部完成，停车
                    }
                    else
                    {
                        Control_Lap_Reset(); // 重置AB/CD段计时标志，确保下一圈转弯正常触发
                        flag = SEG_AB;      // 继续下一圈
                    }
                    cnt_white = 0;
                }
            }
            else cnt_white = 0;
        }
    }

    return flag;
}


/* ===========================================================
 *  巡线偏差计算 — 加权重心法
 *  适用于直道上的通用循迹
 *  8个传感器编号 P1~P8，重心位置 0~8
 *  返回偏差值（正=偏左，负=偏右，用于转向修正）
 * =========================================================== */
float GetLinePosition(void)
{
    int l1=0, l2=0, l3=0, l4=0, r4=0, r3=0, r2=0, r1=0, count = 0;

    if (P1) { l1 = 1; count++; } else l1 = 0;
    if (P2) { l2 = 1; count++; } else l2 = 0;
    if (P3) { l3 = 1; count++; } else l3 = 0;
    if (P4) { l4 = 1; count++; } else l4 = 0;
    if (P5) { r4 = 1; count++; } else r4 = 0;
    if (P6) { r3 = 1; count++; } else r3 = 0;
    if (P7) { r2 = 1; count++; } else r2 = 0;
    if (P8) { r1 = 1; count++; } else r1 = 0;

    if (count == 0) count = 1;  // 防除零

    pos = (float)(l1*1 + l2*2 + l3*3 + l4*4 + r4*5 + r3*6 + r2*7 + r1*8) / (float)count;

    if (pos != 0)
    {
        last_pos = pos;
        return pos;
    }
    else
        return last_pos;    // 默认 4（中间）
}


/* ===========================================================
 *  巡线偏差 — 题目2 BC/DA 段顺时针
 *  右侧贴线循迹（黑线在右）
 *  返回 int 偏差值，正=左转，负=右转
 * =========================================================== */
int GetLineBias_BC_DA(void)
{
    int value = 0;
    if (!P1) value -= 9;
    if (!P2) value -= 7;
    if (!P3) value -= 3;
    if (!P4) value -= 1;
    if (!P5) value += 1;
    if (!P6) value += 3;
    if (!P7) value += 7;
    if (!P8) value += 9;
    return value;
}

/* ===========================================================
 *  巡线偏差 — 题目3/4 CD 段逆时针
 *  左侧贴线循迹（黑线在左）
 * =========================================================== */
int GetLineBias_CD_M34(void)
{
    int value = 0;
    if (!P8) value += 9;
    if (!P7) value += 6;
    if (!P6) value += 4;
    if (!P5) value += 2;
    if (!P4) value -= 2;
    if (!P3) value -= 4;
    if (!P2) value -= 6;
    if (!P1) value -= 9;
    return value;
}

/* ===========================================================
 *  巡线偏差 — 题目3/4 DA 段顺时针
 *  右侧贴线循迹（黑线在右），大增益
 * =========================================================== */
int GetLineBias_DA_M34(void)
{
    int value = 0;
    if (!P1) value += 20;
    if (!P2) value += 10;
    if (!P3) value += 8;
    if (!P4) value += 5;
    if (!P5) value -= 5;
    if (!P6) value -= 8;
    if (!P7) value -= 10;
    if (!P8) value -= 20;
    return value;
}


/* ===========================================================
 *  灰度传感器 — 8通道读取
 *  通过 AD0/AD1/AD2 选通，依次读取 OUT 引脚
 * =========================================================== */
static void select_channel(uint8_t channel)
{
    SENSOR_AD0_WRITE((channel >> 0) & 0x01);
    SENSOR_AD1_WRITE((channel >> 1) & 0x01);
    SENSOR_AD2_WRITE((channel >> 2) & 0x01);
}

static uint16_t Read_OUT_value(void)
{
    return SENSOR_OUT_READ();
}

void Sensor_Read_All(uint16_t* sensor_values)
{
    uint8_t i;
    for (i = 0; i < GRAYSCALE_SENSOR_CHANNELS; i++)
    {
        select_channel(i);
        delay_us(50);
        sensor_values[i] = Read_OUT_value();
    }
}