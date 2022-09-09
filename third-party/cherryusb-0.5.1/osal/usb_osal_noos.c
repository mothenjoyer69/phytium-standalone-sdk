/*
 * Copyright (c) 2022, sakumisu
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#include "usb_osal.h"
#include "usb_errno.h"
#include "fsleep.h"

usb_osal_thread_t usb_osal_thread_create(const char *name, uint32_t stack_size, uint32_t prio, usb_thread_entry_t entry, void *args)
{
    return NULL;
}

void usb_osal_thread_suspend(usb_osal_thread_t thread)
{

}

void usb_osal_thread_resume(usb_osal_thread_t thread)
{
    
}

usb_osal_sem_t usb_osal_sem_create(uint32_t initial_count)
{
    
}

void usb_osal_sem_delete(usb_osal_sem_t sem)
{
    
}

int usb_osal_sem_take(usb_osal_sem_t sem, uint32_t timeout)
{
    return  0;
}

int usb_osal_sem_give(usb_osal_sem_t sem)
{
    return 0;
}

usb_osal_mutex_t usb_osal_mutex_create(void)
{
    return NULL;
}

void usb_osal_mutex_delete(usb_osal_mutex_t mutex)
{
    
}

int usb_osal_mutex_take(usb_osal_mutex_t mutex)
{

}

int usb_osal_mutex_give(usb_osal_mutex_t mutex)
{
    
}

usb_osal_event_t usb_osal_event_create(void)
{
    return NULL;
}

void usb_osal_event_delete(usb_osal_event_t event)
{
    
}

int usb_osal_event_recv(usb_osal_event_t event, uint32_t set, uint32_t *recved)
{
    return 0;
}

int usb_osal_event_send(usb_osal_event_t event, uint32_t set)
{
    return 0;
}

size_t usb_osal_enter_critical_section(void)
{
    return 1;
}

void usb_osal_leave_critical_section(size_t flag)
{
    
}

void usb_osal_msleep(uint32_t delay)
{
    fsleep_millisec(delay);
}
