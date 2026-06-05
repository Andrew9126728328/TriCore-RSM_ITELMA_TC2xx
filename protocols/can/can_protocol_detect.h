/*
 * rsm_can.h
 *
 *  Created on: 18 апр. 2022 г.
 *      Author: 038070
 */

#ifndef BSP_DBK12_TC234_CAN_PROTOCOL_DETECT_H_
#define BSP_DBK12_TC234_CAN_PROTOCOL_DETECT_H_

#include "bsp.h"
#include "harvester.h"

/* RSM CAN Network addresses */
enum
{
    ADDRESS_ENG_1               = 0x00,     /* Engine #1. Table B2 J1939 Preferred Addresses */
    ADDRESS_BRCST_RSM           = 0x52,     /* Proprietary Broadcast RSM PGN */
    ADDRESS_TCU_2               = 0x04,     /* TCU #2. Table B2 J1939 Preferred Addresses */
    ADDRESS_PU                  = 0xE1,     /* Remote Control main */
    ADDRESS_MKU                 = 0xE3,     /* VCU main */
    ADDRESS_DBK                 = 0xED,     /* Display main */
    ADDRESS_HMI                 = 0xF5,     /* HMI terminal main */
    ADDRESS_ENG_CTRL            = 0xF6,     /* Engine Operator Control */
    ADDRESS_CAB_CNTRLR_PRIM     = 0x31,     /* Cab Controller Primary. Table B2 J1939 Preferred Addresses */
    ADDRESS_BRDCST              = 0xFF,     /* Broadcast Address. Table B2 J1939 Preferred Addresses */
};
/* j1939 PGN on RSM CAN network */
enum
{
    J1939_PGN_0000F6  = 0x0000f6,       /* Set engine speed */
    J1939_PGN_F00300  = 0xf00300,       /* Engine load */
    J1939_PGN_F00400  = 0xf00400,       /* Engine speed */
    J1939_PGN_FEE500  = 0xfee500,       /* Engine operation time */
    J1939_PGN_FEE900  = 0xfee900,       /* Fuel used total */
    J1939_PGN_FEEE00  = 0xfeee00,       /* Coolant temperature */
    J1939_PGN_FEEF00  = 0xfeef00,       /* Oil pressure */
    J1939_PGN_FEF200  = 0xfef200,       /* Fuel rate */
    J1939_PGN_FF40CF  = 0xff40cf,       /* Joystick keys */
    J1939_PGN_FED904  = 0xfed904,       /* Joystick position */
    J1939_PGN_EF0431  = 0xef0431,       /* Command to TCU */
    J1939_PGN_FECA04  = 0xfeca04,       /* DM1 from TCU */
    J1939_PGN_FEDA04  = 0xfeda04,       /* J1939_SW_ID_X from TCU */
};
/* j1939 priority */
enum
{
    CAN_J1939_PRIO_0 = 0,
    CAN_J1939_PRIO_1 = 1,
    CAN_J1939_PRIO_2 = 2,
    CAN_J1939_PRIO_3 = 3,
    CAN_J1939_PRIO_4 = 4,
    CAN_J1939_PRIO_5 = 5,
    CAN_J1939_PRIO_6 = 6,
    CAN_J1939_PRIO_7 = 7,
};
#define SET_CAN_J1939_PRIO(x)  (x << 26)        /* j1939 priority -> CAN ID */

#define CAN_J1939_REQUEST           0xEA
#define CAN_J1939_ACNOWLEDG         0xE8
#define CAN_J1939_TP_BAM_RTS_CTS    0xEC
#define CAN_J1939_TP_DAT            0xEB
#define CAN_J1939_ADDRESS_CLAIM     0xEE
#define CAN_J1939_ADDRESS_COMMAND   0xFE
#define CAN_J1939_CCP_CRO           0x8C
#define CAN_J1939_CCP_DTO           0x8B
#define CAN_J1939_PROP_PEER2PEER    0xEF
#define CAN_J1939_PROP_BROADCAST    0xFF

#define CAN_J1939_RSM_BROADCAST     0xFF52

extern int (*CAN_rx_ext_callback)(const can_message_t *can_message);
extern int (*CAN_rx_std_callback)(const can_message_t *can_message);
extern const unsigned int rsm_my_address;
/*
 * CAN Rx parser
 * searches for a can_message among all known protocols
 */
int CAN_protocol_detect(const can_message_t *can_message);
#endif /* BSP_DBK12_TC234_CAN_PROTOCOL_DETECT_H_ */
