/*
 * Copyright (c) 2006-2022, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2021-10-11     kyle         first implementation.
 */

#ifndef __DRV_SOFT_SPI_H__
#define __DRV_SOFT_SPI_H__

#include <rthw.h>
#include <rtthread.h>
#include <board.h>

#ifdef __cplusplus
extern "C" {
#endif

int rt_soft_spi_init(void);
rt_err_t rt_sw_spi_device_attach(const char *bus_name, const char *device_name, rt_base_t cs_pin_number);
#ifdef __cplusplus
}
#endif

#endif // __DRV_SPI_H__
