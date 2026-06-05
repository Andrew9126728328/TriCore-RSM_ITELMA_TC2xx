/*
 * keyboard.h
 *
 *  Created on: 5 апр. 2022 г.
 *      Author: 038070
 */

#ifndef APPSW_BSP_PU_TC212_KEYBOARD_H_
#define APPSW_BSP_PU_TC212_KEYBOARD_H_

#include <stdint.h>
#include <stdbool.h>
#include "device_common.h"
#include "FreeRTOS.h"
#include "queue.h"

enum {
	KBD_S6 = 0, KBD_S5, KBD_S4,	KBD_S3,	KBD_S2, KBD_S1,
	KBD_S12, KBD_S11, KBD_S10, KBD_S9, KBD_S8, KBD_S7,
	KBD_S18, KBD_S17, KBD_S16, KBD_S15, KBD_S14, KBD_S13,
	KBD_S24, KBD_S23, KBD_S22, KBD_S21, KBD_S20, KBD_S19,
	KBD_ERR, KBD_S29, KBD_S28, KBD_S27, KBD_S26, KBD_S25,
	KBD_TOTAL
};

extern const Peripheral_Descriptor_t KBD;    /* KeyBoard device descriptor */
extern Peripheral_Descriptor_t* dd_KBD;      /* KeyBoard device descriptor pointer */
extern QueueHandle_t xkeyboardQ;             /* KeyBoard Queue */

#endif /* APPSW_BSP_PU_TC212_KEYBOARD_H_ */
