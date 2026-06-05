/*
 * can_j1939_protocol.h
 *
 *  Created on: 27 мая 2022 г.
 *      Author: dt0064
 */
#ifndef CAN_J1939_TRANASPORT_PROTOCOL_H_
#define CAN_J1939_TRANASPORT_PROTOCOL_H_

#include "can_protocol_detect.h"
#include "can_j1939_protocol.h"
#include "j1939_tp_cb.h"

#if appConfBOARD == BRD_MKU_TC224

#define CAN_TP_PORT CAN_1

#elif appConfBOARD == BRD_PU_TC212

#define CAN_TP_PORT CAN_0

#elif appConfBOARD == BRD_TCU_TC224

#define CAN_TP_PORT CAN_1

#endif

#define TP_MAX_CONNECTIONS 	1

#define TP_REQUEST_TO_SEND	16
#define TP_CLEAR_TO_SEND	17
#define TP_END_OF_MESSAGE	19
#define TP_ABORT			255
#define TP_BROADCAST		32

#define TP_ABORT_ALREADY	1
#define TP_ABORT_SYSTEM_RES 2
#define TP_ABORT_TIMEOUT	3

#define TP_STATE_IDLE			0x00
#define TP_STATE_RTS			0x01
#define TP_STATE_CTS			0x02
#define TP_STATE_CTS_WAIT_HOLD  0x03
#define TP_STATE_CTS_WAIT       0x04
#define TP_STATE_EOM			0x05
#define TP_STATE_ABORT			0x06
#define TP_STATE_BAM			0x07
#define TP_STATE_CONNECTED		0x08
#define TP_STATE_B_CONNECTED	0x09

#define TP_SIG_NONE			0x00
#define TP_SIG_RTS			0x01
#define TP_SIG_BAM			0x02
#define TP_SIG_CTS			0x03
#define TP_SIG_EOM			0x04
#define TP_SIG_ABORT		0x05
#define TP_SIG_DATA			0x05

/*********************************************************************/
/* j1939 transport protocol state type */
typedef struct
{
	uint32_t pgn;
	uint8_t dest_address;
	uint16_t data_length;
	uint8_t data[1785];
}tp_queue_data;

/*********************************************************************/
/* j1939 transport protocol state type */
typedef struct
{
    uint8_t     state;
    uint16_t    size_of_bytes;
    uint8_t     max_pack_cts;
    uint8_t     pack_cts_counter;
    uint16_t    bytes_counter;
}j1939_tp_png_state_t;

/* j1939 PGN Rx type */
typedef struct
{
    uint8_t			  source_address;   /* j1939 source address */
    const uint32_t    pgn;              /* j1939 PGN */
    int (*rx_callback)(uint8_t *data, uint16_t *data_length);
    j1939_tp_png_state_t state;
}rx_tp_j1939_pgn_t;


typedef struct
{
    uint8_t			dest_address; /* j1939 destination address */
    const uint32_t  pgn;                  /* j1939 PGN */
    int (*tx_callback)(uint32_t pgn, uint8_t da);
    j1939_tp_png_state_t state;
}tx_tp_j1939_pgn_t;

int CAN_j1939_transport_protocol_dt_transmit_request(uint8_t dest_address, uint32_t pgn, uint8_t* data, uint16_t data_length);
void vTransportProtocolTask(void *pvParameters);
//uint8_t CAN_j1939_transport_protocol_dt_transmit(void);

int CAN_j1939_transport_protocol_ct_receive(const can_message_t *can_message);
int CAN_j1939_transport_protocol_dt_receive(const can_message_t *can_message);

void TEST_BAM();

#endif /* BSP_DBK12_TC234_CAN_J1939GW_PROTOCOL_H_ */
