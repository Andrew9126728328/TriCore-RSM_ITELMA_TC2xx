/*
 * can_j1939_protocol.h
 *
 *  Created on: 27 мая 2022 г.
 *      Author: dt0064
 */
#include <stdint.h>
#include <stdlib.h>
#include "can_j1939_transport_protocol.h"


/**********************************************************************************************************/
uint8_t test_BC_string1[] = "TEST BROADCAST STRING 1";
uint8_t test_BC_string2[] = "TEST BROADCAST STRING 2";
uint8_t test_BC_string3[] = "TEST BROADCAST STRING 3";

void TEST_BAM()
{
	CAN_j1939_transport_protocol_dt_transmit_request(0xFF, 0xFEEC00, test_BC_string1, sizeof(test_BC_string1));
	CAN_j1939_transport_protocol_dt_transmit_request(0xFF, 0xFEEC00, test_BC_string2, sizeof(test_BC_string2));
	CAN_j1939_transport_protocol_dt_transmit_request(0xFF, 0xFEEC00, test_BC_string3, sizeof(test_BC_string3));
}
