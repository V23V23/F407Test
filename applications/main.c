/*
 * Copyright (c) 2006-2026, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-06-15     RT-Thread    first version
 */

#include <rtthread.h>

int main(void)
{
    /* USB HID keyboard + mouse composite device.
     * Keyboard scanned by my_key.c, mouse driven by my_mouse.c.
     */
    return RT_EOK;
}
