/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-06-15     32902       mouse HID over composite USB device
 */

#include <rtthread.h>
#include <rtdevice.h>
#include "my_usb.h"
#include "my_mouse.h"

#include <stdlib.h>

#define DBG_TAG "mouse"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

#ifndef HID_REPORT_ID_MOUSE
#define HID_REPORT_ID_MOUSE  6
#endif

/* mouse report: byte0=buttons, byte1=x, byte2=y, byte3=wheel */
static rt_uint8_t mouse_rpt[MOUSE_REPORT_SIZE] = {0};

/**
 * Move mouse cursor by relative offset.
 * @param x  horizontal movement (-127 ~ 127)
 * @param y  vertical movement (-127 ~ 127)
 */
void mouse_move(rt_int8_t x, rt_int8_t y)
{
    mouse_rpt[0] = 0;
    mouse_rpt[1] = (rt_uint8_t)x;
    mouse_rpt[2] = (rt_uint8_t)y;
    mouse_rpt[3] = 0;

    hid_post(HID_REPORT_ID_MOUSE, mouse_rpt, MOUSE_REPORT_SIZE);
}

/**
 * Scroll mouse wheel.
 * @param wheel  scroll amount (-127 ~ 127)
 */
void mouse_wheel(rt_int8_t wheel)
{
    mouse_rpt[0] = 0;
    mouse_rpt[1] = 0;
    mouse_rpt[2] = 0;
    mouse_rpt[3] = (rt_uint8_t)wheel;

    hid_post(HID_REPORT_ID_MOUSE, mouse_rpt, MOUSE_REPORT_SIZE);
}

/**
 * Press mouse button.
 * @param button  bitmask: 1=left 2=right 4=middle
 */
void mouse_click(rt_uint8_t button)
{
    mouse_rpt[0] = button;
    mouse_rpt[1] = 0;
    mouse_rpt[2] = 0;
    mouse_rpt[3] = 0;

    hid_post(HID_REPORT_ID_MOUSE, mouse_rpt, MOUSE_REPORT_SIZE);
}

/**
 * Release all mouse buttons.
 */
void mouse_release(void)
{
    mouse_click(0);
}

/* ---- FinSH: move cursor ---- */
static int cmd_mouse_move(int argc, char **argv)
{
    rt_int8_t x, y;

    if (argc < 3)
    {
        rt_kprintf("Usage: mmove <x> <y>\n");
        rt_kprintf("  x,y: -127 ~ 127, e.g. mmove 10 0\n");
        return -1;
    }

    x = (rt_int8_t)atoi(argv[1]);
    y = (rt_int8_t)atoi(argv[2]);
    mouse_move(x, y);
    rt_kprintf("mouse move: x=%d y=%d\n", x, y);
    return 0;
}
MSH_CMD_EXPORT_ALIAS(cmd_mouse_move, mmove, mouse move <x> <y>);

/* ---- FinSH: scroll wheel ---- */
static int cmd_mouse_wheel(int argc, char **argv)
{
    rt_int8_t w;

    if (argc < 2)
    {
        rt_kprintf("Usage: mwheel <amount>\n");
        return -1;
    }

    w = (rt_int8_t)atoi(argv[1]);
    mouse_wheel(w);
    rt_kprintf("mouse wheel: %d\n", w);
    return 0;
}
MSH_CMD_EXPORT_ALIAS(cmd_mouse_wheel, mwheel, mouse wheel <amount>);

/* ---- FinSH: click button ---- */
static int cmd_mouse_click(int argc, char **argv)
{
    rt_uint8_t btn;
    if (argc < 2)
    {
        rt_kprintf("Usage: mclick <button>\n");
        rt_kprintf("  1=left 2=right 4=middle\n");
        return -1;
    }

    btn = (rt_uint8_t)atoi(argv[1]);
    mouse_click(btn);
    rt_thread_mdelay(50);
    mouse_release();
    rt_kprintf("mouse click: 0x%02x\n", btn);
    return 0;
}
MSH_CMD_EXPORT_ALIAS(cmd_mouse_click, mclick, mouse click <button>);

/*
 * Auto-demo: moves the cursor in a square to verify the mouse report works.
 * Start with: mdemo
 */
ALIGN(4)
static rt_uint8_t demo_stack[512];
static struct rt_thread demo_thread;
static int demo_running = 0;

static void demo_entry(void *parameter)
{
    const rt_int8_t step = 4;

    LOG_I("mouse demo started");

    while (demo_running)
    {
        int i;
        for (i = 0; i < 40 && demo_running; i++) { mouse_move( step,    0); rt_thread_mdelay(2); }
        for (i = 0; i < 40 && demo_running; i++) { mouse_move(    0, step); rt_thread_mdelay(2); }
        for (i = 0; i < 40 && demo_running; i++) { mouse_move(-step,    0); rt_thread_mdelay(2); }
        for (i = 0; i < 40 && demo_running; i++) { mouse_move(    0,-step); rt_thread_mdelay(2); }
        rt_thread_mdelay(500);
    }

    LOG_I("mouse demo stopped");
}

static int cmd_mouse_demo(int argc, char **argv)
{
    if (demo_running)
    {
        demo_running = 0;
        rt_kprintf("demo stopping...\n");
        return 0;
    }

    demo_running = 1;
    rt_thread_init(&demo_thread, "mdemo", demo_entry, RT_NULL,
                   demo_stack, sizeof(demo_stack), 14, 10);
    rt_thread_startup(&demo_thread);
    rt_kprintf("demo started (mmove <x> <y> also available)\n");
    return 0;
}
MSH_CMD_EXPORT_ALIAS(cmd_mouse_demo, mdemo, start/stop mouse demo);

int mouse_demo_auto(void)
{
    demo_running = 1;
    rt_thread_init(&demo_thread, "mdemo", demo_entry, RT_NULL,
                   demo_stack, sizeof(demo_stack), 14, 10);
    rt_thread_startup(&demo_thread);
    return 0;
}
INIT_APP_EXPORT(mouse_demo_auto);
