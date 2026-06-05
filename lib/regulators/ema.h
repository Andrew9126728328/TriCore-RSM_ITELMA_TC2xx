/*
 * ema.h
 *
 *  Created on: 14 мая 2020 г.
 *      Author: 038070
 */
#include "applicationconfig.h"
#include "device_common.h"

#ifndef LIB_REGULATORS_EMA_H_
#define LIB_REGULATORS_EMA_H_

/****************************************************************************************
* Defines name and number of EMA filters  */
typedef enum
{
#if appConfBOARD == BRD_PU_TC212

#elif appConfBOARD == BRD_MKU_TC224

#elif appConfBOARD == BRD_DBK_TC234

#elif appConfBOARD == BRD_TCU_TC224
    EMA_PWM_CURR_1_1 = 0,
    EMA_PWM_CURR_1_2,
#endif
	EMA_INSTANCE_TOTAL
}ema_num_t;

typedef struct
{
	float *in;
	float *out;
	float alpha;				/* READ!!! http://we.easyelectronics.ru/Theory/chestno-prostoy-cifrovoy-filtr.html */
	void (*callback_out)(void);	/* Callback function on out */
	void (*callback_in)(void);	/* Callback function on in */
}ema_config_t;

typedef struct					/* Base EMA Structute */
{
	int (*init)(ema_num_t ema_number, ema_config_t *ema_config);	/* Initialization of EMA */
	int (*compute)(ema_num_t ema_number);							/* Step to compute new EMA out */
	int (*enable)(ema_num_t ema_number);							/* EMA On */
	int (*disable)(ema_num_t ema_number);							/* EMA Off */
	int (*set)(ema_num_t ema_number,float *from);					/* Set EMA Setpoint */
	int (*get)(ema_num_t ema_number,float *to);						/* Get EMA out */
}ema_t;
extern const ema_t rsm_ema;
#endif /* LIB_REGULATORS_EMA_H_ */
