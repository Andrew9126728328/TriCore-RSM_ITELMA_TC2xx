/*
 * can_itelma_protocol.c
 *
 *  Created on: 18 апр. 2022 г.
 *      Author: 038070
 */
#include <stdint.h>
#include <stdlib.h>
#include "can_itelma_protocol.h"

static uint8_t CANM_SupvCode_data = 0U;
static uint8_t state = ITLM_STATE_JOB;
can_message_t tx_can_message;

static void itelma_data_req(void);

int CAN_itelma_protocol_process(const can_message_t *can_message)
{
    int ret = ERR_NOT_FOUND;
    switch(can_message->canID)
    {
#if appConfBOARD == BRD_TCU_TC224
        case CONST_CANId_DATA_REQ:
        {
            itelma_data_req();
            tx_can_message.canID = CONST_CANId_DATA_ANSW;
            tx_can_message.rtr = FALSE;
            tx_can_message.ext = TRUE;
            tx_can_message.dlc = 8;
            tx_can_message.data8[0] = can_message->data8[0];
            tx_can_message.data8[1] = can_message->data8[1];
            tx_can_message.data8[2] = 0x30;
            tx_can_message.data8[3] = 0x30;
            tx_can_message.data8[4] = 0x30;
            tx_can_message.data8[5] = 0x30;
            tx_can_message.data8[6] = 0;
            tx_can_message.data8[7] = 0;
            RSM_write(dd_CAN, (void*)&tx_can_message, CAN_1);
            break;
        }
        case CONST_CANId_SupvCode_Req:
        {
            CANM_SupvCode_data = can_message->data8[SupvCodeNdx];
            tx_can_message.canID = CONST_CANId_SupvCode_Answ;
            tx_can_message.rtr = FALSE;
            tx_can_message.ext = TRUE;
            tx_can_message.dlc = 8;
            tx_can_message.data64[0] = 0;
            tx_can_message.data8[SupvCodeNdx] = CANM_SupvCode_data;
            RSM_write(dd_CAN, (void*)&tx_can_message, CAN_1);
            break;
        }
        case CONST_CANId_CCP_REQ:
        {
            tx_can_message.canID = CONST_CANId_CCP_ANSW;
            tx_can_message.rtr = FALSE;
            tx_can_message.ext = TRUE;
            tx_can_message.dlc = 8;
            tx_can_message.data64[0] = 0;
            tx_can_message.data8[0] = 0xff;
            tx_can_message.data8[2] = can_message->data8[1];
            if(CANM_SupvCode_data & 0x01)
            {
                switch(can_message->data8[0])
                {
                    case 0x01:
                        state = ITLM_STATE_CONNECTED;
                        break;
                    case 0x05:
                        if(state == ITLM_STATE_CONNECTED)
                        {
                            DFlash(0,0,0);
                            Software_reset();
                        }
                        else
                        {
                            tx_can_message.data8[1] = (0x33U);
                        }
                        break;
                    default:
                        state = ITLM_STATE_JOB;
                        break;
                }
            }
            RSM_write(dd_CAN, (void*)&tx_can_message, CAN_1);
            break;
        }
#endif
        default:
            state = ITLM_STATE_JOB;
            break;
    }

    return ret;
}
static void itelma_data_req(void)
{

}
