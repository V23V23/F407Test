/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-06-15     32902       hid message queue for keyboard + mouse
 */

#ifndef APPLICATIONS_MY_USB_H_
#define APPLICATIONS_MY_USB_H_

#include <rtthread.h>

#define HID_MSG_SIZE  8

struct hid_msg
{
    rt_uint8_t report_id;
    rt_uint8_t size;
    rt_uint8_t data[HID_MSG_SIZE];
};

extern rt_uint8_t report[8];

int hid_post(rt_uint8_t report_id, const rt_uint8_t *data, rt_uint8_t size);

#endif /* APPLICATIONS_MY_USB_H_ */
