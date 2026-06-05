/*
 * rsm_can.c
 *
 *  Created on: 18 апр. 2022 г.
 *      Author: 038070
 */
#include <stdint.h>
#include <stdlib.h>
#include "can_protocol_detect.h"
#include "can_rsm_protocol.h"
#include "can_ccp_protocol.h"
#include "can_j1939_protocol.h"
#include "can_j1939gw_protocol.h"
#include "can_itelma_protocol.h"
#include "can_automatica_protocol.h"

extern const unsigned int rsm_my_address;                                       /* The address of this block in the CAN RSM network */
int (*CAN_rx_ext_callback)(const can_message_t *can_message) = NULL;
int (*CAN_rx_std_callback)(const can_message_t *can_message) = NULL;
/*
 * CAN Rx parser
 * searches for a can_message among all known protocols
 */
int CAN_protocol_detect(const can_message_t *can_message)
{
    int ret = ERR_NOT_FOUND;
    if(FALSE == can_message->ext)                                               /* CAN Standart message */
    {
        if(ERR_SUCCESS == CAN_itelma_protocol_process(can_message))             /* Itelma protocol parse */
        {
            ret = ERR_SUCCESS;
        }
        else if(NULL != CAN_rx_std_callback)                                    /* Nothing found, call user callback */
        {
            ret = CAN_rx_std_callback(can_message);
        }
    }
    else                                                                        /* CAN Extended message */
    {
        if(ERR_SUCCESS == CAN_rsm_protocol_process(can_message))                /* RSM ID protocol */
        {
            ret = ERR_SUCCESS;
        }
        else if(ERR_SUCCESS == CAN_j1939GW_protocol_process(can_message))       /* j1939 Gate Way */
        {
            ret = ERR_SUCCESS;
        }
        else if(ERR_SUCCESS == CAN_CCP_protocol_process(can_message))           /* CCP via j1939 */
        {
            ret = ERR_SUCCESS;
        }
        else if(ERR_SUCCESS == CAN_j1939_protocol_process(can_message))         /* j1939 */
        {
            ret = ERR_SUCCESS;
        }
        else if(ERR_SUCCESS == CAN_automatica_protocol_process(can_message))    /* Automatica protocol */
        {
            ret =  ERR_SUCCESS;
        }
        else if(NULL != CAN_rx_ext_callback)
        {
            ret = CAN_rx_ext_callback(can_message);                             /* Nothing found, call user callback */
        }
    }
    return ret;
}
