/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-06-15     32902       mouse HID report over composite USB
 */

#ifndef APPLICATIONS_MY_MOUSE_H_
#define APPLICATIONS_MY_MOUSE_H_

#include <rtthread.h>

/* HID mouse report: [buttons, x, y, wheel] */
#define MOUSE_REPORT_SIZE  4

void mouse_move(rt_int8_t x, rt_int8_t y);
void mouse_wheel(rt_int8_t wheel);
void mouse_click(rt_uint8_t button);
void mouse_release(void);

#endif /* APPLICATIONS_MY_MOUSE_H_ */
