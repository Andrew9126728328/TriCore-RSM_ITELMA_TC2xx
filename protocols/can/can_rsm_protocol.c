/*
 * can_rsm_protocol.c
 *
 *  Created on: 18 апр. 2022 г.
 *      Author: 038070
 */
#include <stdint.h>
#include <stdlib.h>
#include "can_rsm_protocol.h"
#include "can_rsm_protocol_data.h"
#include "harvester.h"
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static int disassemble_rsm_id(const can_message_t *can_message);
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/*
 * CAN Rx rsm protocol parser
 * search for a can_message among rsm protocol
 */
int CAN_rsm_protocol_process(const can_message_t *can_message)
{
    int ret = ERR_NOT_FOUND;
    switch((can_message->canID >> 16) & 0xFF)
    {
        case CAN_J1939_PROP_PEER2PEER:                                  /* Proprietary j1939 message */
        {
            if(rsm_my_address == ((can_message->canID >>8) & 0xFF))     /* Is the destination address mine? */
            {
                ret = disassemble_rsm_id(can_message);                  /* Trying to parse */
                if(ERR_SUCCESS == ret)                                  /* If success */
                {
                    unsigned int signal = SIG_NONE;
                    switch(can_message->data16[RSM_ID_NDX])             /* Create the signal */
                    {
                    case RSM_ID_0x200:
                        signal = SIG_CAN_RX_RSM_P2P_0x200;
                        break;
                    case RSM_ID_0x201:
                        signal = SIG_CAN_RX_RSM_P2P_0x201;
                        break;
                    case RSM_ID_0x600:
                        signal = SIG_CAN_RX_RSM_P2P_0x600;
                        break;
                    default:
                        break;
                    }
                    send_signal(signal);                                /* Send it */
                }
            }
            break;
        }
        case CAN_J1939_PROP_BROADCAST:                                          /* Broadcast j1939 message */
        {
            if(((can_message->canID >> 8) & 0xFFFF) == CAN_J1939_RSM_BROADCAST) /* Is the RSM broadcast? */
            {
                ret = disassemble_rsm_id(can_message);                          /* Trying to parse */
                if(ERR_SUCCESS == ret) send_signal(SIG_CAN_RSM_BRC_RX);         /* Create and send the signal */
            }
            break;
        }
    }
    return ret;
}
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/*
 * Disassemble the can message in the rsm protocol rules
 */
static int disassemble_rsm_id(const can_message_t *can_message)
{
    int ret = ERR_NOT_FOUND;
    uint8_t     pdu_f = (can_message->canID >> 16) & 0xFF;
    uint8_t     pgn_sa = can_message->canID & 0xFF;
    for(unsigned int i=0;i<(sizeof(rx_pgn_list)/sizeof(rx_pgn_list[0]));++i)                /* Processing the table */
    {
        /* Looking for PDU format can_message, source address, RSM ID and RSM SPN not an empty list */
        if((pdu_f == rx_pgn_list[i].pdu_f) && (pgn_sa == rx_pgn_list[i].pgn_sa) && (can_message->data16[0] == rx_pgn_list[i].rsm_id) && (rx_pgn_list[i].rsm_spn_list))
        {
            uint64_t tmp64 = can_message->data64[0] >> 16;                                                                  /* Remove RSM ID */
            for(int j=0;rx_pgn_list[i].rsm_spn_list[j];++j)
            {
                switch(rx_pgn_list[i].rsm_spn_list[j]->size_of_value)
                {
                    case sizeof(uint8_t):
                    {
                        uint8_t tmp = (uint8_t)(tmp64 >> rx_pgn_list[i].rsm_spn_list[j]->pos_in_rsm_id);                       /* Prepare data */
                        uint8_t mask = (0xff >> (8*sizeof(uint8_t)-rx_pgn_list[i].rsm_spn_list[j]->size_in_rsm_id));           /* And mask */
                        *((uint8_t*)rx_pgn_list[i].rsm_spn_list[j]->value) = tmp & mask;                                       /* Write data to value */
                        ret = ERR_SUCCESS;
                        break;
                    }
                    case sizeof(uint16_t):
                    {
                        uint16_t tmp = (uint16_t)(tmp64 >> rx_pgn_list[i].rsm_spn_list[j]->pos_in_rsm_id);                     /* Prepare data */
                        uint16_t mask = (0xffff >> (8*sizeof(uint16_t)-rx_pgn_list[i].rsm_spn_list[j]->size_in_rsm_id));       /* And mask */
                        *((uint16_t*)rx_pgn_list[i].rsm_spn_list[j]->value) = tmp & mask;                                      /* Write data to value */
                        ret = ERR_SUCCESS;
                        break;
                    }
                    case sizeof(uint32_t):
                    {
                        uint32_t tmp = (uint32_t)(tmp64 >> rx_pgn_list[i].rsm_spn_list[j]->pos_in_rsm_id);                     /* Prepare data */
                        uint32_t mask = (0xffffffff >> (8*sizeof(uint32_t)-rx_pgn_list[i].rsm_spn_list[j]->size_in_rsm_id));   /* And mask */
                        *((uint32_t*)rx_pgn_list[i].rsm_spn_list[j]->value) = tmp & mask;                                      /* Write data to value */
                        ret = ERR_SUCCESS;
                        break;
                    }
                    default:
                        break;
                }
            }
        }
    }
    return ret;
}
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/*
 * Assemble the can message for the j1939 destination address and the RSM identifier in the rsm protocol rules
 */
int assemble_rsm_id(uint8_t pdu_da,uint16_t rsm_id,can_message_t *can_message)
{
    int ret = ERR_NOT_FOUND;
    for(unsigned int i=0;i<(sizeof(tx_pgn_list)/sizeof(tx_pgn_list[0]));++i)                /* Processing the table */
    {
        /* Looking for destination address, RSM ID */
        if((rsm_id == tx_pgn_list[i].rsm_id) && (pdu_da == tx_pgn_list[i].pgn_da))
        {
            can_message->canID = (tx_pgn_list[i].pdu_f << 16) | (tx_pgn_list[i].pgn_da << 8) | rsm_my_address;
            uint64_t tmp64 = 0 ;
            for(int j=0;tx_pgn_list[i].rsm_spn_list[j];++j)
            {
                switch(tx_pgn_list[i].rsm_spn_list[j]->size_of_value)
                {
                    case sizeof(uint8_t):
                    {
                        uint8_t mask = (0xff >> (8*sizeof(uint8_t)-tx_pgn_list[i].rsm_spn_list[j]->size_in_rsm_id));           /* And mask */
                        uint8_t tmp = *((uint8_t*)tx_pgn_list[i].rsm_spn_list[j]->value) & mask;                               /* Prepare data */
                        tmp64 |= (uint64_t)tmp << tx_pgn_list[i].rsm_spn_list[j]->pos_in_rsm_id;                               /* Store to RSM ID */
                        ret = ERR_SUCCESS;
                        break;
                    }
                    case sizeof(uint16_t):
                    {
                        uint16_t mask = (0xffff >> (8*sizeof(uint16_t)-tx_pgn_list[i].rsm_spn_list[j]->size_in_rsm_id));        /* And mask */
                        uint16_t tmp = *((uint16_t*)tx_pgn_list[i].rsm_spn_list[j]->value) & mask;                              /* Prepare data */
                        tmp64 |= (uint64_t)tmp << tx_pgn_list[i].rsm_spn_list[j]->pos_in_rsm_id;                                /* Store to RSM ID */
                        ret = ERR_SUCCESS;
                        break;
                    }
                    case sizeof(uint32_t):
                    {
                        uint32_t mask = (0xffffffff >> (8*sizeof(uint32_t)-tx_pgn_list[i].rsm_spn_list[j]->size_in_rsm_id));    /* And mask */
                        uint32_t tmp = *((uint32_t*)tx_pgn_list[i].rsm_spn_list[j]->value) & mask;                              /* Prepare data */
                        tmp64 |= (uint64_t)tmp << tx_pgn_list[i].rsm_spn_list[j]->pos_in_rsm_id;                                 /* Store to RSM ID */
                        ret = ERR_SUCCESS;
                        break;
                    }
                    default:
                        break;
                }
            }
            can_message->data64[0] = rsm_id | ((ret == ERR_SUCCESS)? (tmp64 << 16):0);                  /* Create CAN Message */
            can_message->dlc = 8;
            can_message->ext = TRUE;
        }
    }
    return ret;
}
uint8_t CRC8(const uint8_t *data,uint32_t length,uint8_t seed)
{
    uint8_t crc = seed;
    uint32_t i, j;
    for (i = 0; i < length; i++)
    {
        crc ^= data[i];
        for (j = 0; j < 8; j++)
        {
            if ((crc & 0x80) != 0)
                crc = (uint8_t)((crc << 1) ^ 0x31);
            else
                crc <<= 1;
        }
    }
    return crc;
}
