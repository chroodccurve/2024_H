/*
 * wit.h  —  JY901B (WIT) 陀螺仪驱动头文件  (RX 中断版)
 *
 * 与 DMA 版本的关键区别:
 *   - 放弃 DMA + RX 超时中断组合
 *   - 改用每字节 RX 中断 + 软件拼包（与 UART_BT 一致的模式）
 *   - 不依赖 main.syscfg 中的 DMA 配置
 *
 * ‼ SysConfig 必须修改（修改后需重新生成配置）:
 *   UART_WIT 模块:
 *     1. Enabled Interrupts:  取消 RX_TIMEOUT_ERROR, 勾选 RX
 *     2. Configure DMA RX Trigger:  取消勾选
 *     3. DMA_CHANNEL_RX 子模块:  删除
 *     4. 其余不变 (115200 / RX only / PA1 / FIFO 使能)
 */

#ifndef __WIT_H
#define __WIT_H

#include "ti_msp_dl_config.h"

/* ── JY901B 数据结构体 ─────────────────────────────────────────────────── */
typedef struct {
    float   pitch;        /* 俯仰角 (°)                             */
    float   roll;         /* 横滚角 (°)                             */
    float   yaw;          /* 偏航角 (°)                             */
    float   temperature;  /* 温度   (°C)                            */
    int16_t ax;           /* X 轴加速度 (mg,  量程 ±16g 假设)       */
    int16_t ay;           /* Y 轴加速度 (mg)                        */
    int16_t az;           /* Z 轴加速度 (mg)                        */
    int16_t gx;           /* X 轴角速度 (°/s, 量程 ±2000°/s 假设)   */
    int16_t gy;           /* Y 轴角速度 (°/s)                       */
    int16_t gz;           /* Z 轴角速度 (°/s)                       */
    int16_t version;      /* 版本号                                 */
} WIT_Data_t;

extern WIT_Data_t wit_data;

/* ── 公开接口 ──────────────────────────────────────────────────────────── */

/* 初始化（仅使能 NVIC 中断，硬件由 SysConfig 生成的 SYSCFG_DL_UART_WIT_init 完成） */
void WIT_Init(void);

#endif /* __WIT_H */
