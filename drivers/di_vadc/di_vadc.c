/*
 * di_vadc.c
 *
 *  Created on: 4 мая 2022 г.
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
#define DI_VADC_TIMER_TICK   pdMS_TO_TICKS(5)
typedef struct
{
    uint32_t    ai_ndx;
    float       threshold;
    float       hysteresis;
    bool        state;
}DIobj_t;

static unsigned int DI_vadc_init(const unsigned int ulFlags);
static unsigned int DI_vadc_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int DI_vadc_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int DI_vadc_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue );
static void vDI_vadcTimerCallBack(TimerHandle_t xTimer);

Peripheral_Descriptor_t* dd_DI_VADC = NULL;     /* DI mux device descriptor pointer */
static DIobj_t DIobj[DI_VADC_TOTAL];
static bool isOpened = FALSE;
static TimerHandle_t DI_vadcTimerHandle = NULL;

const Peripheral_Descriptor_t DI_VADC =  /* DI mux device descriptor */
{
        .signature = SIGN_DI_VADC,
        .open = DI_vadc_init,
        .read = DI_vadc_read,
        .write = DI_vadc_write,
        .ioctl = DI_vadc_ioctl
};


/*
 * Initialization for DI mux
 */
static unsigned int DI_vadc_init(const unsigned int ulFlags)
{
    unsigned int ret = ERR_NOT_INIT;
    if(!isOpened)
    {
        switch(ulFlags)
        {
            case FLAG_RTOS:
                DI_vadcTimerHandle     = xTimerCreate("DI_vadcTimer",DI_VADC_TIMER_TICK,pdTRUE,NULL,vDI_vadcTimerCallBack);
                if(DI_vadcTimerHandle != NULL)
                {
                    for(int i=0;i<DI_VADC_TOTAL;++i)
                    {
                        DIobj[i].ai_ndx     = DI_vadc_conf[i].ai_ndx;
                        DIobj[i].threshold  = DI_vadc_conf[i].threshold;
                        DIobj[i].hysteresis = (DI_vadc_conf[i].hysteresis <= 100.0)?DI_vadc_conf[i].hysteresis:100.0;
                        DIobj[i].state      = FALSE;
                    }
                    isOpened = TRUE;
                    xTimerStart(DI_vadcTimerHandle, 0);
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
static unsigned int DI_vadc_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
    int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == DI_VADC.signature) && isOpened)  /* Check descriptor */
    {
        ret = ERR_REQUEST;
        if((xBytes < DI_VADC_TOTAL) && (pvBuffer != NULLPTR))    /* check number */
        {
            uint8_t *out = pvBuffer;
            *out = (DIobj[xBytes].state)?1:0;    /* Read input */
            ret = ERR_SUCCESS;
        }
    }
    return ret;
}
static unsigned int DI_vadc_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
    unsigned int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == DI_VADC.signature) && isOpened)                  /* Check descriptor */
    {
        ret = ERR_REQUEST;
    }
    return ret;
}
static unsigned int DI_vadc_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue )
{
    IFX_UNUSED_PARAMETER(pvValue);
    unsigned int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == DI_VADC.signature) && isOpened)                  /* Check descriptor */
    {
        ret = ERR_REQUEST;
    }
    return ret;
}
static void vDI_vadcTimerCallBack(TimerHandle_t xTimer)
{
    IFX_UNUSED_PARAMETER(xTimer);
    for(int i=0;i<DI_VADC_TOTAL;++i)
    {
        float tmp;
        RSM_read(dd_AI, (void*)&tmp, DIobj[i].ai_ndx);
        float half_hysteresis = (DIobj[i].threshold * DIobj[i].hysteresis)/2/100.0;
        if(tmp >= (DIobj[i].threshold + half_hysteresis))
        {
            DIobj[i].state = FALSE;
        }
        else if(tmp <= (DIobj[i].threshold - half_hysteresis))
        {
            DIobj[i].state = TRUE;
        }
    }
}
