#ifndef __SENSOR_H
#define __SENSOR_H

#include <stdint.h>
#include "ti_msp_dl_config.h"


/* 灰度传感器通道数 */
#define GRAYSCALE_SENSOR_CHANNELS   8

/* 传感器数据数组（外部引用） */
extern uint16_t Sensor_data[GRAYSCALE_SENSOR_CHANNELS];

/* 传感器位定义 */
#define P1          Sensor_data[0]
#define P2          Sensor_data[1]
#define P3          Sensor_data[2]
#define P4          Sensor_data[3]
#define P5          Sensor_data[4]
#define P6          Sensor_data[5]
#define P7          Sensor_data[6]
#define P8          Sensor_data[7]

/* 赛道行驶段状态标志 */
#define SEG_STOP    0   // 停止
#define SEG_AB      1   // A→B 段（直行）
#define SEG_BC      2   // B→C 段（弧线）
#define SEG_CD      3   // C→D 段（直行）
#define SEG_DA      4   // D→A 段（弧线）

/* 运行模式 */
#define MODE_STOP   0   // 暂停
#define MODE_A2B    1   // 题目1：A→B直行停车
#define MODE_LAP_1  2   // 题目2：正向1圈 (A→B→C→D→A)
#define MODE_CROSS  3   // 题目3：交叉1圈 (A→C→B→D→A)
#define MODE_4LAP   4   // 题目4：交叉4圈

/* ========== 路径控制函数 ========== */
int     Follow_Route(void);

/* ========== 灰度传感器读取 ========== */
void    Sensor_Read_All(uint16_t* sensor_values);

/* ========== 巡线偏差计算 ========== */
float   GetLinePosition(void);              // 加权重心法（通用巡线）
int     GetLineBias_BC_DA(void);            // BC/DA段顺时针巡线
int     GetLineBias_CD_M34(void);           // mode3/4 CD段逆时针
int     GetLineBias_DA_M34(void);           // mode3/4 DA段顺时针

/* ========== 圈数计数器（外部供OLED显示） ========== */
extern volatile int g_lap_count;     // 当前已完成圈数
extern volatile int g_target_laps;   // 目标圈数
extern volatile int g_seg_pass_flag; // 段通过标志（供声光提示）


/* ========== 引脚配置接口 ========== */
#define SENSOR_AD0_PORT         Sensor_PORT
#define SENSOR_AD0_PIN          Sensor_AD0_PIN

#define SENSOR_AD1_PORT         Sensor_PORT
#define SENSOR_AD1_PIN          Sensor_AD1_PIN

#define SENSOR_AD2_PORT         Sensor_PORT
#define SENSOR_AD2_PIN          Sensor_AD2_PIN

#define GrayS_OUT_PORT          Sensor_PORT
#define GrayS_OUT_PIN           Sensor_Out_PIN


/* ========== GPIO操作抽象接口 ========== */
#define GrayS_PIN_WRITE(port, pin, state) do { \
    if(state) DL_GPIO_setPins(port, pin); \
    else DL_GPIO_clearPins(port, pin); \
} while(0)

#define SENSOR_AD0_WRITE(state)  GrayS_PIN_WRITE(SENSOR_AD0_PORT, SENSOR_AD0_PIN, state)
#define SENSOR_AD1_WRITE(state)  GrayS_PIN_WRITE(SENSOR_AD1_PORT, SENSOR_AD1_PIN, state)
#define SENSOR_AD2_WRITE(state)  GrayS_PIN_WRITE(SENSOR_AD2_PORT, SENSOR_AD2_PIN, state)

#define SENSOR_OUT_READ()        (!!(DL_GPIO_readPins(GrayS_OUT_PORT, GrayS_OUT_PIN)))

#endif // __GRAYSCALE_SENSOR_H
