/*
 * inputs.h
 *
 *  Created on: 27 марта 2020 г.
 *      Author: 038070
 */

#ifndef PWM_H_
#define PWM_H_
#include <stdint.h>
#include <stdbool.h>
#include "device_common.h"


extern Peripheral_Descriptor_t* dd_pwm;		/* pwm device descriptor pointer */
extern const Peripheral_Descriptor_t PWM;	/* pwm device descriptor */

void fadeLED(const unsigned int);
typedef struct
{
	unsigned int pwm_num;
	drv_flag_t freq_flag;
}pwm_config_t;
#endif /* PWM_H_ */
