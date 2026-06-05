/*
 * can_ccp_protocol.c
 *
 *  Created on: 18 апр. 2022 г.
 *      Author: 038070
 */
#include <stdint.h>
#include <stdlib.h>
#include "can_ccp_protocol.h"

int CAN_CCP_protocol_process(const can_message_t *can_message)
{
    int ret = ERR_NOT_FOUND;
    switch((can_message->canID >> 16) & 0xFF)
    {
        case CAN_J1939_CCP_CRO:
        {
        	// check self address
            if(rsm_my_address == ((can_message->canID >>8) & 0xFF))
            {
            	//check sender address
            	if((0xF9 == (can_message->canID & 0xFF))||\
            	   (0xFA == (can_message->canID & 0xFF)))
            	{
            		ret = vCCPCmdProcessor(can_message);	//ERR_SUCCESS;
               	}//end check sender address
            }//end check self address
            break;
        }
    }
    return ret;
}
