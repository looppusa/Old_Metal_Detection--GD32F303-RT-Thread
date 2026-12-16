/*
 * Copyright (c) 2006-2022, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2021-08-20     BruceOu      first implementation
 */

#include "drv_usart.h"
#include "dma_config.h"

#ifdef RT_USING_SERIAL

#if !defined(BSP_USING_UART0) && !defined(BSP_USING_UART1) && \
    !defined(BSP_USING_UART2) && !defined(BSP_USING_UART3) && \
    !defined(BSP_USING_UART4) && !defined(BSP_USING_UART5) && \
    !defined(BSP_USING_UART6) && !defined(BSP_USING_UART7)
#error "Please define at least one UARTx"

#endif

#include <rtdevice.h>

#ifdef RT_SERIAL_USING_DMA
static void gd32_dma_config(struct rt_serial_device *serial, rt_ubase_t flag);

#endif

#define UART_CLEAR_PEFLAG(_uartx)\
  do{                            \
    __IO uint32_t tmpreg = 0x00U;\
    tmpreg = USART_STAT0(_uartx);\
    tmpreg = USART_DATA(_uartx); \
    (void)(tmpreg);              \
  } while(0U)

enum
{
#ifdef BSP_USING_UART0
    UART0_INDEX,
#endif
#ifdef BSP_USING_UART1
    UART1_INDEX,
#endif
#ifdef BSP_USING_UART2
    UART2_INDEX,
#endif
#ifdef BSP_USING_UART3
    UART3_INDEX,
#endif
#ifdef BSP_USING_UART4
    UART4_INDEX,
#endif
#ifdef BSP_USING_UART5
    UART5_INDEX,
#endif
#ifdef BSP_USING_UART6
    UART6_INDEX,
#endif
#ifdef BSP_USING_UART7
    UART7_INDEX,
#endif
#ifdef BSP_USING_UART8
    UART8_INDEX,
#endif
#ifdef BSP_USING_LPUART1
    LPUART1_INDEX,
#endif
};

static const struct gd32_uart_config uart_config[] = {
#ifdef BSP_USING_UART0
    {
        USART0,      // uart peripheral index
        USART0_IRQn, // uart iqrn
        RCU_USART0,
        RCU_GPIOA,
        RCU_GPIOA, // periph clock, tx gpio clock, rt gpio clock
#if defined SOC_SERIES_GD32F4xx
        GPIOA,
        GPIO_AF_7,
        GPIO_PIN_9, // tx port, tx alternate, tx pin
        GPIOA,
        GPIO_AF_7,
        GPIO_PIN_10, // rx port, rx alternate, rx pin
#else
        GPIOA,
        GPIO_PIN_9, // tx port, tx pin
        GPIOA,
        GPIO_PIN_10, // rx port, rx pin
#endif

#if defined(BSP_UART0_RX_USING_DMA) && defined(BSP_UART0_TX_USING_DMA)
        UART0_RX_DMA_RCC,
        UART0_RX_DMA_INSTANCE,
        UART0_RX_DMA_CH,
        UART0_RX_DMA_IRQ,
        UART0_TX_DMA_RCC,
        UART0_TX_DMA_INSTANCE,
        UART0_TX_DMA_CH,
        UART0_TX_DMA_IRQ,
        RT_DEVICE_FLAG_DMA_RX | RT_DEVICE_FLAG_DMA_TX,
#elif defined(BSP_UART0_RX_USING_DMA)
        UART0_RX_DMA_RCC,
        UART0_RX_DMA_INSTANCE,
        UART0_RX_DMA_CH,
        UART0_RX_DMA_IRQ,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_DEVICE_FLAG_DMA_RX,
#elif defined(BSP_UART0_TX_USING_DMA)
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        UART0_TX_DMA_RCC,
        UART0_TX_DMA_INSTANCE,
        UART0_TX_DMA_CH,
        UART0_TX_DMA_IRQ,
        RT_DEVICE_FLAG_DMA_TX,
#else
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_NULL,
#endif
        "uart0",
    },
#endif

#ifdef BSP_USING_UART1
    {
        USART1,      // uart peripheral index
        USART1_IRQn, // uart iqrn
        RCU_USART1,
        RCU_GPIOA,
        RCU_GPIOA, // periph clock, tx gpio clock, rt gpio clock
#if defined SOC_SERIES_GD32F4xx
        GPIOA,
        GPIO_AF_7,
        GPIO_PIN_2, // tx port, tx alternate, tx pin
        GPIOA,
        GPIO_AF_7,
        GPIO_PIN_3, // rx port, rx alternate, rx pin
#else
        GPIOA,
        GPIO_PIN_2, // tx port, tx pin
        GPIOA,
        GPIO_PIN_3, // rx port, rx pin
#endif
#ifdef RT_SERIAL_USING_DMA
        RCU_DMA0,
        RCU_DMA0,
        DMA0,
        DMA_CH2,
        DMA0,
        DMA_CH3,
#endif
        "uart1",
    },
#endif

#ifdef BSP_USING_UART2
    {
        USART2,      // uart peripheral index
        USART2_IRQn, // uart iqrn
        RCU_USART2,
        RCU_GPIOB,
        RCU_GPIOB, // periph clock, tx gpio clock, rt gpio clock
#if defined SOC_SERIES_GD32F4xx
        GPIOB,
        GPIO_AF_7,
        GPIO_PIN_10, // tx port, tx alternate, tx pin
        GPIOB,
        GPIO_AF_7,
        GPIO_PIN_11, // rx port, rx alternate, rx pin
#else
        GPIOB,
        GPIO_PIN_10, // tx port, tx pin
        GPIOB,
        GPIO_PIN_11, // rx port, rx pin
#endif
        &serial2,
        "uart2",
    },
#endif

#ifdef BSP_USING_UART3
    {
        UART3,      // uart peripheral index
        UART3_IRQn, // uart iqrn
        RCU_UART3,
        RCU_GPIOC,
        RCU_GPIOC, // periph clock, tx gpio clock, rt gpio clock
#if defined SOC_SERIES_GD32F4xx
        GPIOC,
        GPIO_AF_8,
        GPIO_PIN_10, // tx port, tx alternate, tx pin
        GPIOC,
        GPIO_AF_8,
        GPIO_PIN_11, // rx port, rx alternate, rx pin
#else
        GPIOC,
        GPIO_PIN_10, // tx port, tx pin
        GPIOC,
        GPIO_PIN_11, // rx port, rx pin
#endif
#if defined(BSP_UART3_RX_USING_DMA) && defined(BSP_UART3_TX_USING_DMA)
        RCU_DMA0,
        DMA0,
        DMA_CH2,
        DMA0_Channel2_IRQn,
        RCU_DMA0,
        DMA0,
        DMA_CH3,
        DMA0_Channel3_IRQn,
        RT_DEVICE_FLAG_DMA_RX | RT_DEVICE_FLAG_DMA_TX,
#elif defined(BSP_UART3_RX_USING_DMA)
        RCU_DMA0,
        DMA0,
        DMA_CH2,
        DMA0_Channel2_IRQn,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_DEVICE_FLAG_DMA_RX,
#elif defined(BSP_UART3_TX_USING_DMA)
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RT_NULL,
        RCU_DMA0,
        DMA0,
        DMA_CH3,
        DMA0_Channel3_IRQn,
        RT_DEVICE_FLAG_DMA_TX,
#else
        (rcu_periph_enum)RT_NULL,
        RT_NULL,
        (dma_channel_enum)RT_NULL,
        (IRQn_Type)RT_NULL,
        (rcu_periph_enum)RT_NULL,
        RT_NULL,
        (dma_channel_enum)RT_NULL,
        (IRQn_Type)RT_NULL,
        RT_NULL,
#endif
        "uart3",
    },
#endif

#ifdef BSP_USING_UART4
    {
        UART4,      // uart peripheral index
        UART4_IRQn, // uart iqrn
        RCU_UART4,
        RCU_GPIOC,
        RCU_GPIOD, // periph clock, tx gpio clock, rt gpio clock
#if defined SOC_SERIES_GD32F4xx
        GPIOC,
        GPIO_AF_8,
        GPIO_PIN_12, // tx port, tx alternate, tx pin
        GPIOD,
        GPIO_AF_8,
        GPIO_PIN_2, // rx port, rx alternate, rx pin
#else
        GPIOC,
        GPIO_PIN_12, // tx port, tx pin
        GPIOD,
        GPIO_PIN_2, // rx port, rx pin
#endif
        &serial4,
        "uart4",
    },
#endif

#ifdef BSP_USING_UART5
    {
        USART5,      // uart peripheral index
        USART5_IRQn, // uart iqrn
        RCU_USART5,
        RCU_GPIOC,
        RCU_GPIOC, // periph clock, tx gpio clock, rt gpio clock
#if defined SOC_SERIES_GD32F4xx
        GPIOC,
        GPIO_AF_8,
        GPIO_PIN_6, // tx port, tx alternate, tx pin
        GPIOC,
        GPIO_AF_8,
        GPIO_PIN_7, // rx port, rx alternate, rx pin
#else
        GPIOC,
        GPIO_PIN_6, // tx port, tx pin
        GPIOC,
        GPIO_PIN_7, // rx port, rx pin
#endif
        &serial5,
        "uart5",
    },
#endif

#ifdef BSP_USING_UART6
    {
        UART6,      // uart peripheral index
        UART6_IRQn, // uart iqrn
        RCU_UART6,
        RCU_GPIOE,
        RCU_GPIOE, // periph clock, tx gpio clock, rt gpio clock
#if defined SOC_SERIES_GD32F4xx
        GPIOE,
        GPIO_AF_8,
        GPIO_PIN_7, // tx port, tx alternate, tx pin
        GPIOE,
        GPIO_AF_8,
        GPIO_PIN_8, // rx port, rx alternate, rx pin
#else
        GPIOE,
        GPIO_PIN_7, // tx port, tx pin
        GPIOE,
        GPIO_PIN_8, // rx port, rx pin
#endif
        &serial6,
        "uart6",
    },
#endif

#ifdef BSP_USING_UART7
    {
        UART7,      // uart peripheral index
        UART7_IRQn, // uart iqrn
        RCU_UART7,
        RCU_GPIOE,
        RCU_GPIOE, // periph clock, tx gpio clock, rt gpio clock
#if defined SOC_SERIES_GD32F4xx
        GPIOE,
        GPIO_AF_8,
        GPIO_PIN_0, // tx port, tx alternate, tx pin
        GPIOE,
        GPIO_AF_8,
        GPIO_PIN_1, // rx port, rx alternate, rx pin
#else
        GPIOE,
        GPIO_PIN_0, // tx port, tx pin
        GPIOE,
        GPIO_PIN_1, // rx port, rx pin
#endif
        &serial7,
        "uart7",
    },
#endif
};

static struct gd32_uart uart_obj[sizeof(uart_config) / sizeof(uart_config[0])] = {0};

/**
 * Uart common interrupt process. This need add to uart ISR.
 *
 * @param serial serial device
 */
static void uart_isr(struct rt_serial_device *serial)
{

#ifdef RT_SERIAL_USING_DMA
    rt_size_t recv_total_index, trans_total_index, recv_len;
    rt_base_t level;
#endif

    struct gd32_uart *uart = (struct gd32_uart *)serial->parent.user_data;

    RT_ASSERT(uart != RT_NULL);

    uint32_t uart_periph = uart->config->uart_periph;

    /* UART in mode Receiver -------------------------------------------------*/
    if (usart_interrupt_flag_get(uart_periph, USART_INT_FLAG_RBNE) != RESET)
    {
        /* Clear RXNE interrupt flag */
        usart_flag_clear(uart_periph, USART_FLAG_RBNE);
        rt_hw_serial_isr(serial, RT_SERIAL_EVENT_RX_IND);

    }

#ifdef RT_SERIAL_USING_DMA
    /* 发送完成中断 */
    else if (usart_interrupt_flag_get(uart_periph, USART_INT_FLAG_TC) != RESET)
    {
        /* 清除传输完成中断 */
        usart_flag_clear(uart_periph, USART_FLAG_TC);
        /* 关闭串口发送完成中断 */
        // usart_interrupt_disable(uart->config->uart_periph, USART_INT_TC);

        if ((serial->parent.open_flag & RT_DEVICE_FLAG_DMA_TX) != 0)
        {
            level = rt_hw_interrupt_disable();
            trans_total_index = dma_transfer_number_get(uart->config->tx_dma, uart->config->tx_dma_ch);
            rt_hw_interrupt_enable(level);

            if (trans_total_index == 0)
            {
                rt_hw_serial_isr(serial, RT_SERIAL_EVENT_TX_DMADONE);
            }
        }
    }
    /* 接收空闲中断 */
    else if ((uart->config->uart_dma_flag) && (usart_interrupt_flag_get(uart_periph, USART_INT_FLAG_IDLE) != RESET))
    {
        UART_CLEAR_PEFLAG(uart_periph);
        level = rt_hw_interrupt_disable();
        recv_total_index = serial->config.bufsz - dma_transfer_number_get(uart->config->rx_dma, uart->config->rx_dma_ch);
        recv_len = recv_total_index - uart->dma_last_index;
        uart->dma_last_index = recv_total_index;
        rt_hw_interrupt_enable(level);

        if (recv_len)
        {
            rt_hw_serial_isr(serial, RT_SERIAL_EVENT_RX_DMADONE | (recv_len << 8));
        }  
    }
#endif
    else
    {
        if (usart_flag_get(uart_periph, USART_FLAG_ORERR) != RESET)
        {
            UART_CLEAR_PEFLAG(uart_periph);
        }
        if (usart_flag_get(uart_periph, USART_FLAG_NERR) != RESET)
        {
            UART_CLEAR_PEFLAG(uart_periph);
        }
        if (usart_flag_get(uart_periph, USART_FLAG_FERR) != RESET)
        {
            UART_CLEAR_PEFLAG(uart_periph);
        }
        if (usart_flag_get(uart_periph, USART_FLAG_PERR) != RESET)
        {
            UART_CLEAR_PEFLAG(uart_periph);
        }
    }
}

#ifdef RT_SERIAL_USING_DMA
static void dma_rx_isr(struct rt_serial_device *serial)
{
    struct gd32_uart *uart;
    rt_size_t recv_total_index, recv_len;
    rt_base_t level;

    RT_ASSERT(serial != RT_NULL);
    uart = rt_container_of(serial, struct gd32_uart, serial);

    /*接收完成、半完成中断*/
    if ((dma_interrupt_flag_get(uart->config->rx_dma, uart->config->rx_dma_ch, DMA_INT_FLAG_FTF) != RESET) ||
        (dma_interrupt_flag_get(uart->config->rx_dma, uart->config->rx_dma_ch, DMA_INT_FLAG_HTF) != RESET))
    {
        dma_interrupt_flag_clear(uart->config->rx_dma, uart->config->rx_dma_ch, DMA_INT_FLAG_FTF);
        dma_interrupt_flag_clear(uart->config->rx_dma, uart->config->rx_dma_ch, DMA_INT_FLAG_HTF);
        /* TODO : 加上DMA中断接受一段时间的数据后会接收会卡死 */
        level = rt_hw_interrupt_disable();
        recv_total_index = serial->config.bufsz - dma_transfer_number_get(uart->config->rx_dma, uart->config->rx_dma_ch);
        if (recv_total_index == 0)
        {
            recv_len = serial->config.bufsz - uart->dma_last_index;
        }
        else
        {
            recv_len = recv_total_index - uart->dma_last_index;
        }
        uart->dma_last_index = recv_total_index;
        rt_hw_interrupt_enable(level);

        if (recv_len)
        {
            rt_hw_serial_isr(serial, RT_SERIAL_EVENT_RX_DMADONE | (recv_len << 8));
        }
    }
}

static void dma_tx_isr(struct rt_serial_device *serial)
{
    struct gd32_uart *uart;

    rt_base_t level;

    RT_ASSERT(serial != RT_NULL);
    uart = rt_container_of(serial, struct gd32_uart, serial);

    /*接收完成、半完成中断*/
    if (dma_interrupt_flag_get(uart->config->tx_dma, uart->config->tx_dma_ch, DMA_INT_FLAG_FTF) != RESET)
    {
        dma_interrupt_flag_clear(uart->config->tx_dma, uart->config->tx_dma_ch, DMA_INT_FLAG_FTF);
        dma_interrupt_flag_clear(uart->config->tx_dma, uart->config->tx_dma_ch, DMA_INT_FLAG_HTF);

        level = rt_hw_interrupt_disable();

        /*关闭DMA传输*/
        dma_channel_disable(uart->config->tx_dma, uart->config->tx_dma_ch);
        // /*使能串口发送完成中断*/
        // usart_interrupt_enable(uart->config->uart_periph, USART_INT_TC);

        rt_hw_interrupt_enable(level);
    }
}

#endif

#if defined(BSP_USING_UART0)
void USART0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    uart_isr(&(uart_obj[UART0_INDEX].serial));

    /* leave interrupt */
    rt_interrupt_leave();
}
#if defined(RT_SERIAL_USING_DMA) && defined(BSP_UART0_RX_USING_DMA)
void UART0_DMA_RX_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    dma_rx_isr(&uart_obj[UART0_INDEX].serial);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif /* defined(RT_SERIAL_USING_DMA) && defined(BSP_UART0_RX_USING_DMA) */
#if defined(RT_SERIAL_USING_DMA) && defined(BSP_UART0_TX_USING_DMA)
void UART0_DMA_TX_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    dma_tx_isr(&uart_obj[UART0_INDEX].serial);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif /* defined(RT_SERIAL_USING_DMA) && defined(BSP_UART0_TX_USING_DMA) */
#endif /* BSP_USING_UART0 */

#if defined(BSP_USING_UART1)
void USART1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    uart_isr(&(uart_obj[UART1_INDEX].serial));

    /* leave interrupt */
    rt_interrupt_leave();
}
#if defined(RT_SERIAL_USING_DMA) && defined(BSP_UART1_RX_USING_DMA)
void UART1_DMA_RX_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    dma_rx_isr(&uart_obj[UART1_INDEX].serial);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif /* defined(RT_SERIAL_USING_DMA) && defined(BSP_UART1_RX_USING_DMA) */
#if defined(RT_SERIAL_USING_DMA) && defined(BSP_UART1_TX_USING_DMA)
void UART1_DMA_TX_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    dma_tx_isr(&uart_obj[UART1_INDEX].serial);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif /* defined(RT_SERIAL_USING_DMA) && defined(BSP_UART1_TX_USING_DMA) */
#endif /* BSP_USING_UART1 */

#if defined(BSP_USING_UART2)
void USART2_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    uart_isr(&(uart_obj[UART2_INDEX].serial));

    /* leave interrupt */
    rt_interrupt_leave();
}
#if defined(RT_SERIAL_USING_DMA) && defined(BSP_UART2_RX_USING_DMA)
void UART2_DMA_RX_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    dma_rx_isr(&uart_obj[UART2_INDEX].serial);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif /* defined(RT_SERIAL_USING_DMA) && defined(BSP_UART2_RX_USING_DMA) */
#if defined(RT_SERIAL_USING_DMA) && defined(BSP_UART2_TX_USING_DMA)
void UART2_DMA_TX_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    dma_tx_isr(&uart_obj[UART2_INDEX].serial);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif /* defined(RT_SERIAL_USING_DMA) && defined(BSP_UART2_TX_USING_DMA) */
#endif /* BSP_USING_UART2 */

#if defined(BSP_USING_UART3)
void USART3_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    uart_isr(&(uart_obj[UART3_INDEX].serial));

    /* leave interrupt */
    rt_interrupt_leave();
}
#if defined(RT_SERIAL_USING_DMA) && defined(BSP_UART3_RX_USING_DMA)
void UART3_DMA_RX_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    dma_rx_isr(&uart_obj[UART3_INDEX].serial);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif /* defined(BSP_UART_USING_DMA_RX) && defined(BSP_UART3_RX_USING_DMA) */
#if defined(RT_SERIAL_USING_DMA) && defined(BSP_UART3_TX_USING_DMA)
void UART3_DMA_TX_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    dma_tx_isr(&uart_obj[UART3_INDEX].serial);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif /* defined(BSP_UART_USING_DMA_TX) && defined(BSP_UART3_TX_USING_DMA) */
#endif /* BSP_USING_UART3*/

#ifdef RT_SERIAL_USING_DMA
static void gd32_dma_config(struct rt_serial_device *serial, rt_ubase_t flag)
{
    struct rt_serial_rx_fifo *rx_fifo;
    dma_parameter_struct dma_init_struct;
    struct gd32_uart *uart;

    rcu_periph_enum dma_clk;
    uint32_t dma;
    dma_channel_enum dma_ch;
    IRQn_Type irq;

    RT_ASSERT(serial != RT_NULL);
    RT_ASSERT(flag == RT_DEVICE_FLAG_DMA_TX || flag == RT_DEVICE_FLAG_DMA_RX);
    uart = rt_container_of(serial, struct gd32_uart, serial);

    dma_struct_para_init(&dma_init_struct);

    if (RT_DEVICE_FLAG_DMA_RX == flag)
    {
        dma_clk = uart->config->rx_dma_clk;
        dma = uart->config->rx_dma;
        dma_ch = uart->config->rx_dma_ch;
        irq = uart->config->rx_irqn;

        dma_init_struct.direction = DMA_PERIPHERAL_TO_MEMORY;
    }
    else
    {
        dma_clk = uart->config->tx_dma_clk;
        dma = uart->config->tx_dma;
        dma_ch = uart->config->tx_dma_ch;
        irq = uart->config->tx_irqn;

        dma_init_struct.direction = DMA_MEMORY_TO_PERIPHERAL;
    }

    /* 时钟使能 */
    rcu_periph_clock_enable(dma_clk);
    /* deinitialize DMA channel */
    dma_deinit(dma, dma_ch);

    dma_init_struct.memory_addr = 0x00;
    dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
    dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
    dma_init_struct.number = 0x00;
    dma_init_struct.periph_addr = ((uint32_t)&USART_DATA(USART0));
    dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
    dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
    dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
    dma_init(dma, dma_ch, &dma_init_struct);

    dma_memory_to_memory_disable(dma, dma_ch);

    if (RT_DEVICE_FLAG_DMA_RX == flag)
    {
        /* 接收DMA使能循环传输模式 */
        dma_circulation_enable(dma, dma_ch);
        usart_dma_receive_config(uart->config->uart_periph, USART_DENR_ENABLE);
        /* 接收DMA 使能传输完成、半传输完成中断*/
        dma_interrupt_enable(dma, dma_ch, DMA_INT_HTF);
        dma_interrupt_enable(dma, dma_ch, DMA_INT_FTF);
        /* 使能串口接收空闲中断 */
        usart_interrupt_enable(USART0, USART_INT_IDLE);

        /* 启动串口DMA接收 */
        rx_fifo = (struct rt_serial_rx_fifo *)serial->serial_rx;
        dma_memory_address_config(dma, dma_ch, (uint32_t)rx_fifo->buffer);
        dma_transfer_number_config(dma, dma_ch, serial->config.bufsz);
        /* enable DMA0 channel3 */
        dma_channel_enable(dma, dma_ch);
        NVIC_SetPriority(irq, 2);
        NVIC_EnableIRQ(irq);
    }
    else
    {
        dma_circulation_disable(dma, dma_ch);
        usart_dma_transmit_config(uart->config->uart_periph, USART_DENT_ENABLE);
        /*使能串口发送完成中断*/
        usart_flag_clear(uart->config->uart_periph, USART_FLAG_TC);
        usart_interrupt_enable(uart->config->uart_periph, USART_INT_TC);
        // dma_interrupt_enable(dma, dma_ch, DMA_INT_FTF);
        // NVIC_SetPriority(irq, 1);
        // NVIC_EnableIRQ(irq);
    }
}
#endif

/**
 * @brief UART MSP Initialization
 *        This function configures the hardware resources used in this example:
 *           - Peripheral's clock enable
 *           - Peripheral's GPIO Configuration
 *           - NVIC configuration for UART interrupt request enable
 * @param huart: UART handle pointer
 * @retval None
 */
void gd32_uart_gpio_init(struct gd32_uart *uart)
{
    /* enable USART clock */
    rcu_periph_clock_enable(uart->config->tx_gpio_clk);
    rcu_periph_clock_enable(uart->config->rx_gpio_clk);
    rcu_periph_clock_enable(uart->config->per_clk);

#if defined SOC_SERIES_GD32F4xx
    /* connect port to USARTx_Tx */
    gpio_af_set(uart->tx_port, uart->tx_af, uart->tx_pin);

    /* connect port to USARTx_Rx */
    gpio_af_set(uart->rx_port, uart->rx_af, uart->rx_pin);

    /* configure USART Tx as alternate function push-pull */
    gpio_mode_set(uart->tx_port, GPIO_MODE_AF, GPIO_PUPD_PULLUP, uart->tx_pin);
    gpio_output_options_set(uart->tx_port, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, uart->tx_pin);

    /* configure USART Rx as alternate function push-pull */
    gpio_mode_set(uart->rx_port, GPIO_MODE_AF, GPIO_PUPD_PULLUP, uart->rx_pin);
    gpio_output_options_set(uart->rx_port, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, uart->rx_pin);

#else
    /* connect port to USARTx_Tx */
    gpio_init(uart->config->tx_port, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, uart->config->tx_pin);

    /* connect port to USARTx_Rx */
    gpio_init(uart->config->rx_port, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, uart->config->rx_pin);
#endif

    NVIC_SetPriority(uart->config->irqn, 2);
    NVIC_EnableIRQ(uart->config->irqn);
}

/**
 * @brief  uart configure
 * @param  serial, cfg
 * @retval None
 */
static rt_err_t gd32_uart_configure(struct rt_serial_device *serial, struct serial_configure *cfg)
{
    struct gd32_uart *uart;

    RT_ASSERT(serial != RT_NULL);
    RT_ASSERT(cfg != RT_NULL);

    uart = (struct gd32_uart *)serial->parent.user_data;

    gd32_uart_gpio_init(uart);

    usart_baudrate_set(uart->config->uart_periph, cfg->baud_rate);

    switch (cfg->data_bits)
    {
    case DATA_BITS_9:
        usart_word_length_set(uart->config->uart_periph, USART_WL_9BIT);
        break;

    default:
        usart_word_length_set(uart->config->uart_periph, USART_WL_8BIT);
        break;
    }

    switch (cfg->stop_bits)
    {
    case STOP_BITS_2:
        usart_stop_bit_set(uart->config->uart_periph, USART_STB_2BIT);
        break;
    default:
        usart_stop_bit_set(uart->config->uart_periph, USART_STB_1BIT);
        break;
    }

    switch (cfg->parity)
    {
    case PARITY_ODD:
        usart_parity_config(uart->config->uart_periph, USART_PM_ODD);
        break;
    case PARITY_EVEN:
        usart_parity_config(uart->config->uart_periph, USART_PM_EVEN);
        break;
    default:
        usart_parity_config(uart->config->uart_periph, USART_PM_NONE);
        break;
    }

    usart_receive_config(uart->config->uart_periph, USART_RECEIVE_ENABLE);
    usart_transmit_config(uart->config->uart_periph, USART_TRANSMIT_ENABLE);
    usart_enable(uart->config->uart_periph);

    return RT_EOK;
}

/**
 * @brief  uart control
 * @param  serial, arg
 * @retval None
 */
static rt_err_t gd32_uart_control(struct rt_serial_device *serial, int cmd, void *arg)
{
    struct gd32_uart *uart;

    RT_ASSERT(serial != RT_NULL);
    uart = (struct gd32_uart *)serial->parent.user_data;
#ifdef RT_SERIAL_USING_DMA
    rt_ubase_t ctrl_arg = (rt_ubase_t)arg;
#endif
    switch (cmd)
    {
    case RT_DEVICE_CTRL_CLR_INT:
        /* disable rx irq */
        NVIC_DisableIRQ(uart->config->irqn);
        /* disable interrupt */
        usart_interrupt_disable(uart->config->uart_periph, USART_INT_RBNE);

#ifdef RT_SERIAL_USING_DMA
        /* disable DMA */
        if (ctrl_arg == RT_DEVICE_FLAG_DMA_RX)
        {
            NVIC_DisableIRQ(uart->config->rx_irqn);
        }
        else if (ctrl_arg == RT_DEVICE_FLAG_DMA_TX)
        {
            NVIC_DisableIRQ(uart->config->tx_irqn);
        }
#endif
        break;

    case RT_DEVICE_CTRL_SET_INT:
        /* enable rx irq */
        NVIC_EnableIRQ(uart->config->irqn);
        /* enable interrupt */
        usart_interrupt_enable(uart->config->uart_periph, USART_INT_RBNE);
        break;

#ifdef RT_SERIAL_USING_DMA
    case RT_DEVICE_CTRL_CONFIG:
        gd32_dma_config(serial, ctrl_arg);
        break;
#endif
    }

    return RT_EOK;
}

/**
 * @brief  uart put char
 * @param  serial, ch
 * @retval None
 */
static int gd32_uart_putc(struct rt_serial_device *serial, char ch)
{
    struct gd32_uart *uart;

    RT_ASSERT(serial != RT_NULL);
    uart = (struct gd32_uart *)serial->parent.user_data;

    usart_data_transmit(uart->config->uart_periph, ch);
    while ((usart_flag_get(uart->config->uart_periph, USART_FLAG_TBE) == RESET))
        ;

    return RT_EOK;
}

/**
 * @brief  uart get char
 * @param  serial
 * @retval None
 */
static int gd32_uart_getc(struct rt_serial_device *serial)
{
    int ch;
    struct gd32_uart *uart;

    RT_ASSERT(serial != RT_NULL);
    uart = (struct gd32_uart *)serial->parent.user_data;

    ch = -1;
    if (usart_flag_get(uart->config->uart_periph, USART_FLAG_RBNE) != RESET)
        ch = usart_data_receive(uart->config->uart_periph);
    return ch;
}

static rt_size_t gd32_dma_transmit(struct rt_serial_device *serial, rt_uint8_t *buf, rt_size_t size, int direction)
{
    struct gd32_uart *uart;
    RT_ASSERT(serial != RT_NULL);
    RT_ASSERT(buf != RT_NULL);
    uart = rt_container_of(serial, struct gd32_uart, serial);

    if (size == 0)
    {
        return 0;
    }

    if (RT_SERIAL_DMA_TX == direction)
    {
        dma_channel_disable(uart->config->tx_dma, uart->config->tx_dma_ch);
        dma_memory_address_config(uart->config->tx_dma, uart->config->tx_dma_ch, (uint32_t)buf);
        dma_transfer_number_config(uart->config->tx_dma, uart->config->tx_dma_ch, size);
        dma_channel_enable(uart->config->tx_dma, uart->config->tx_dma_ch);
        return size;
    }
    return 0;
}

static const struct rt_uart_ops gd32_uart_ops =
    {
        .configure = gd32_uart_configure,
        .control = gd32_uart_control,
        .putc = gd32_uart_putc,
        .getc = gd32_uart_getc,
        .dma_transmit = gd32_dma_transmit};

/**
 * @brief  uart init
 * @param  None
 * @retval None
 */
int gd32_hw_usart_init(void)
{
    struct serial_configure config = RT_SERIAL_CONFIG_DEFAULT;
    int i;

    int result;

    for (i = 0; i < sizeof(uart_obj) / sizeof(uart_obj[0]); i++)
    {
        uart_obj[i].config = &uart_config[i];
        uart_obj[i].serial.ops = &gd32_uart_ops;
        uart_obj[i].serial.config = config;

        /* register UART1 device */
        result = rt_hw_serial_register(&uart_obj[i].serial,
                                       uart_obj[i].config->device_name,
                                       RT_DEVICE_FLAG_RDWR |
                                           RT_DEVICE_FLAG_INT_RX |
                                           RT_DEVICE_FLAG_INT_RX |
                                           uart_obj[i].config->uart_dma_flag,
                                       (void *)&uart_obj[i]);
        RT_ASSERT(result == RT_EOK);
    }

    return result;
}

INIT_BOARD_EXPORT(gd32_hw_usart_init);

#endif /* RT_USING_SERIAL */
