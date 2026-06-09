/*
 * wit.c  —  JY901B (WIT) 陀螺仪驱动实现  (RX 中断版)
 *
 * 相对于 DMA 版本的关键改进:
 *   a) 放弃 DMA + RX 超时中断的组合（FIFO 永远被 DMA 搬空导致超时无法触发）
 *   b) 改用每字节 RX 中断 + 软件拼包（与 UART_BT 一致的模式）
 *   c) 11 字节滑动窗口拼包，自动从数据流中锁定 0x55 帧头
 *   d) 校验和不通过的包静默丢弃，自动重新同步
 *
 * 硬件初始化由 SysConfig 生成的 SYSCFG_DL_UART_WIT_init() 完成，
 * WIT_Init() 仅负责使能 NVIC 中断。
 *
 * ‼ 前提: main.syscfg 中 UART_WIT 的 Enabled Interrupts 必须改为 "RX"
 *    （不能是 RX_TIMEOUT_ERROR, 也不能配置 DMA）
 */

#include "wit.h"

/* ── 全局变量 ──────────────────────────────────────────────────────────── */

WIT_Data_t wit_data;

/* ── 软件接收缓冲区（拼包用）───────────────────────────────────────────── */

static uint8_t  wit_rx_buf[11];     /* 单包缓冲区: 0x55 + type + 8 data + checksum */
static uint8_t  wit_rx_index = 0;   /* 当前已收集字节数 (0 = 等待 0x55 帧头)       */

/* ── 内部: 解析一包 JY901B 数据 (11 字节) ────────────────────────────── */

/**
 * @brief  解析一包 JY901B 数据
 * @param  pkt  指向包首字节 (应为 0x55) 的指针
 *
 * 校验和: 前 10 字节累加值的低 8 位 == 第 11 字节
 *
 * 单位换算 (假设默认量程):
 *   加速度: mg = raw × 1000 / 2048   (±16g → 16000 mg  满量程)
 *   角速度: °/s = raw × 1000 / 16384 (±2000°/s → 2000  满量程)
 *   角度:   °  = raw × 180.0 / 32768 (±180°  → 180.0   满量程)
 */
static void WIT_ParsePacket(const uint8_t *pkt)
{
    uint8_t type  = pkt[1];
    uint8_t check = 0;
    int16_t raw;

    /* 校验和 */
    for (int i = 0; i < 10; i++) check += pkt[i];
    if (check != pkt[10]) return;

    switch (type) {

    case 0x51:  /* ── 加速度 (mg) + 温度 (°C) ─────────── */
        raw = (int16_t)((pkt[3] << 8) | pkt[2]);
        wit_data.ax = (int16_t)((int32_t)raw * 1000 / 2048);

        raw = (int16_t)((pkt[5] << 8) | pkt[4]);
        wit_data.ay = (int16_t)((int32_t)raw * 1000 / 2048);

        raw = (int16_t)((pkt[7] << 8) | pkt[6]);
        wit_data.az = (int16_t)((int32_t)raw * 1000 / 2048);

        raw = (int16_t)((pkt[9] << 8) | pkt[8]);
        wit_data.temperature = raw / 100.0f;
        break;

    case 0x52:  /* ── 角速度 (°/s) ────────────────────── */
        raw = (int16_t)((pkt[3] << 8) | pkt[2]);
        wit_data.gx = (int16_t)((int32_t)raw * 1000 / 16384);

        raw = (int16_t)((pkt[5] << 8) | pkt[4]);
        wit_data.gy = (int16_t)((int32_t)raw * 1000 / 16384);

        raw = (int16_t)((pkt[7] << 8) | pkt[6]);
        wit_data.gz = (int16_t)((int32_t)raw * 1000 / 16384);
        break;

    case 0x53:  /* ── 角度 (°) + 版本号 ───────────────── */
        raw = (int16_t)((pkt[3] << 8) | pkt[2]);
        wit_data.roll = raw * (180.0f / 32768.0f);

        raw = (int16_t)((pkt[5] << 8) | pkt[4]);
        wit_data.pitch = raw * (180.0f / 32768.0f);

        raw = (int16_t)((pkt[7] << 8) | pkt[6]);
        wit_data.yaw = raw * (180.0f / 32768.0f);

        wit_data.version = (int16_t)((pkt[9] << 8) | pkt[8]);
        break;

    default:
        break;
    }
}

/* ── 公开: 初始化 ────────────────────────────────────────────────────── */

/**
 * @brief  初始化 WIT 驱动
 *
 * 硬件初始化 (UART 时钟/引脚/波特率/中断) 由 SysConfig 生成的
 * SYSCFG_DL_UART_WIT_init() 在 SYSCFG_DL_init() 中完成。
 * 此函数仅使能 NVIC 中断线。
 */
void WIT_Init(void)
{
    wit_rx_index = 0;
    NVIC_EnableIRQ(UART_WIT_INST_INT_IRQN);
}

/* ── 公开: RX 中断处理 ───────────────────────────────────────────────── */

/**
 * @brief  UART RX 中断处理
 *
 * 一次性清空 FIFO 中所有字节，逐个送入拼包状态机:
 *   - 索引 0:  等待 0x55 帧头，非 0x55 字节丢弃（不推进索引）
 *   - 索引 1~10: 逐字节收集
 *   - 索引到达 11: 调用 WIT_ParsePacket 解析，校验和不通过则静默丢弃
 *   - 每次解析后重置索引到 0，等待下一个 0x55
 *
 * 同步恢复:
 *   如果在包中间意外收到 0x55（数据字节恰好是 0x55），
 *   该包校验和必然失败，下一轮从该 0x55 开始重新拼包。
 */
void UART_WIT_INST_IRQHandler(void)
{
    switch (DL_UART_Main_getPendingInterrupt(UART_WIT_INST))
    {
        case DL_UART_IIDX_RX:
        {
            /* 一次性读取 FIFO 中所有可用字节（防止 FIFO 积压丢数据） */
            while (DL_UART_isRXFIFOEmpty(UART_WIT_INST) == false)
            {
                uint8_t byte = DL_UART_Main_receiveData(UART_WIT_INST);

                /* ── 拼包状态机 ── */
                wit_rx_buf[wit_rx_index] = byte;

                if (wit_rx_index == 0 && byte != 0x55)
                {
                    /* 非帧头，保持索引 0，等待下一个字节 */
                }
                else
                {
                    wit_rx_index++;
                }

                /* 收满 11 字节 → 解析 */
                if (wit_rx_index >= 11)
                {
                    WIT_ParsePacket(wit_rx_buf);
                    wit_rx_index = 0;
                }
            }

            DL_UART_clearInterruptStatus(UART_WIT_INST, DL_UART_INTERRUPT_RX);
            break;
        }

        default:
            break;
    }
}
