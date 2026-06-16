/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-05-21     32902       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>
#include <my_usb.h>

/* key definitions: pin, modifier, keycode, name */
struct key_def {
    rt_base_t pin;
    uint8_t   mod;
    uint8_t   code;
    char     *name;
};

static struct key_def keys[] = {
    { .pin = 0, .mod = 0x01, .code = 0x06, .name = "Ctrl+C"  },  /* PA1 */
    { .pin = 0, .mod = 0x01, .code = 0x19, .name = "Ctrl+V"  },  /* PA2 */
    { .pin = 0, .mod = 0x00, .code = 0x06, .name = "C"        },  /* PA3 */
};

#define KEY_COUNT (sizeof(keys) / sizeof(keys[0]))

void key_thread_entry(void *parameter)
{
    int i, pressed_before = 0;

    keys[0].pin = GET_PIN(A, 1);
    keys[1].pin = GET_PIN(A, 2);
    keys[2].pin = GET_PIN(A, 3);

    for (i = 0; i < KEY_COUNT; i++) {
        rt_pin_mode(keys[i].pin, PIN_MODE_INPUT_PULLUP);
    }

    while (1) {
        int any = 0;

        for (i = 0; i < KEY_COUNT; i++) {
            if (rt_pin_read(keys[i].pin) == 0) {
                rt_thread_mdelay(5);  /* debounce */
                if (rt_pin_read(keys[i].pin) == 0) {
                    report[0] = keys[i].mod;
                    report[2] = keys[i].code;
                    pressed_before = 1;
                    any = 1;
                    break;  /* only report the first key found */
                }
            }
        }

        if (!any && pressed_before) {
            rt_thread_mdelay(5);  /* release debounce */
            rt_memset(report, 0, 8);
            pressed_before = 0;
        }

        rt_thread_mdelay(2);
    }
}

int key_init(void)
{
    rt_thread_t key_thread = rt_thread_create("mykey", key_thread_entry, RT_NULL, 512, 5, 10);
    if (key_thread != RT_NULL) {
        rt_thread_startup(key_thread);
    }
    return 0;
}
INIT_APP_EXPORT(key_init);
