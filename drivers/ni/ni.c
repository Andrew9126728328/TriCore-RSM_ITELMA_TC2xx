/*
 * ni.c
 *
 *  Created on: 07 апр. 2020 г.
 *      Author: 038070
 */
#include <stdint.h>
#include <stdbool.h>
#include "bsp.h"

static unsigned int ni_init(const unsigned int ulFlags);
static unsigned int ni_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes);
static unsigned int ni_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes);
static unsigned int ni_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue);

Peripheral_Descriptor_t* dd_NI;		/* NIs device descriptor pointer */
const Peripheral_Descriptor_t NI =	/* NIs device descriptor */
{
		.signature = SIGN_NI,
		.open = ni_init,
		.read = ni_read,
		.write = ni_write,
		.ioctl = ni_ioctl
};
static unsigned int ni_aux_init(const unsigned int ulFlags);
static unsigned int ni_aux_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes);
static unsigned int ni_aux_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes);
static unsigned int ni_aux_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue);
Peripheral_Descriptor_t* dd_NI_aux;     /* NI AUXs device descriptor pointer */
const Peripheral_Descriptor_t NI_AUX =  /* NI AUXs device descriptor */
{
        .signature = SIGN_NI_AUX,
        .open = ni_aux_init,
        .read = ni_aux_read,
        .write = ni_aux_write,
        .ioctl = ni_aux_ioctl
};
static unsigned int ni_init(const unsigned int ulFlags)
{
    return mcal_ni_init(ulFlags);
}
static unsigned int ni_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes)
{
	int ret = ERR_DESCRIPTOR;
	if(Peripheral_Descriptor->signature == SIGN_NI)
	{
		ret = ERR_REQUEST;
		if((xBytes < NI_TOTAL) && (pvBuffer != NULLPTR))
		{
		    ret = mcal_ni_read(pvBuffer, xBytes);
		}
	}
	return ret;
}
static unsigned int ni_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes)
{
	int ret = ERR_DESCRIPTOR;
	if(Peripheral_Descriptor->signature == SIGN_NI)
	{
		ret = ERR_REQUEST;
		if(xBytes < NI_TOTAL)
		{
			ret = ERR_PARAMETER;
			switch((int)pvBuffer)				/* Command Descryption */
			{
			case NI_INDUCTOR:
			    mcal_port_set_pin_high(NIs[xBytes].pin_ctrl->port, NIs[xBytes].pin_ctrl->pinIndex);
				ret = ERR_SUCCESS;
				break;
			case NI_HALL:
			    mcal_port_set_pin_low(NIs[xBytes].pin_ctrl->port, NIs[xBytes].pin_ctrl->pinIndex);
				ret = ERR_SUCCESS;
				break;
			default:
				break;
			}
		}
	}
	return ret;
}
static unsigned int ni_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue)
{
	IFX_UNUSED_PARAMETER(pvValue);
	int ret = ERR_DESCRIPTOR;
	if(Peripheral_Descriptor->signature == SIGN_NI)
	{
		ret = ERR_PARAMETER;
		switch(ulRequest)
		{
		default:
			break;
		}
	}

	return ret;
}
static unsigned int ni_aux_init(const unsigned int ulFlags)
{
    return mcal_ni_aux_init(ulFlags);
}
static unsigned int ni_aux_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes)
{
    int ret = ERR_DESCRIPTOR;
    if(Peripheral_Descriptor->signature == SIGN_NI_AUX)
    {
        ret = ERR_REQUEST;
        if((xBytes < NI_AUX_TOTAL) && (pvBuffer != NULLPTR))
        {
            ret = mcal_ni_aux_read(pvBuffer, xBytes);
        }
    }
    return ret;
}
static unsigned int ni_aux_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes)
{
    int ret = ERR_DESCRIPTOR;
    if(Peripheral_Descriptor->signature == SIGN_NI_AUX)
    {
        ret = ERR_REQUEST;
        if(xBytes < NI_AUX_TOTAL)
        {
            ret = ERR_PARAMETER;
            switch((int)pvBuffer)               /* Command Descryption */
            {
            case NI_INDUCTOR:
                mcal_port_set_pin_high(NIs[xBytes].pin_ctrl->port, NIs[xBytes].pin_ctrl->pinIndex);
                ret = ERR_SUCCESS;
                break;
            case NI_HALL:
                mcal_port_set_pin_low(NIs[xBytes].pin_ctrl->port, NIs[xBytes].pin_ctrl->pinIndex);
                ret = ERR_SUCCESS;
                break;
            default:
                break;
            }
        }
    }
    return ret;
}
static unsigned int ni_aux_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue)
{
    IFX_UNUSED_PARAMETER(pvValue);
    int ret = ERR_DESCRIPTOR;
    if(Peripheral_Descriptor->signature == SIGN_NI_AUX)
    {
        ret = ERR_PARAMETER;
        switch(ulRequest)
        {
        default:
            break;
        }
    }

    return ret;
}
