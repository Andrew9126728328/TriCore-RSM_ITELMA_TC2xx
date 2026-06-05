/*
 * sensor.c
 *
 *  Created on: 06 апр. 2020 г.
 *      Author: 038070
 */
#include <stdlib.h>
#include <stdint.h>
#include "applicationconfig.h"
#include "ainputs.h"
#include "bsp.h"

#define ADC_SAMPLES		1			/* samples per one */
#define ADC_GAIN_NORM	(100)		/* ADC Gain Nomalization */
#define ADC_OFFSET_STEP	(1)
#define ADC_OFFSET_MAX	(20)
#define ADC_GAIN_STEP	(1)
#define ADC_GAIN_MAX	(ADC_GAIN_NORM/4)

typedef enum				/* Analog Inputs Calibration Parameters */
{
	AI_iocl_SET_OFFSET = 0,
	AI_iocl_SET_GAIN
}ai_iocl_t;
typedef struct
{
	int (*get)	(unsigned int ai_num, float *to);
	int	(*iocl)	(unsigned int ai_num,void * value, ai_iocl_t ai_iocl);
}ainput_t;

typedef struct
{
	int (*get)	(float *to);
}measurement_circuit_t;

static int u5raw_get            (float *to);
static int ri_get				(float *to);		/* R circuit correction, output in Ohm */
static int di_get				(float *to);		/* Circuit correction, output in Volt */
static int ni_get               (float *to);        /* Circuit correction, output in Volt */
static int ctrl_minus_ol_get	(float *to);		/* CTRL_MINUS_OL circuit correction, output in Volt */
static int u5_get               (float *to);        /* Circuit correction, output in 0-5 Volt */
static int u6_get               (float *to);        /* Circuit correction, output in 0-6 Volt */
static int u12_get              (float *to);        /* Circuit correction, output in 0-12 Volt */
static int u24_get              (float *to);        /* Circuit correction, output in 0-24 Volt */
static int imon_get             (float *to);        /* Circuit correction, output in Amper */
static int ipwm_get             (float *to);        /* Circuit correction, output in Amper */
static int temper_get           (float *to);        /* Circuit correction, output in degrees Celsius */
static const measurement_circuit_t measurement_circuit[] =
{
#define mc_xmacro(name, _get) {.get = _get},
    MC_XLIST(mc_xmacro)
#undef mc_xmacro
};
/************************************** Analog inputs ****************************************************************/
typedef struct
{
	volatile unsigned short *raw;
	measurement_circuit_name_t measurement_circuit;
	unsigned int utime;
}ai_t;
typedef struct
{
	int offset;
	int gain;
}ai_calibration_t;
static ai_calibration_t ai_calibration[AI_TOTAL] =
{
#define ai_xmacro(_name, _raw, _measurement_circuit, _utime) {.offset = 0,	.gain = ADC_GAIN_NORM},
	AI_XLIST(ai_xmacro)
#undef ai_xmacro
};
/*static*/ const ai_t ai[AI_TOTAL] =
{												/* get ADC raw from	  	measurement circuit */
#define ai_xmacro(_name, _raw, _measurement_circuit, _utime) {.raw = _raw, .measurement_circuit = _measurement_circuit , .utime = _utime},
	AI_XLIST(ai_xmacro)
#undef ai_xmacro
};
/************************************** Analog Input Read Function ******************************************/
static int ai_get_common(unsigned int ai_num,float *value)
{
	int ret = FALSE;
	if(ai_num < AI_TOTAL)
	{
		float tmp;
		float *out_value = value;
		int adc_resol;
		float adc_ref;

        adc_resol = VADC_RESOLUTION;
        adc_ref = VADC_REF_VOLTAGE;

		tmp  = (*ai[ai_num].raw)/ADC_SAMPLES;									/* On number of samples correction */

		tmp += ai_calibration[ai_num].offset;									/* Offset correction of ADC */
		tmp *= ai_calibration[ai_num].gain;										/* Gain correction of ADC */
		tmp /= ADC_GAIN_NORM;
		tmp *= adc_ref;
		tmp /= adc_resol;														/* To V */
		ret = measurement_circuit[ai[ai_num].measurement_circuit].get(&tmp);	/* Correction for the measuring circuit */
		if(ret == TRUE)
		{
			*out_value = tmp;
		}
	}
	return ret;
}
/************************************** Analog Input Calibration Function ******************************************/
/*
 * input:	number of ADC channel
 * 			value
 * 			iocl-parameter
 */
static int ai_iocl_common(unsigned int ai_num,void * value, ai_iocl_t ai_iocl)
{
	int ret = FALSE;
	if(ai_num < AI_TOTAL)
	{
		switch ((int)ai_iocl)
		{
		case AI_iocl_SET_OFFSET:						/* Set offset */
			ai_calibration[ai_num].offset = (int)value;
			ret = TRUE;
			break;
		case AI_iocl_SET_GAIN:							/* Set gain */
			ai_calibration[ai_num].gain = (int)value;
			ret = TRUE;
			break;
		default:
			break;
		}
	}
	return ret;
}
/************************************** Analog Input Object ******************************************/
const ainput_t ainput=
{
	.get = ai_get_common,	.iocl = ai_iocl_common,
};
/************************************************** Measurement circuit correction ***************************************/
/*
 * Normalization of Variables According To The Measurement Scheme
 */
static int u5raw_get(float *to)
{
    int ret = (*to)?TRUE:FALSE;
    return ret;
}
static int u_scaling(float *to, int rH, int rL)
{
    if(rL)
    {
        float tmp;
        tmp = *to * (rH + rL)/rL;
        *to = tmp;
    }
    return TRUE;
}
/***************************** RI ***************************************************/
#define RI_R    (1000)      /* Ohm */
#define RI_U    VADC_REF_VOLTAGE
static int ri_get(float *to)
{
	if(VADC_REF_VOLTAGE <= (*to))
	{
	    *to = 100000;
	}else if(*to <= 0.0f)
	{
	    *to = 0.0f;
	}else
	{
	    *to = RI_R/(RI_U/(*to) - 1);

	}
	return TRUE;
}
#define DI_RH    (1000)      /* Ohm */
#define DI_RL    (51000)     /* Ohm */
static int di_get(float *to)
{
    if(VADC_REF_VOLTAGE <= (*to))
    {
        *to = 6.0;
    }else if(*to <= 0.0f)
    {
        *to = 0.0f;
    }else
    {
        u_scaling(to,DI_RH,DI_RL);
    }
    return TRUE;
}
#define NI_RH    (100000)      /* Ohm */
#define NI_RL    (100000)      /* Ohm */
static int ni_get(float *to)
{
    if(VADC_REF_VOLTAGE <= (*to))
    {
        *to = 10.0;
    }else if(*to <= 0.0f)
    {
        *to = 0.0f;
    }else
    {
        u_scaling(to,NI_RH,NI_RL);
    }
    return TRUE;
}
/***************************** CTRL_MINUS_O ******************************************/
#define CTRL_MINUS_OL_RH   (100000)        /* Ohm */
#define CTRL_MINUS_OL_RL   (22600)         /* Ohm */
static int ctrl_minus_ol_get(float *to)
{
    if(*to <= 0.0f)
    {
        *to = 0.0f;
    }else
    {
        u_scaling(to,CTRL_MINUS_OL_RH,CTRL_MINUS_OL_RL);
    }
    return TRUE;
}
#define _5V_RH    (10000)      /* Ohm */
#define _5V_RL    (10000)      /* Ohm */
static int u5_get(float *to)
{
    if(*to <= 0.0f)
    {
        *to = 0.0f;
    }else
    {
        u_scaling(to,_5V_RH,_5V_RL);
    }
    return TRUE;
}
#define _12V_RH    (10000)      /* Ohm */
#define _12V_RL    (1000)       /* Ohm */
static int u12_get(float *to)
{
    if(*to <= 0.0f)
    {
        *to = 0.0f;
    }else
    {
        u_scaling(to,_12V_RH,_12V_RL);
    }
    return TRUE;
}
#define _24V_RH    (300000)      /* Ohm */
#define _24V_RL    (24900)       /* Ohm */
static int u24_get(float *to)
{
    if(*to <= 0.0f)
    {
        *to = 0.0f;
    }else
    {
        u_scaling(to,_24V_RH,_24V_RL);
    }
    return TRUE;
}
#define _6V_RH    (13300)      /* Ohm */
#define _6V_RL    (51100)       /* Ohm */
static int u6_get(float *to)
{
    if(*to <= 0.0f)
    {
        *to = 0.0f;
    }else
    {
        u_scaling(to,_6V_RH,_6V_RL);
    }
    return TRUE;
}
#define RMON    (24900)         /* Ohm */
#define IGAIN   (78.28)         /* uA/A */
static int imon_get(float *to)
{
    if(*to <= 0.0f)
    {
        *to = 0.0f;
    }else
    {
        *to = *to / RMON / IGAIN / 1.0e6;
    }
    return TRUE;
}
#define RSHUNT  (0.05)          /* Ohm */
#undef IGAIN
#define IGAIN   (20)            /* V/V */
static int ipwm_get(float *to)
{
    if(*to <= 0.0f)
    {
        *to = 0.0f;
    }else
    {
        *to = *to / IGAIN / RSHUNT;
    }
    return TRUE;
}
#define TEMP_OFFSET     (0.5)
#define TEMP_GAIN       (10.0e-3)
static int temper_get(float *to)
{
    *to = (*to - TEMP_OFFSET) / TEMP_GAIN;
    return TRUE;
}
/************************************** Analog inputs descriptors ***************************************************/
static unsigned int ai_init(const unsigned int ulFlags);
static unsigned int ai_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes);
static unsigned int ai_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes);
static unsigned int ai_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue);
Peripheral_Descriptor_t* dd_AI = NULL;			/* AIs device descriptor pointer */
const Peripheral_Descriptor_t AI =		/* AIs device descriptor */
{
		.signature = SIGN_AI,
		.open = ai_init,
		.read = ai_read,
		.write = ai_write,
		.ioctl = ai_ioctl
};
static unsigned int ai_init(const unsigned int ulFlags)
{
	IFX_UNUSED_PARAMETER(ulFlags);
	int ret = ERR_NOT_INIT;
	vadc_init((IfxVadc_Adc_Config*)&vadc_config);					/* Initialization of VADC through DMA */
	/* TODO: read offsets & gains from EEPROM and write to ai[] */
	ret = ERR_SUCCESS;
	return ret;
}
static unsigned int ai_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes)
{
	int ret = ERR_DESCRIPTOR;
	if(Peripheral_Descriptor->signature == SIGN_AI)
	{
		ret = ERR_REQUEST;
		if((xBytes < AI_TOTAL) && (pvBuffer != NULLPTR))
		{
			float *to = (float*)pvBuffer;
			ainput.get(xBytes,to);
			ret = ERR_SUCCESS;
		}
		else
		{
			ret = ERR_VALUE;
		}
	}
	return ret;
}
static unsigned int ai_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes)
{
	int ret = ERR_DESCRIPTOR;
	if(Peripheral_Descriptor->signature == SIGN_AI)
	{
		ret = ERR_REQUEST;
		if((xBytes < AI_TOTAL) && (pvBuffer != NULLPTR))
		{
			ret = ERR_SUCCESS;
		}
	}
	return ret;
}
static unsigned int ai_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue)
{
	int ret = ERR_DESCRIPTOR;
	if(Peripheral_Descriptor->signature == SIGN_AI)
	{
		ai_iocl_struct_t *ai_iocl = (ai_iocl_struct_t*)pvValue;
		if(ai_iocl->ai_num < AI_TOTAL)
		{
			switch (ulRequest)
			{
			case ioctlAI_OFFSET_INC:
				if(ai_calibration[ai_iocl->ai_num].offset < ADC_OFFSET_MAX)
				{
					ai_calibration[ai_iocl->ai_num].offset += ADC_OFFSET_STEP;
				}
				ret = ERR_SUCCESS;
				break;
			case ioctlAI_OFFSET_DEC:
				if(ai_calibration[ai_iocl->ai_num].offset > (-ADC_OFFSET_MAX))
				{
					ai_calibration[ai_iocl->ai_num].offset -= ADC_OFFSET_STEP;
				}
				ret = ERR_SUCCESS;
				break;
			case ioctlAI_GAINT_INC:
				if(ai_calibration[ai_iocl->ai_num].gain < (ADC_GAIN_NORM + ADC_GAIN_MAX))
				{
					ai_calibration[ai_iocl->ai_num].gain += ADC_GAIN_STEP;
				}
				ret = ERR_SUCCESS;
				break;
			case ioctlAI_GAINT_DEC:
				if(ai_calibration[ai_iocl->ai_num].gain > (ADC_GAIN_NORM - ADC_GAIN_MAX))
				{
					ai_calibration[ai_iocl->ai_num].gain -= ADC_GAIN_STEP;
				}
				ret = ERR_SUCCESS;
				break;
			case ioctlAI_UTIME_READ:
			    ai_iocl->int_value = (int)ai[ai_iocl->ai_num].utime;
			    break;
            case ioctlAI_MES_CIR__READ:
                ai_iocl->int_value = (int)ai[ai_iocl->ai_num].measurement_circuit;
                break;
			default:
				ret = ERR_PARAMETER;
				break;
			}
		}
	}
	return ret;
}
