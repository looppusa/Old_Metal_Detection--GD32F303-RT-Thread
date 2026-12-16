/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2018-01-02     SummerGift   first version
 * 2019-01-08     SummerGift   clean up the code
 */

#ifndef __DMA_CONFIG_H__
#define __DMA_CONFIG_H__

#include <rtthread.h>

#ifdef __cplusplus
extern "C" {
#endif

/* DMA0 channel0 */
#if defined(BSP_UART0_RX_USING_DMA) && !defined(UART0_RX_DMA_INSTANCE)
#define UART0_DMA_RX_IRQHandler         DMA0_Channel4_IRQHandler
#define UART0_RX_DMA_RCC                RCU_DMA0
#define UART0_RX_DMA_INSTANCE           DMA0
#define UART0_RX_DMA_CH                 DMA_CH4
#define UART0_RX_DMA_IRQ                DMA0_Channel4_IRQn
#endif
/* DMA0 channel1 */
#if defined(BSP_SPI1_RX_USING_DMA) && !defined(SPI1_RX_DMA_INSTANCE)
#define SPI1_DMA_RX_IRQHandler          DMA0_Channel1_IRQHandler
#define SPI1_RX_DMA_RCC                 RCU_DMA0
#define SPI1_RX_DMA_INSTANCE            DMA0
#define SPI1_RX_DMA_CH                  DMA_CH1
#define SPI1_RX_DMA_IRQ                 DMA0_Channel1_IRQn
#elif defined(BSP_UART0_TX_USING_DMA) && !defined(UART0_TX_DMA_INSTANCE)
#define UART0_DMA_TX_IRQHandler         DMA0_Channel3_IRQHandler
#define UART0_TX_DMA_RCC                RCU_DMA0
#define UART0_TX_DMA_INSTANCE           DMA0
#define UART0_TX_DMA_CH                 DMA_CH3
#define UART0_TX_DMA_IRQ                DMA0_Channel3_IRQn
#endif

/* DMA0 channel3 */
#if defined(BSP_SPI1_TX_USING_DMA) && !defined(SPI1_TX_DMA_INSTANCE)
#define SPI1_DMA_TX_IRQHandler          DMA0_Channel3_IRQHandler
#define SPI1_TX_DMA_RCC                 RCC_AHBENR_DMA0EN
#define SPI1_TX_DMA_INSTANCE            DMA0_Channel3
#define SPI1_TX_DMA_IRQ                 DMA0_Channel3_IRQn
#elif defined(BSP_UART3_RX_USING_DMA) && !defined(UART3_RX_DMA_INSTANCE)
#define UART3_DMA_RX_IRQHandler         DMA0_Channel3_IRQHandler
#define UART3_RX_DMA_RCC                RCC_AHBENR_DMA0EN
#define UART3_RX_DMA_INSTANCE           DMA0_Channel3
#define UART3_RX_DMA_IRQ                DMA0_Channel3_IRQn
#endif

/* DMA0 channel4 */
#if defined(BSP_SPI2_RX_USING_DMA) && !defined(SPI2_RX_DMA_INSTANCE)
#define SPI2_DMA_RX_IRQHandler          DMA0_Channel4_IRQHandler
#define SPI2_RX_DMA_RCC                 RCC_AHBENR_DMA0EN
#define SPI2_RX_DMA_INSTANCE            DMA0_Channel4
#define SPI2_RX_DMA_IRQ                 DMA0_Channel4_IRQn
#elif defined(BSP_UART1_TX_USING_DMA) && !defined(UART1_TX_DMA_INSTANCE)
#define UART1_DMA_TX_IRQHandler         DMA0_Channel4_IRQHandler
#define UART1_TX_DMA_RCC                RCC_AHBENR_DMA0EN
#define UART1_TX_DMA_INSTANCE           DMA0_Channel4
#define UART1_TX_DMA_IRQ                DMA0_Channel4_IRQn
#endif

/* DMA0 channel5 */
#if defined(BSP_SPI2_TX_USING_DMA) && !defined(SPI2_TX_DMA_INSTANCE)
#define SPI2_DMA_TX_IRQHandler          DMA0_Channel5_IRQHandler
#define SPI2_TX_DMA_RCC                 RCC_AHBENR_DMA0EN
#define SPI2_TX_DMA_INSTANCE            DMA0_Channel5
#define SPI2_TX_DMA_IRQ                 DMA0_Channel5_IRQn

#elif defined(BSP_UART1_RX_USING_DMA) && !defined(UART1_RX_DMA_INSTANCE)
#define UART1_DMA_RX_IRQHandler         DMA0_Channel5_IRQHandler
#define UART1_RX_DMA_RCC                RCC_AHBENR_DMA0EN
#define UART1_RX_DMA_INSTANCE           DMA0_Channel5
#define UART1_RX_DMA_IRQ                DMA0_Channel5_IRQn
#endif

/* DMA0 channel6 */
#if defined(BSP_UART2_RX_USING_DMA) && !defined(UART2_RX_DMA_INSTANCE)
#define UART2_DMA_RX_IRQHandler         DMA0_Channel6_IRQHandler
#define UART2_RX_DMA_RCC                RCC_AHBENR_DMA0EN
#define UART2_RX_DMA_INSTANCE           DMA0_Channel6
#define UART2_RX_DMA_IRQ                DMA0_Channel6_IRQn
#endif

/* DMA0 channel7 */
#if defined(BSP_UART2_TX_USING_DMA) && !defined(UART2_TX_DMA_INSTANCE)
#define UART2_DMA_TX_IRQHandler         DMA0_Channel7_IRQHandler
#define UART2_TX_DMA_RCC                RCC_AHBENR_DMA0EN
#define UART2_TX_DMA_INSTANCE           DMA0_Channel7
#define UART2_TX_DMA_IRQ                DMA0_Channel7_IRQn
#endif

/* DMA1 channel1 */
#if defined(BSP_SPI3_RX_USING_DMA) && !defined(SPI3_RX_DMA_INSTANCE)
#define SPI3_DMA_RX_IRQHandler          DMA1_Channel1_IRQHandler
#define SPI3_RX_DMA_RCC                 RCC_AHBENR_DMA1EN
#define SPI3_RX_DMA_INSTANCE            DMA1_Channel1
#define SPI3_RX_DMA_IRQ                 DMA1_Channel1_IRQn
#endif

/* DMA1 channel2 */
#if defined(BSP_SPI3_TX_USING_DMA) && !defined(SPI3_TX_DMA_INSTANCE)
#define SPI3_DMA_TX_IRQHandler          DMA1_Channel2_IRQHandler
#define SPI3_TX_DMA_RCC                 RCC_AHBENR_DMA1EN
#define SPI3_TX_DMA_INSTANCE            DMA1_Channel2
#define SPI3_TX_DMA_IRQ                 DMA1_Channel2_IRQn
#endif

/* DMA1 channel3 */
#if defined(BSP_UART4_RX_USING_DMA) && !defined(UART4_RX_DMA_INSTANCE)
#define UART4_DMA_RX_IRQHandler         DMA1_Channel3_IRQHandler
#define UART4_RX_DMA_RCC                RCC_AHBENR_DMA1EN
#define UART4_RX_DMA_INSTANCE           DMA1_Channel3
#define UART4_RX_DMA_IRQ                DMA1_Channel3_IRQn
#endif
/* DMA1 channel4 */
/* DMA1 channel5 */
#if defined(BSP_UART4_TX_USING_DMA) && !defined(UART4_TX_DMA_INSTANCE)
#define UART4_DMA_TX_IRQHandler         DMA1_Channel4_5_IRQHandler
#define UART4_TX_DMA_RCC                RCC_AHBENR_DMA1EN
#define UART4_TX_DMA_INSTANCE           DMA1_Channel5
#define UART4_TX_DMA_IRQ                DMA1_Channel4_5_IRQn
#endif

#ifdef __cplusplus
}
#endif

#endif /* __DMA_CONFIG_H__ */
