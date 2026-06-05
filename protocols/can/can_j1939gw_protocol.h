/*
 * can_j1939gw_protocol.h
 *
 *  Created on: 18 апр. 2022 г.
 *      Author: 038070
 */

#ifndef BSP_DBK12_TC234_CAN_J1939GW_PROTOCOL_H_
#define BSP_DBK12_TC234_CAN_J1939GW_PROTOCOL_H_

#include "can_protocol_detect.h"

int CAN_j1939GW_protocol_process(const can_message_t *can_message);
#endif /* BSP_DBK12_TC234_CAN_J1939GW_PROTOCOL_H_ */
