/*
 * can_automatica_protocol.h
 *
 *  Created on: 18 апр. 2022 г.
 *      Author: 038070
 */

#ifndef BSP_DBK12_TC234_CAN_AUTOMATICA_PROTOCOL_H_
#define BSP_DBK12_TC234_CAN_AUTOMATICA_PROTOCOL_H_

#include "can_protocol_detect.h"

int CAN_automatica_protocol_process(const can_message_t *can_message);
#endif /* BSP_DBK12_TC234_CAN_AUTOMATICA_PROTOCOL_H_ */
