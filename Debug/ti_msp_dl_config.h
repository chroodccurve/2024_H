/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)



#define CPUCLK_FREQ                                                     80000000
/* Defines for SYSPLL_ERR_01 Workaround */
/* Represent 1.000 as 1000 */
#define FLOAT_TO_INT_SCALE                                               (1000U)
#define FCC_EXPECTED_RATIO                                                  2500
#define FCC_UPPER_BOUND                       (FCC_EXPECTED_RATIO * (1 + 0.003))
#define FCC_LOWER_BOUND                       (FCC_EXPECTED_RATIO * (1 - 0.003))

bool SYSCFG_DL_SYSCTL_SYSPLL_init(void);


/* Defines for PWM_0 */
#define PWM_0_INST                                                         TIMG6
#define PWM_0_INST_IRQHandler                                   TIMG6_IRQHandler
#define PWM_0_INST_INT_IRQN                                     (TIMG6_INT_IRQn)
#define PWM_0_INST_CLK_FREQ                                             80000000
/* GPIO defines for channel 0 */
#define GPIO_PWM_0_C0_PORT                                                 GPIOB
#define GPIO_PWM_0_C0_PIN                                          DL_GPIO_PIN_2
#define GPIO_PWM_0_C0_IOMUX                                      (IOMUX_PINCM15)
#define GPIO_PWM_0_C0_IOMUX_FUNC                     IOMUX_PINCM15_PF_TIMG6_CCP0
#define GPIO_PWM_0_C0_IDX                                    DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_PWM_0_C1_PORT                                                 GPIOB
#define GPIO_PWM_0_C1_PIN                                          DL_GPIO_PIN_3
#define GPIO_PWM_0_C1_IOMUX                                      (IOMUX_PINCM16)
#define GPIO_PWM_0_C1_IOMUX_FUNC                     IOMUX_PINCM16_PF_TIMG6_CCP1
#define GPIO_PWM_0_C1_IDX                                    DL_TIMER_CC_1_INDEX



/* Defines for TIMER_Encoder_Read */
#define TIMER_Encoder_Read_INST                                          (TIMG0)
#define TIMER_Encoder_Read_INST_IRQHandler                        TIMG0_IRQHandler
#define TIMER_Encoder_Read_INST_INT_IRQN                        (TIMG0_INT_IRQn)
#define TIMER_Encoder_Read_INST_LOAD_VALUE                                 (3999U)
/* Defines for TIMER_0 */
#define TIMER_0_INST                                                     (TIMA0)
#define TIMER_0_INST_IRQHandler                                 TIMA0_IRQHandler
#define TIMER_0_INST_INT_IRQN                                   (TIMA0_INT_IRQn)
#define TIMER_0_INST_LOAD_VALUE                                          (9999U)



/* Defines for UART_BT */
#define UART_BT_INST                                                       UART1
#define UART_BT_INST_FREQUENCY                                          40000000
#define UART_BT_INST_IRQHandler                                 UART1_IRQHandler
#define UART_BT_INST_INT_IRQN                                     UART1_INT_IRQn
#define GPIO_UART_BT_RX_PORT                                               GPIOB
#define GPIO_UART_BT_TX_PORT                                               GPIOB
#define GPIO_UART_BT_RX_PIN                                        DL_GPIO_PIN_7
#define GPIO_UART_BT_TX_PIN                                        DL_GPIO_PIN_6
#define GPIO_UART_BT_IOMUX_RX                                    (IOMUX_PINCM24)
#define GPIO_UART_BT_IOMUX_TX                                    (IOMUX_PINCM23)
#define GPIO_UART_BT_IOMUX_RX_FUNC                     IOMUX_PINCM24_PF_UART1_RX
#define GPIO_UART_BT_IOMUX_TX_FUNC                     IOMUX_PINCM23_PF_UART1_TX
#define UART_BT_BAUD_RATE                                                 (9600)
#define UART_BT_IBRD_40_MHZ_9600_BAUD                                      (260)
#define UART_BT_FBRD_40_MHZ_9600_BAUD                                       (27)
/* Defines for UART_WIT */
#define UART_WIT_INST                                                      UART0
#define UART_WIT_INST_FREQUENCY                                         40000000
#define UART_WIT_INST_IRQHandler                                UART0_IRQHandler
#define UART_WIT_INST_INT_IRQN                                    UART0_INT_IRQn
#define GPIO_UART_WIT_RX_PORT                                              GPIOA
#define GPIO_UART_WIT_RX_PIN                                       DL_GPIO_PIN_1
#define GPIO_UART_WIT_IOMUX_RX                                    (IOMUX_PINCM2)
#define GPIO_UART_WIT_IOMUX_RX_FUNC                     IOMUX_PINCM2_PF_UART0_RX
#define UART_WIT_BAUD_RATE                                              (115200)
#define UART_WIT_IBRD_40_MHZ_115200_BAUD                                    (21)
#define UART_WIT_FBRD_40_MHZ_115200_BAUD                                    (45)





/* Port definition for Pin Group DIR */
#define DIR_PORT                                                         (GPIOA)

/* Defines for AIN1: GPIOA.13 with pinCMx 35 on package pin 6 */
#define DIR_AIN1_PIN                                            (DL_GPIO_PIN_13)
#define DIR_AIN1_IOMUX                                           (IOMUX_PINCM35)
/* Defines for AIN2: GPIOA.14 with pinCMx 36 on package pin 7 */
#define DIR_AIN2_PIN                                            (DL_GPIO_PIN_14)
#define DIR_AIN2_IOMUX                                           (IOMUX_PINCM36)
/* Defines for BIN1: GPIOA.17 with pinCMx 39 on package pin 10 */
#define DIR_BIN1_PIN                                            (DL_GPIO_PIN_17)
#define DIR_BIN1_IOMUX                                           (IOMUX_PINCM39)
/* Defines for BIN2: GPIOA.16 with pinCMx 38 on package pin 9 */
#define DIR_BIN2_PIN                                            (DL_GPIO_PIN_16)
#define DIR_BIN2_IOMUX                                           (IOMUX_PINCM38)
/* Port definition for Pin Group GPIO_EncoderA */
#define GPIO_EncoderA_PORT                                               (GPIOA)

/* Defines for PIN_0: GPIOA.25 with pinCMx 55 on package pin 26 */
// pins affected by this interrupt request:["PIN_0","PIN_1"]
#define GPIO_EncoderA_INT_IRQN                                  (GPIOA_INT_IRQn)
#define GPIO_EncoderA_INT_IIDX                  (DL_INTERRUPT_GROUP1_IIDX_GPIOA)
#define GPIO_EncoderA_PIN_0_IIDX                            (DL_GPIO_IIDX_DIO25)
#define GPIO_EncoderA_PIN_0_PIN                                 (DL_GPIO_PIN_25)
#define GPIO_EncoderA_PIN_0_IOMUX                                (IOMUX_PINCM55)
/* Defines for PIN_1: GPIOA.26 with pinCMx 59 on package pin 30 */
#define GPIO_EncoderA_PIN_1_IIDX                            (DL_GPIO_IIDX_DIO26)
#define GPIO_EncoderA_PIN_1_PIN                                 (DL_GPIO_PIN_26)
#define GPIO_EncoderA_PIN_1_IOMUX                                (IOMUX_PINCM59)
/* Port definition for Pin Group GPIO_EncoderB */
#define GPIO_EncoderB_PORT                                               (GPIOB)

/* Defines for PIN_2: GPIOB.20 with pinCMx 48 on package pin 19 */
// pins affected by this interrupt request:["PIN_2","PIN_3"]
#define GPIO_EncoderB_INT_IRQN                                  (GPIOB_INT_IRQn)
#define GPIO_EncoderB_INT_IIDX                  (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define GPIO_EncoderB_PIN_2_IIDX                            (DL_GPIO_IIDX_DIO20)
#define GPIO_EncoderB_PIN_2_PIN                                 (DL_GPIO_PIN_20)
#define GPIO_EncoderB_PIN_2_IOMUX                                (IOMUX_PINCM48)
/* Defines for PIN_3: GPIOB.24 with pinCMx 52 on package pin 23 */
#define GPIO_EncoderB_PIN_3_IIDX                            (DL_GPIO_IIDX_DIO24)
#define GPIO_EncoderB_PIN_3_PIN                                 (DL_GPIO_PIN_24)
#define GPIO_EncoderB_PIN_3_IOMUX                                (IOMUX_PINCM52)
/* Port definition for Pin Group Sensor */
#define Sensor_PORT                                                      (GPIOA)

/* Defines for Out: GPIOA.22 with pinCMx 47 on package pin 18 */
#define Sensor_Out_PIN                                          (DL_GPIO_PIN_22)
#define Sensor_Out_IOMUX                                         (IOMUX_PINCM47)
/* Defines for AD0: GPIOA.24 with pinCMx 54 on package pin 25 */
#define Sensor_AD0_PIN                                          (DL_GPIO_PIN_24)
#define Sensor_AD0_IOMUX                                         (IOMUX_PINCM54)
/* Defines for AD1: GPIOA.27 with pinCMx 60 on package pin 31 */
#define Sensor_AD1_PIN                                          (DL_GPIO_PIN_27)
#define Sensor_AD1_IOMUX                                         (IOMUX_PINCM60)
/* Defines for AD2: GPIOA.9 with pinCMx 20 on package pin 55 */
#define Sensor_AD2_PIN                                           (DL_GPIO_PIN_9)
#define Sensor_AD2_IOMUX                                         (IOMUX_PINCM20)
/* Port definition for Pin Group KEY */
#define KEY_PORT                                                         (GPIOB)

/* Defines for S2: GPIOB.8 with pinCMx 25 on package pin 60 */
#define KEY_S2_PIN                                               (DL_GPIO_PIN_8)
#define KEY_S2_IOMUX                                             (IOMUX_PINCM25)
/* Defines for EN: GPIOB.16 with pinCMx 33 on package pin 4 */
#define KEY_EN_PIN                                              (DL_GPIO_PIN_16)
#define KEY_EN_IOMUX                                             (IOMUX_PINCM33)
/* Defines for PIN_LED: GPIOB.9 with pinCMx 26 on package pin 61 */
#define LED_PIN_LED_PORT                                                 (GPIOB)
#define LED_PIN_LED_PIN                                          (DL_GPIO_PIN_9)
#define LED_PIN_LED_IOMUX                                        (IOMUX_PINCM26)
/* Defines for PIN_Buzzer: GPIOA.12 with pinCMx 34 on package pin 5 */
#define LED_PIN_Buzzer_PORT                                              (GPIOA)
#define LED_PIN_Buzzer_PIN                                      (DL_GPIO_PIN_12)
#define LED_PIN_Buzzer_IOMUX                                     (IOMUX_PINCM34)
/* Defines for PIN_OLED_SCL: GPIOA.28 with pinCMx 3 on package pin 35 */
#define GPIO_OLED_PIN_OLED_SCL_PORT                                      (GPIOA)
#define GPIO_OLED_PIN_OLED_SCL_PIN                              (DL_GPIO_PIN_28)
#define GPIO_OLED_PIN_OLED_SCL_IOMUX                              (IOMUX_PINCM3)
/* Defines for PIN_OLED_SDA: GPIOA.31 with pinCMx 6 on package pin 39 */
#define GPIO_OLED_PIN_OLED_SDA_PORT                                      (GPIOA)
#define GPIO_OLED_PIN_OLED_SDA_PIN                              (DL_GPIO_PIN_31)
#define GPIO_OLED_PIN_OLED_SDA_IOMUX                              (IOMUX_PINCM6)
/* Defines for PIN_OLED_RES: GPIOB.14 with pinCMx 31 on package pin 2 */
#define GPIO_OLED_PIN_OLED_RES_PORT                                      (GPIOB)
#define GPIO_OLED_PIN_OLED_RES_PIN                              (DL_GPIO_PIN_14)
#define GPIO_OLED_PIN_OLED_RES_IOMUX                             (IOMUX_PINCM31)
/* Defines for PIN_OLED_DC: GPIOB.15 with pinCMx 32 on package pin 3 */
#define GPIO_OLED_PIN_OLED_DC_PORT                                       (GPIOB)
#define GPIO_OLED_PIN_OLED_DC_PIN                               (DL_GPIO_PIN_15)
#define GPIO_OLED_PIN_OLED_DC_IOMUX                              (IOMUX_PINCM32)




/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);

bool SYSCFG_DL_SYSCTL_SYSPLL_init(void);
void SYSCFG_DL_PWM_0_init(void);
void SYSCFG_DL_TIMER_Encoder_Read_init(void);
void SYSCFG_DL_TIMER_0_init(void);
void SYSCFG_DL_UART_BT_init(void);
void SYSCFG_DL_UART_WIT_init(void);

void SYSCFG_DL_SYSTICK_init(void);

bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
