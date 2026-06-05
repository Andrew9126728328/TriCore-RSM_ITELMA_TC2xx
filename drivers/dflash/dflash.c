/*
 * dflash.c
 *
 *  Created on: 23 θών. 2022 γ.
 *      Author: 038070
 */
#include <stdint.h>
#include <stdbool.h>
#include "bsp.h"


static unsigned int DFLASH_init(const unsigned int ulFlags);
static unsigned int DFLASH_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int DFLASH_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int DFLASH_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue );


Peripheral_Descriptor_t* dd_DFLASH;     /* DFLASH device descriptor pointer */
static bool isOpened = FALSE;
static SemaphoreHandle_t xDflashGuardMutex = NULL;

const Peripheral_Descriptor_t DFLASH =  /* DFLASH device descriptor */
{
        .signature = SIGN_DFLASH,
        .open = DFLASH_init,
        .read = DFLASH_read,
        .write = DFLASH_write,
        .ioctl = DFLASH_ioctl
};

/*
 * Initialization for DFLASH
 */
static unsigned int DFLASH_init(const unsigned int ulFlags)
{
    unsigned int ret = ERR_NOT_INIT;
    if(!isOpened)
    {
        switch(ulFlags)
        {
            case FLAG_RTOS:
                xDflashGuardMutex = xSemaphoreCreateMutex();
                if(NULL != xDflashGuardMutex)
                {
                    ret = ERR_SUCCESS;
                    isOpened = TRUE;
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
static unsigned int DFLASH_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
    int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == DFLASH.signature) && isOpened)  /* Check descriptor */
    {
        if(xDflashGuardMutex != NULL)
        {
            xSemaphoreTake(xDflashGuardMutex, portMAX_DELAY);       //mutex lock
        }
        unsigned int address = xBytes;
        long long *value = (long long*)pvBuffer;
        *value = dflash_cell_read(address);
        if(xDflashGuardMutex != NULL)
        {
            xSemaphoreGive(xDflashGuardMutex);                      //mutex unlock
        }
    }
    return ret;
}

static unsigned int DFLASH_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
    unsigned int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == DFLASH.signature) && isOpened)                  /* Check descriptor */
    {
        if(xDflashGuardMutex != NULL)
        {
            xSemaphoreTake(xDflashGuardMutex, portMAX_DELAY);       //mutex lock
        }
        unsigned int address = xBytes;
        long long value = *((long long*)pvBuffer);
        dflash_programm(address,value);
        if(xDflashGuardMutex != NULL)
        {
            xSemaphoreGive(xDflashGuardMutex);                      //mutex unlock
        }
    }
    return ret;
}
static unsigned int DFLASH_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue )
{
    IFX_UNUSED_PARAMETER(pvValue);
    unsigned int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == DFLASH.signature) && isOpened)                  /* Check descriptor */
    {
        ret = ERR_PARAMETER;
        switch(ulRequest)
        {
            case ioctlERASE:
                if(xDflashGuardMutex != NULL)
                {
                    xSemaphoreTake(xDflashGuardMutex, portMAX_DELAY);       //mutex lock
                }
                dfash_erase((unsigned int)pvValue,1);
                if(xDflashGuardMutex != NULL)
                {
                    xSemaphoreGive(xDflashGuardMutex);                      //mutex unlock
                }
                ret = ERR_SUCCESS;
                break;
            default:
                break;
        }
    }
    return ret;
}


