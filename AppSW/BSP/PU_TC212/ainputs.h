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
