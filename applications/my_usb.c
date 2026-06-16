/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-06-15     32902       unified hid writer via message queue
 */

#include <rtthread.h>
#include <rtdevice.h>
#include "my_usb.h"

static rt_device_t hid_dev = RT_NULL;

/* Keyboard report buffer, filled by my_key.c */
rt_uint8_t report[8] = {0};

/* --- Message queue: producers post, single consumer writes to USB --- */
#define HID_MQ_ENTRIES  32
static rt_uint8_t hid_mq_pool[sizeof(struct hid_msg) * HID_MQ_ENTRIES + 4];
static struct rt_messagequeue hid_mq;

int hid_post(rt_uint8_t report_id, const rt_uint8_t *data, rt_uint8_t size)
{
    struct hid_msg msg;

    if (size > HID_MSG_SIZE)
        size = HID_MSG_SIZE;

    msg.report_id = report_id;
    msg.size      = size;
    rt_memcpy(msg.data, data, size);

    return rt_mq_send(&hid_mq, &msg, sizeof(msg));
}

/*
 * HID Writer thread --- the ONLY thread that calls rt_device_write("hidd").
 * Keyboard and mouse both post messages, this thread serialises them.
 */
ALIGN(4)
static rt_uint8_t writer_stack[1024];
static struct rt_thread writer_thread;

static void writer_entry(void *parameter)
{
    struct hid_msg msg;

    while (hid_dev == RT_NULL)
    {
        hid_dev = rt_device_find("hidd");
        rt_thread_mdelay(100);
    }
    rt_device_open(hid_dev, RT_DEVICE_FLAG_RDWR);

    while (1)
    {
        if (rt_mq_recv(&hid_mq, &msg, sizeof(msg), RT_WAITING_FOREVER) == RT_EOK)
        {
            rt_device_write(hid_dev, msg.report_id, msg.data, msg.size);
        }
    }
}

/*
 * Keyboard report thread --- watches the shared report buffer and posts
 * only when content changes, reducing USB bus traffic.
 */
ALIGN(4)
static rt_uint8_t kbd_stack[512];
static struct rt_thread kbd_thread;

static void kbd_thread_entry(void *parameter)
{
    rt_uint8_t last_report[8] = {0};

    while (1)
    {
        if (rt_memcmp(last_report, report, 8) != 0)
        {
            rt_memcpy(last_report, report, 8);
            hid_post(HID_REPORT_ID_KEYBOARD1, report, 8);
        }
        rt_thread_mdelay(2);
    }
}

int usb_kbd(void)
{
    rt_mq_init(&hid_mq, "hidmq", hid_mq_pool, sizeof(struct hid_msg),
               sizeof(hid_mq_pool), RT_IPC_FLAG_FIFO);

    /* Writer thread: highest priority so it always drains the queue */
    rt_thread_init(&writer_thread, "hidw", writer_entry, RT_NULL,
                   writer_stack, sizeof(writer_stack), 1, 10);
    rt_thread_startup(&writer_thread);

    /* Keyboard reporter thread */
    rt_thread_init(&kbd_thread, "myhid", kbd_thread_entry, RT_NULL,
                   kbd_stack, sizeof(kbd_stack), 3, 10);
    rt_thread_startup(&kbd_thread);

    return RT_EOK;
}
INIT_DEVICE_EXPORT(usb_kbd);
