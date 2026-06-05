/*
 * di_mux.c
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
#define DI_MUX_TIMER_TICK   pdMS_TO_TICKS(15)

static unsigned int DI_mux_init(const unsigned int ulFlags);
static unsigned int DI_mux_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int DI_mux_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int DI_mux_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue );
static void vDI_muxTimerCallBack(TimerHandle_t xTimer);
static void set_dmux(int _channel);

Peripheral_Descriptor_t* dd_DI_MUX = NULL;     /* DI mux device descriptor pointer */
static bool isOpened = FALSE;
static volatile int mux_channel;
static TimerHandle_t DI_muxTimerHandle = NULL;

const Peripheral_Descriptor_t DI_MUX =  /* DI mux device descriptor */
{
        .signature = SIGN_DI_MUX,
        .open = DI_mux_init,
        .read = DI_mux_read,
        .write = DI_mux_write,
        .ioctl = DI_mux_ioctl
};


/*
 * Initialization for DI mux
 */
static unsigned int DI_mux_init(const unsigned int ulFlags)
{
    unsigned int ret = ERR_NOT_INIT;
    if(!isOpened)
    {
        switch(ulFlags)
        {
            case FLAG_RTOS:
                DI_muxTimerHandle     = xTimerCreate("DI_muxTimer",DI_MUX_TIMER_TICK,pdTRUE,NULL,vDI_muxTimerCallBack);
                if(DI_muxTimerHandle != NULL)
                {
                    pu_data.inputs.di_mux = 0;
                    mux_channel = 0;
                    for(int i=0;i<DMUX_TOTAL;++i)
                    {
                    	mcal_port_set_pin_mode_input_pull_up(DMUXconf[i].port, DMUXconf[i].pin);
                    }
                    set_dmux(mux_channel);
                    isOpened = TRUE;
                    xTimerStart(DI_muxTimerHandle, 0);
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
static unsigned int DI_mux_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
    int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == DI_MUX.signature) && isOpened)  /* Check descriptor */
    {
        ret = ERR_REQUEST;
        if((xBytes < DI_MUX_TOTAL) && (pvBuffer != NULLPTR))    /* check number */
        {
            bool *out = pvBuffer;
            *out = (pu_data.inputs.di_mux & (1<<(DI_mux_conf[xBytes].mux*8 + DI_mux_conf[xBytes].chn)))?TRUE:FALSE;
            ret = ERR_SUCCESS;
        }
    }
    return ret;
}
static unsigned int DI_mux_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
    unsigned int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == DI_MUX.signature) && isOpened)                  /* Check descriptor */
    {
        ret = ERR_REQUEST;
    }
    return ret;
}
static unsigned int DI_mux_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue )
{
    IFX_UNUSED_PARAMETER(pvValue);
    unsigned int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == DI_MUX.signature) && isOpened)                  /* Check descriptor */
    {
        ret = ERR_REQUEST;
    }
    return ret;
}
static void vDI_muxTimerCallBack(TimerHandle_t xTimer)
{
    IFX_UNUSED_PARAMETER(xTimer);
    for(int i=0;i<DMUX_TOTAL;++i)
    {
        bool state = mcal_port_get_pin_state(DMUXconf[i].port, DMUXconf[i].pin);
        if(state)
        {
            pu_data.inputs.di_mux |= (1<<(i*8 + mux_channel));
        }else
        {
            pu_data.inputs.di_mux &= ~(1<<(i*8 + mux_channel));
        }
    }
    mux_channel = (mux_channel + 1) & 0x07;
    set_dmux(mux_channel);
}
static void set_dmux(int _channel)
{
    struct
    {
        int dmux_0;
        int dmux_1;
        int dmux_2;
    }const dmux_scan_table[] =
    {
            {DO_OFF,    DO_OFF,     DO_OFF},
            {DO_ON,     DO_OFF,     DO_OFF},
            {DO_OFF,    DO_ON,      DO_OFF},
            {DO_ON,     DO_ON,      DO_OFF},
            {DO_OFF,    DO_OFF,     DO_ON},
            {DO_ON,     DO_OFF,     DO_ON},
            {DO_OFF,    DO_ON,      DO_ON},
            {DO_ON,     DO_ON,      DO_ON},
    };
    RSM_write(dd_DO,(void*)dmux_scan_table[_channel].dmux_0,MUX_CTRLA_DO);
    RSM_write(dd_DO,(void*)dmux_scan_table[_channel].dmux_1,MUX_CTRLB_DO);
    RSM_write(dd_DO,(void*)dmux_scan_table[_channel].dmux_2,MUX_CTRLC_DO);
}
