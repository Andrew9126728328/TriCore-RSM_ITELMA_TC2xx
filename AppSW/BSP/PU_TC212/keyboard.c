/*
 * keyboard.c
 *
 *  Created on: 5 апр. 2022 г.
 *      Author: 038070
 */
#include <stdint.h>
#include <stdbool.h>
#include "bsp.h"
#include "FreeRTOS.h"
#include "timers.h"

/*
 * ********************** Defines ********************************************************************************************
 */

#define KBD_TIMER_TICK   pdMS_TO_TICKS(5)
#define KBD_QUEUE_LENGTH    (16)

static unsigned int kbd_init(const unsigned int ulFlags);
static unsigned int kbd_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int kbd_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int kbd_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue );
static void vkbdTimerCallBack(TimerHandle_t xTimer);
static void set_kbd_column(unsigned int ndx);

QueueHandle_t xkeyboardQ;                   /* KeyBoard Queue */
Peripheral_Descriptor_t* dd_KBD = NULL;     /* KeyBoard device descriptor pointer */
static bool isOpened = FALSE;
typedef struct
{
    TimerHandle_t kbdTimerHandle;
#if (KBD_COL_TOTAL*KBD_ROW_TOTAL) <= 32
    unsigned int scancode_current;
    unsigned int scancode_last;
    unsigned int scancode_final;
#else
#error: KeyBoard Scan Code Too Long
#endif
    unsigned int column_ndx;
}keyboard_t;
static keyboard_t keyboard;

const Peripheral_Descriptor_t KBD =         /* KeyBoard device descriptor */
{
        .signature = SIGN_KBD,
        .open = kbd_init,
        .read = kbd_read,
        .write = kbd_write,
        .ioctl = kbd_ioctl
};

static unsigned int kbd_init(const unsigned int ulFlags)
{
    unsigned int ret = ERR_NOT_INIT;
    if(!isOpened)
    {
        switch(ulFlags)
        {
            case FLAG_RTOS:
                xkeyboardQ = xQueueCreate(KBD_QUEUE_LENGTH, sizeof(unsigned int));
                keyboard.kbdTimerHandle     = xTimerCreate("kbd_Timer",KBD_TIMER_TICK,pdTRUE,NULL,vkbdTimerCallBack);
                if(keyboard.kbdTimerHandle != NULL)
                {
                    for(int i=0;i<KBD_ROW_TOTAL;++i)                /* Init All Rows */
                    {
                        mcal_port_set_pin_mode_input_pull_up(KBD_ROWconf[i].port, KBD_ROWconf[i].pin);
                    }
                    for(int i=0;i<KBD_COL_TOTAL;++i)                /* Init All Columns */
                    {
                        mcal_port_set_pin_mode_pushpull(KBD_COLconf[i].port, KBD_COLconf[i].pin);
                        mcal_port_set_pin_low(KBD_COLconf[i].port, KBD_COLconf[i].pin);
                    }
                    keyboard.scancode_current   = 0;            /* Set initial values */
                    keyboard.scancode_last      = 0;
                    keyboard.scancode_final     = 0;
                    keyboard.column_ndx         = 0;
                    set_kbd_column(keyboard.column_ndx);        /* Turn on column */
                    isOpened = TRUE;
                    xTimerStart(keyboard.kbdTimerHandle, 0);
                    ret = ERR_SUCCESS;
                }
                break;
            default:
                break;
        }
    }
    else
    {
        ret = ERR_REQUEST;
    }
    return ret;
}
static unsigned int kbd_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
    int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == KBD.signature) && isOpened)  /* Check descriptor */
    {
        ret = ERR_REQUEST;
        if(pvBuffer != NULLPTR)    /* check number */
        {
            unsigned int *out = pvBuffer;
            *out = keyboard.scancode_final;
            ret = ERR_SUCCESS;
        }
    }
    return ret;
}
static unsigned int kbd_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
    unsigned int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == KBD.signature) && isOpened)                  /* Check descriptor */
    {
        ret = ERR_REQUEST;
    }
    return ret;
}
static unsigned int kbd_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue )
{
    IFX_UNUSED_PARAMETER(pvValue);
    unsigned int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == KBD.signature) && isOpened)                  /* Check descriptor */
    {
        switch (ulRequest)
        {
            case ioctlKBD_TIMER_RESET:
                xTimerReset(keyboard.kbdTimerHandle, 0);
                ret = ERR_SUCCESS;
                break;
            default:
                ret = ERR_REQUEST;
                break;

        }
    }
    return ret;
}
static void vkbdTimerCallBack(TimerHandle_t xTimer)
{
    IFX_UNUSED_PARAMETER(xTimer);
    int tmp = 0;
    for(int i=0;i<KBD_ROW_TOTAL;++i)                /* Read All Rows */
    {
        tmp |= ((mcal_port_get_pin_state(KBD_ROWconf[i].port, KBD_ROWconf[i].pin))?0:1)<<i;
    }
    tmp <<= KBD_ROW_TOTAL * keyboard.column_ndx;    /* Index correction */
    keyboard.scancode_current |= tmp;               /* Accumulate the current value */
    if(++keyboard.column_ndx >= KBD_COL_TOTAL)      /* All columns complete */
    {
        if(keyboard.scancode_current == keyboard.scancode_last)         /* Debounce time process */
        {
            if(keyboard.scancode_current != keyboard.scancode_final)
            {
                keyboard.scancode_final = keyboard.scancode_current;    /* New value */
                if(xkeyboardQ)
                {
                    xQueueSend( xkeyboardQ, &keyboard.scancode_final, 0 );  /* Signal */
                }
            }
        }
        else
        {
            keyboard.scancode_last = keyboard.scancode_current;         /* Bounce */
        }
        keyboard.scancode_current = 0;              /* Clear current scan */
        keyboard.column_ndx = 0;                    /* Clear column index */
    }
    set_kbd_column(keyboard.column_ndx);            /* Turn on column */
}
static void set_kbd_column(unsigned int ndx)
{
    if(ndx < KBD_COL_TOTAL)
    {
        for(int i=0;i<KBD_COL_TOTAL;++i)
        {
            mcal_port_set_pin_low(KBD_COLconf[i].port, KBD_COLconf[i].pin);     /* Turn off all */
        }
        mcal_port_set_pin_high(KBD_COLconf[ndx].port, KBD_COLconf[ndx].pin);    /* Turn on ndx */
    }
}
