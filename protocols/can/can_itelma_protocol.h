/*
 * can_itelma_protocol.h
 *
 *  Created on: 18 апр. 2022 г.
 *      Author: 038070
 */

#ifndef CAN_ITELMA_PROTOCOL_H_
#define CAN_ITELMA_PROTOCOL_H_

#include "can_protocol_detect.h"

#define CONST_CANId_DATA_REQ            (0x30c)
#define CONST_CANId_DATA_ANSW           (0x30d)
#define CONST_CANId_SupvCode_Req        (0x500)
#define CONST_CANId_SupvCode_Answ       (0x508)
#define CONST_CANId_CCP_REQ             (4U)
#define CONST_CANId_CCP_ANSW            (5U)

#define SupvCodeNdx                     (5U)

enum
{
    ITLM_STATE_JOB = 0,
    ITLM_STATE_CONNECTED,
    ITLM_STATE_RESET,
};
int CAN_itelma_protocol_process(const can_message_t *can_message);
#endif /* CAN_ITELMA_PROTOCOL_H_ */
