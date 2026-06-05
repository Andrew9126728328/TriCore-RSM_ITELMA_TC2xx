/*
 * sensor.h
 *
 *  Created on: 06 апр. 2020 г.
 *      Author: 038070
 */

#ifndef AINPUTS_H_
#define AINPUTS_H_

#include "drivers_HW_config.h"
#include "device_common.h"

/***************************************************************************************
 *
 * X macros for creating a list of measurement circuit
 *
 *                  MC_NAME             get()               factor 1    factor 2
 */
#define MC_XLIST(mc_xmacro) \
        mc_xmacro(  AI_UREF_2V5,        u5raw_get) \
        mc_xmacro(  AI_R,               ri_get) \
        mc_xmacro(  AI_DI,              di_get) \
        mc_xmacro(  AI_BTS723W_ST,      u5raw_get) \
        mc_xmacro(  AI_I_PWM,           ipwm_get) \
        mc_xmacro(  AI_CTRL_MINUS_G,    u5raw_get) \
        mc_xmacro(  AI_CTRL_MINUS_OL,   ctrl_minus_ol_get) \
        mc_xmacro(  AI_U5V,             u5_get) \
        mc_xmacro(  AI_IMON_5V,         imon_get) \
        mc_xmacro(  AI_U12V,            u12_get) \
        mc_xmacro(  AI_IMON_12V,        imon_get) \
        mc_xmacro(  AI_U24V,            u24_get) \
        mc_xmacro(  AI_TEMPER,          temper_get) \
        mc_xmacro(  AI_U6V,             u6_get) \
        mc_xmacro(  AI_NI,              ni_get)
/************************************************** Measurement circuit correction ***************************************/
typedef enum
{
#define mc_xmacro(name, get) name,
    MC_XLIST(mc_xmacro)
#undef mc_xmacro
}measurement_circuit_name_t;

typedef struct
{
	unsigned int ai_num;
	union
	{
		int 	int_value;
		float 	float_value;
	};
}ai_iocl_struct_t;
extern const Peripheral_Descriptor_t AI;	/* AIs device descriptor */
extern Peripheral_Descriptor_t* dd_AI;		/* AIs device descriptor pointer */

unsigned short read_ai_row(int _ai_nmb);
#endif /* AINPUTS_H_ */
