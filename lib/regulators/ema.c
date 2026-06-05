/*
 * ema.c
 *
 *  Created on: 14 мая 2020 г.
 *      Author: 038070
 */
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "ema.h"

/* TRUE, FALSE symbol for Boolean types*/
#ifndef TRUE
#define TRUE        (1u)
#endif
#ifndef FALSE
#define FALSE       (0u)
#endif

typedef struct {
	// Input, output
	float * input; 			//!< Input in EMA
	float * output; 		//!< Output from EMA
	// Tuning parameters
	float Alpha;
	// Operation mode
	int enable; 				//!< Defines if the PID controller is enabled or disabled
	void (*callback_out)(void);
	void (*callback_in)(void);
}ema_instance_t;

static ema_instance_t ema_instance[EMA_INSTANCE_TOTAL];

static int ema_init(ema_num_t ema_number, ema_config_t *ema_config);
static int ema_compute(ema_num_t ema_number);
static int ema_enable(ema_num_t ema_number);
static int ema_disable(ema_num_t ema_number);
static int ema_set(ema_num_t ema_number,float *from);
static int ema_get(ema_num_t ema_number, float *to);
const ema_t rsm_ema =
{
		.init = ema_init, .compute = ema_compute, .enable = ema_enable, .disable = ema_disable, .set = ema_set, .get = ema_get,
};

static int ema_init(ema_num_t ema_number, ema_config_t *ema_config)
{
	int ret = ERR_METHOD;
	ema_instance_t *ptr_ema_instance = &ema_instance[ema_number];
	ptr_ema_instance->input = ema_config->in;											/* EMA in */
	ptr_ema_instance->output = ema_config->out;											/* EMA out */
	ptr_ema_instance->Alpha = ema_config->alpha;										/* READ!!! http://we.easyelectronics.ru/Theory/chestno-prostoy-cifrovoy-filtr.html */
	ptr_ema_instance->callback_out = ema_config->callback_out;							/* Set callback on end of EMA compute */
	ptr_ema_instance->callback_in = ema_config->callback_in;							/* Set callback on begin of EMA compute */
	ptr_ema_instance->enable = FALSE;
	ret = ERR_SUCCESS;
	return ret;
}
static int ema_compute(ema_num_t ema_number)
{
	int ret = ERR_NOT_INIT;
	ema_instance_t *ptr_ema_instance = &ema_instance[ema_number];
	if(ptr_ema_instance->enable == TRUE)
	{
		float out;
		if(ptr_ema_instance->callback_in != NULLPTR)
		{
			ptr_ema_instance->callback_in();
		}
		out = ptr_ema_instance->Alpha * (*(ptr_ema_instance->output)) + (1.0 - ptr_ema_instance->Alpha) * (*(ptr_ema_instance->input));
		*(ptr_ema_instance->output) = out;
		if(ptr_ema_instance->callback_out != NULLPTR)
		{
			ptr_ema_instance->callback_out();
		}
		ret = ERR_SUCCESS;
	}
	return ret;
}
static int ema_enable(ema_num_t ema_number)
{
	int ret = ERR_METHOD;
	ema_instance_t *ptr_ema_instance = &ema_instance[ema_number];
	ptr_ema_instance->enable = TRUE;
	ret = ERR_SUCCESS;
	return ret;
}
static int ema_disable(ema_num_t ema_number)
{
	int ret = ERR_METHOD;
	ema_instance_t *ptr_ema_instance = &ema_instance[ema_number];
	ptr_ema_instance->enable = FALSE;
	ret = ERR_SUCCESS;
	return ret;
}
static int ema_set(ema_num_t ema_number,float *from)
{
	int ret = ERR_NOT_INIT;
	ema_instance_t *ptr_ema_instance = &ema_instance[ema_number];
	if(ptr_ema_instance->enable == TRUE)
	{
		*(ptr_ema_instance->input) = *from;
		ret = ERR_SUCCESS;
	}
	return ret;
}
static int ema_get(ema_num_t ema_number, float *to)
{
	int ret = ERR_NOT_INIT;
	ema_instance_t *ptr_ema_instance = &ema_instance[ema_number];
	if(ptr_ema_instance->enable == TRUE)
	{
		*to = *(ptr_ema_instance->output);
		ret = ERR_SUCCESS;
	}
	return ret;
}
