/*
 * do.c
 *
 *  Created on: 28 марта 2020 г.
 *      Author: 038070
 */
#include <stdint.h>
#include <stdbool.h>
#include "bsp.h"


static unsigned int DO_init(const unsigned int ulFlags);
static unsigned int DO_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int DO_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int DO_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue );


Peripheral_Descriptor_t* dd_DO;		/* DOs device descriptor pointer */
static bool isOpened = FALSE;


const Peripheral_Descriptor_t DO =	/* DOs device descriptor */
{
		.signature = SIGN_DO,
		.open = DO_init,
		.read = DO_read,
		.write = DO_write,
		.ioctl = DO_ioctl
};

/*
 * Initialization for DO ports
 */
static unsigned int DO_init(const unsigned int ulFlags)
{
	unsigned int ret = ERR_NOT_INIT;
	if(!isOpened)
	{
        switch(ulFlags)
        {
            case FLAG_NONE:
                for(unsigned int i = 0; i < DO_TOTAL; ++i) /* For each item in DOs[] */
                {
                    (!DOconf[i].inv)? mcal_port_set_pin_low(DOconf[i].port, DOconf[i].pin):mcal_port_set_pin_high(DOconf[i].port, DOconf[i].pin);
                    mcal_port_set_pin_mode_pushpull(DOconf[i].port, DOconf[i].pin);
                }
                ret = ERR_SUCCESS;
                isOpened = TRUE;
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
static unsigned int DO_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
	int ret = ERR_DESCRIPTOR;
	if((Peripheral_Descriptor->signature == DO.signature) && isOpened)	/* Check descriptor */
	{
		ret = ERR_REQUEST;
		if((xBytes < DO_TOTAL) && (pvBuffer != NULLPTR))	/* check number */
		{
			bool *out = pvBuffer;
			*out = mcal_port_get_pin_state(DOconf[xBytes].port, DOconf[xBytes].pin);
			ret = ERR_SUCCESS;
		}
	}
	return ret;
}
/*
 * On/Off DO routine
 * in: descriptor, command, port
 * example:
 * RSM_write(dd_DO,(void*)DO_TOGGLE,GLOBAL_CAN_SD);
 */
static unsigned int DO_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
	unsigned int ret = ERR_DESCRIPTOR;
	if((Peripheral_Descriptor->signature == DO.signature) && isOpened)					/* Check descriptor */
	{
		if(xBytes < DO_TOTAL)												/* check number */
		{
			switch((int)pvBuffer)											/* Command Decryption */
			{
			case DO_ON:
				(!DOconf[xBytes].inv)? mcal_port_set_pin_high(DOconf[xBytes].port, DOconf[xBytes].pin):mcal_port_set_pin_low(DOconf[xBytes].port, DOconf[xBytes].pin);     /* DO On */
				ret = ERR_SUCCESS;
				break;
			case DO_OFF:
				(!DOconf[xBytes].inv)? mcal_port_set_pin_low(DOconf[xBytes].port, DOconf[xBytes].pin):mcal_port_set_pin_high(DOconf[xBytes].port, DOconf[xBytes].pin);     /* DO Off */
				ret = ERR_SUCCESS;
				break;
			case DO_ON_ALL:
				for(unsigned int i = 0; i < DO_TOTAL; ++i)							/* All DOs is On */
				{
					(!DOconf[i].inv)? mcal_port_set_pin_high(DOconf[xBytes].port, DOconf[xBytes].pin):mcal_port_set_pin_low(DOconf[i].port, DOconf[i].pin);
				}
				ret = ERR_SUCCESS;
				break;
			case DO_TOGGLE:
			    mcal_port_toggle_pin(DOconf[xBytes].port, DOconf[xBytes].pin);									/* DO Toggle */
				ret = ERR_SUCCESS;
				break;
			case DO_OFF_ALL:
				for(unsigned int i = 0; i < DO_TOTAL; ++i)							/* All DOs is Off */
				{
					(!DOconf[i].inv)? mcal_port_set_pin_low(DOconf[i].port, DOconf[i].pin):mcal_port_set_pin_high(DOconf[i].port, DOconf[i].pin);
				}
				ret = ERR_SUCCESS;
				break;
			default:
				ret = ERR_PARAMETER;
				break;
			}
		}
	}
	return ret;
}
static unsigned int DO_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue )
{
	IFX_UNUSED_PARAMETER(pvValue);
	unsigned int ret = ERR_DESCRIPTOR;
	if((Peripheral_Descriptor->signature == DO.signature) && isOpened)					/* Check descriptor */
	{
		ret = ERR_PARAMETER;
		do_iocl_config_t *do_iocl_config = (do_iocl_config_t*)pvValue;
		switch(ulRequest)
		{
		case ioctlREQ_OPENED:
		    do_iocl_config->isOpened = isOpened;
            ret = ERR_SUCCESS;
			break;
		case ioctlSET_TRISTATE:
			mcal_port_set_pin_mode_input_no_pull(DOconf[do_iocl_config->ndx].port, DOconf[do_iocl_config->ndx].pin);
            ret = ERR_SUCCESS;
            break;
		case ioctlSET_OUTPUT:
			mcal_port_set_pin_mode_pushpull(DOconf[do_iocl_config->ndx].port, DOconf[do_iocl_config->ndx].pin);
            ret = ERR_SUCCESS;
            break;
		default:
			break;
		}
	}
	return ret;
}
