/*
 * can_j1939_protocol_data.h
 *
 *  Created on: 26 апр. 2022 г.
 *      Author: 038070
 */

#ifndef APPSW_BSP_PU_TC212_CAN_J1939_PROTOCOL_DATA_H_
#define APPSW_BSP_PU_TC212_CAN_J1939_PROTOCOL_DATA_H_

#include "j1939_tp_cb.h"

/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Rx RSM ID List */
static const rx_j1939_pgn_t j1939_rx_pgn_list[] =
{

};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Tx RSM ID List */
static const tx_j1939_pgn_t j1939_tx_pgn_list[] =
{

};

/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Rx transport protocol List */
static rx_tp_j1939_pgn_t rx_j1939_tp_list[]=
{
        /* source_address   pgn *callback *//*state size_of_bytes max_pack_cts pack_cts_counter bytes_counter*/
        {0, 0, NULL,{0}},
};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Tx transport protocol List */
static tx_tp_j1939_pgn_t tx_j1939_tp_list[]=
{
        /* dest_address pgn *//*state size_of_bytes max_pack_cts pack_cts_counter bytes_counter*/
		{ADDRESS_BRDCST, 0xfeec00, tp_test_cb, {0}},//test png
		{0, 0, NULL,{0}},
};
#endif /* APPSW_BSP_PU_TC212_CAN_J1939_PROTOCOL_DATA_H_ */
