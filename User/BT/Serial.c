#include "Serial.h"


char Serial_RxPacket[100];
uint8_t Serial_RxFlag;


/*
    *串口初始化：仅开启接收中断，底层硬件配置完全复用Sysconfig图形化配置
 */
void Serial_Init(void)
{
    DL_UART_enableInterrupt(UART1, DL_UART_INTERRUPT_RX);

    NVIC_EnableIRQ(UART_BT_INST_INT_IRQN);
}


/*
    * 串口发送单字节
    * Byte 要发送的字节
 */
void Serial_SendByte(uint8_t Byte)
{
    DL_UART_transmitDataBlocking(UART1, Byte);
}


/*
    * 发送数组
 */
void Serial_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)
	{
		Serial_SendByte(Array[i]);
	}
}


/*
    *  发送字符串
 */
void Serial_SendString(char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i ++)
	{
		Serial_SendByte(String[i]);
	}
}


/*
    * 整数幂函数，发送数字专用
 */
uint32_t Serial_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;
	while (Y --)
	{
		Result *= X;
	}
	return Result;
}


/*
    * 发送指定位数十进制数字
 */
void Serial_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)
	{
		Serial_SendByte(Number / Serial_Pow(10, Length - i - 1) % 10 + '0');
	}
}


/**
 * @brief  格式化串口打印，纯软件实现，**一行代码都没改，完全沿用你原版**
 */
void Serial_Printf(char *format, ...)
{
	char String[100];
	va_list arg;
	va_start(arg, format);
	vsprintf(String, format, arg);
	va_end(arg);
	Serial_SendString(String);
}



void UART_BT_INST_IRQHandler(void)
{
    static uint8_t RxState = 0;
    static uint8_t pRxPacket = 0;
    
    switch (DL_UART_Main_getPendingInterrupt(UART_BT_INST)) {
        case DL_UART_IIDX_RX:
        {
            // 读取接收数据（非阻塞方式）
            uint8_t RxData = DL_UART_Main_receiveData(UART_BT_INST);
            
            if (RxState == 0)
            {
                if (RxData == '[' && Serial_RxFlag == 0)
                {
                    RxState = 1;
                    pRxPacket = 0;
                }
            }
            else if (RxState == 1)
            {
                if (RxData == ']')
                {
                    RxState = 0;
                    Serial_RxPacket[pRxPacket] = '\0';
                    Serial_RxFlag = 1;
                }
                else
                {
                    // 防止缓冲区溢出
                    if (pRxPacket < RX_PACKET_SIZE - 1)
                    {
                        Serial_RxPacket[pRxPacket] = RxData;
                        pRxPacket++;
                    }
                    else
                    {
                        // 缓冲区溢出，重置状态
                        RxState = 0;
                        pRxPacket = 0;
                    }
                }
            }
            
            DL_UART_clearInterruptStatus(UART_BT_INST, DL_UART_INTERRUPT_RX);
            break;
        }
        default:
            break;
    }
}