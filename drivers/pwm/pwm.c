/*
 * inputs.c
 *
 *  Created on: 27 марта 2020 г.
 *      Author: 038070
 */
#include <stdlib.h>
#include <stdint.h>
#include "device_common.h"
#include "bsp.h"

/*********************************************************************************************************************/
/*-------------------------------------------------Global variables--------------------------------------------------*/
/*********************************************************************************************************************/
unsigned int pwm_frequency[PWM_TOTAL] =
{
#define pwm_xmacro(name, port,period,ainput) (unsigned int)period,
	PWM_XLIST(pwm_xmacro)
#undef pwm_xmacro
};
static unsigned int pwm_current[PWM_TOTAL] =
{
#define pwm_xmacro(name, port,period,ainput) (unsigned int)ainput,
	PWM_XLIST(pwm_xmacro)
#undef pwm_xmacro
};

Peripheral_Descriptor_t *dd_pwm = NULL;		/* PWM device descriptor pointer */

static unsigned int pwm_init(const unsigned int ulFlags);

static unsigned int pwm_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );


static unsigned int pwm_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );


static unsigned int pwm_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue );

const Peripheral_Descriptor_t PWM =	/* PWMm device descriptor */
{
		.signature = SIGN_PWM,
		.open = pwm_init,
		.read = pwm_read,
		.write = pwm_write,
		.ioctl = pwm_ioctl,
};
static unsigned int pwm_init(const unsigned int ulFlags)
{
	unsigned int ret = ERR_FAIL;
	switch (ulFlags)
	{
	case FLAG_NONE:
	    for(int i=0;i<PWM_TOTAL;++i)
	    {
	        mcal_initPwm(i);
	        mcal_setDutyCyclePWM(i,(uint32) 0);
	    }
	    ret = ERR_SUCCESS;
		break;
	default:
		break;
	}
	return ret;
}

static unsigned int pwm_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
	unsigned int ret = ERR_DESCRIPTOR;
	if(Peripheral_Descriptor->signature == PWM.signature)
	{
		ret = RSM_read(dd_AI,pvBuffer,pwm_current[xBytes]);
	}
	return ret;
}

static unsigned int pwm_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
	unsigned int ret = ERR_DESCRIPTOR;
	if(Peripheral_Descriptor->signature == PWM.signature)
	{
		ret = mcal_setDutyCyclePWM(xBytes,(uint32) pvBuffer);
	}
	return ret;
}

static unsigned int pwm_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue )
{
	unsigned int ret = ERR_SUCCESS;

	return ret;
}


/*********************************************************************************************************************/
/*--------------------------------------------Function Implementations-----------------------------------------------*/
/*********************************************************************************************************************/



