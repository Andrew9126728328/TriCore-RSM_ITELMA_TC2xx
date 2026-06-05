/*
 * can_rsm_protocol.h
 *
 *  Created on: 18 апр. 2022 г.
 *      Author: 038070
 */

#ifndef BSP_DBK12_TC234_CAN_RSM_PROTOCOL_H_
#define BSP_DBK12_TC234_CAN_RSM_PROTOCOL_H_

#include "can_protocol_detect.h"

#define RSM_ID_NDX  (0)         /* Index of RSM identifier in message data can as uint16[4] */
/* RSM ID */
enum
{
    RSM_ID_0x100 = 0x100,
    RSM_ID_0x200 = 0x200,
    RSM_ID_0x201 = 0x201,
    RSM_ID_0x210 = 0x210,
    RSM_ID_0x300 = 0x300,
    RSM_ID_0x301 = 0x301,
    RSM_ID_0x400 = 0x400,
    RSM_ID_0x500 = 0x500,
    RSM_ID_0x501 = 0x501,
    RSM_ID_0x502 = 0x502,
    RSM_ID_0x503 = 0x503,
    RSM_ID_0x504 = 0x504,
    RSM_ID_0x505 = 0x505,
    RSM_ID_0x506 = 0x506,
    RSM_ID_0x507 = 0x507,
    RSM_ID_0x508 = 0x508,
    RSM_ID_0x520 = 0x520,
    RSM_ID_0x521 = 0x521,
    RSM_ID_0x522 = 0x522,
    RSM_ID_0x523 = 0x523,
    RSM_ID_0x600 = 0x600,
    RSM_ID_0x601 = 0x601,
    RSM_ID_0x602 = 0x602,
    RSM_ID_0x700 = 0x700,
    RSM_ID_0x701 = 0x701,
    RSM_ID_0x1000 = 0x1000,
};
/* RSM SPN type */
typedef struct
{
    const void        *value;           /* Pointer to variable */
    const uint8_t     size_of_value;    /* Size of variable */
    const uint8_t     pos_in_rsm_id;    /* Position in RSM ID (bits) */
    const uint8_t     size_in_rsm_id;   /* Size in RSM ID (bits) */
}rsm_spn_t;
/* RSM PGN Rx type */
typedef struct
{
    const uint8_t     pdu_f;            /* j1939 PDU format */
    const uint8_t     pgn_sa;           /* j1939 Source Address */
    const uint16_t    rsm_id;           /* RSM ID */
    const rsm_spn_t   **rsm_spn_list;   /* List of RSM SPNs */
}rx_rsm_pgn_t;
/* RSM PGN Tx type */
typedef struct
{
    const uint8_t     pdu_f;            /* j1939 PDU format */
    const uint8_t     pgn_da;           /* j1939 Destination Address */
    const uint16_t    rsm_id;           /* RSM ID */
    const rsm_spn_t   **rsm_spn_list;   /* List of RSM SPNs */
}tx_rsm_pgn_t;
/*
 * CAN Rx rsm protocol parser
 * search for a can_message among rsm protocol
 */
int CAN_rsm_protocol_process(const can_message_t *can_message);
/*
 * Assemble the can message for the j1939 destination address and the RSM identifier in the rsm protocol rules
 */
int assemble_rsm_id(uint8_t pdu_da,uint16_t rsm_id,can_message_t *can_message);

uint8_t CRC8(const uint8_t *data,uint32_t length,uint8_t seed);
#endif /* BSP_DBK12_TC234_CAN_RSM_PROTOCOL_H_ */
