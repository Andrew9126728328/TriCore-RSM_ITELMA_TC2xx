/*
 * ni.h
 *
 *  Created on: 07 апр. 2020 г.
 *      Author: 038070
 */

#ifndef NI_H_
#define NI_H_
#include <stdint.h>
#include <stdbool.h>
#include "device_common.h"

enum
{
	NI_NONE,
	NI_INDUCTOR,
	NI_HALL
};
typedef struct
{
	float freq;
	uint32 pulses;
} NiData_t;

extern const Peripheral_Descriptor_t NI;	/* NIs device descriptor */
extern Peripheral_Descriptor_t* dd_NI;		/* NIs device descriptor pointer */
extern const Peripheral_Descriptor_t NI_AUX;    /* NI AUXs device descriptor */
extern Peripheral_Descriptor_t* dd_NI_aux;      /* NI AUXs device descriptor pointer */
#endif /* NI_H_ */
