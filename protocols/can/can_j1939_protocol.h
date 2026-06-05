/*
 * can_j1939_protocol.h
 *
 *  Created on: 18 апр. 2022 г.
 *      Author: 038070
 */

#ifndef BSP_DBK12_TC234_CAN_J1939_PROTOCOL_H_
#define BSP_DBK12_TC234_CAN_J1939_PROTOCOL_H_

#include "can_protocol_detect.h"
#include "can_j1939_transport_protocol.h"

#define J1939_DTC_NUMB_MAX  (16U)
/* j1939 SPN type */
typedef struct
{
    const void        *value;           /* Pointer to variable */
    const uint8_t     size_of_value;    /* Size of variable */
    const uint8_t     pos_in_pgn;       /* Position in PGN (bits) */
    const uint8_t     size_in_pgn;      /* Size in PGN (bits) */
}j1939_spn_t;
/* j1939 PGN Rx type */
typedef struct
{
    const uint32_t    pgn;                  /* j1939 PGN */
    const j1939_spn_t **j1939_spn_list;     /* List of SPNs */
    const uint32_t    signal;               /* Send Signal */
}rx_j1939_pgn_t;
/* j1939 PGN Tx type */
typedef struct
{
    const uint32_t    pgn;                  /* j1939 PGN */
    const j1939_spn_t **j1939_spn_list;     /* List of SPNs */
}tx_j1939_pgn_t;
enum
{
    J1939_LS_PL   = 0,  /* Protect Lamp */
    J1939_LS_AWL  = 2,  /* Amber Warning Lamp */
    J1939_LS_RSL  = 4,  /* Red Stop Lamp */
    J1939_LS_MIL  = 6,  /* Malfunction Indicator Lamp */
};
enum
{
    J1939_LS_OFF   = 0, /* Lamp Dark */
    J1939_LS_ON    = 1, /* Lamp Light */
};
enum
{
    J1939_LS_FLASH_OFF   = 0,   /* Lamp Off */
    J1939_LS_FLASH_1HZ   = 1,   /* Lamp Flash 1 Hz */
    J1939_LS_FLASH_2HZ   = 2,   /* Lamp Flash 2 Hz */
    J1939_LS_FLASH_ON    = 3,   /* Lamp On */
};
typedef struct
{
    uint16_t    number;
    uint16_t    ls;
    uint32      j1939_dtc[J1939_DTC_NUMB_MAX];
    int (*lamp)();
    int (*dtc_add)();
    int (*dtc_clr)();
}j1939_dm_t;
/*
 * CAN Rx j1939 protocol parser
 * search for a can_message among pgn
 */
int CAN_j1939_protocol_process(const can_message_t *can_message);
/*
 * Assemble the can message for the j1939 pgn in the j1939 protocol rules
 */
int assemble_j1939_id(uint32_t pgn,can_message_t *can_message);

extern j1939_dm_t j1939_dm;
#endif /* BSP_DBK12_TC234_CAN_J1939_PROTOCOL_H_ */
