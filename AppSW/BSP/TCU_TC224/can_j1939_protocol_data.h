/*
 * CAN_j1939_protocol_data.h
 *
 *  Created on: 26 апр. 2022 г.
 *      Author: 038070
 */

#ifndef APPSW_BSP_MKU_TC224_CAN_J1939_PROTOCOL_DATA_H_
#define APPSW_BSP_MKU_TC224_CAN_J1939_PROTOCOL_DATA_H_

#include <stdlib.h>
#include <stdint.h>
#include "can_j1939_protocol.h"

static const uint8_t ff_value   = 0xff;
static const uint8_t zero_value = 0x00;
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/*                                                      Variable                             Size of Variable                   PGN Position  Lenth In PGN */
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t tcu_spn_fed904_0     = { (void*)&tcu_control.clbr_on,        sizeof(tcu_control.clbr_on),      0,  2};
static const j1939_spn_t tcu_spn_fed904_1     = { (void*)&tcu_control.clbr_cmd,       sizeof(tcu_control.clbr_cmd),     2,  4};
static const j1939_spn_t tcu_spn_fed904_2     = { (void*)&tcu_control.neutral,        sizeof(tcu_control.neutral),      6,  2};
static const j1939_spn_t tcu_spn_fed904_3     = { (void*)&tcu_control.direction,      sizeof(tcu_control.direction),    8,  2};
static const j1939_spn_t tcu_spn_fed904_4     = { (void*)&tcu_control.joystick,       sizeof(tcu_control.joystick),     14, 10};
static const j1939_spn_t tcu_spn_fed904_5     = { (void*)&tcu_calibration.d_max,      sizeof(tcu_calibration.d_max),    24, 10};
static const j1939_spn_t tcu_spn_fed904_6     = { (void*)&tcu_calibration.d_zero,     sizeof(tcu_calibration.d_zero),   34, 10};
static const j1939_spn_t tcu_spn_fed904_7     = { (void*)&tcu_calibration.r_min,      sizeof(tcu_calibration.r_min),    44, 10};
static const j1939_spn_t tcu_spn_fed904_8     = { (void*)&tcu_calibration.r_zero,     sizeof(tcu_calibration.r_zero),   54, 10};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t tcu_spn_feca04_0     = { (void*)&j1939_dm.ls,                sizeof(j1939_dm.ls),                      0,         16};
static const j1939_spn_t tcu_spn_feca04_1     = { (void*)&j1939_dm.j1939_dtc[0],      sizeof(j1939_dm.j1939_dtc[0]),           16,         32};
static const j1939_spn_t tcu_spn_feca04_2     = { (void*)&ff_value,                   sizeof(ff_value),                        48,         8};
static const j1939_spn_t tcu_spn_feca04_3     = { (void*)&ff_value,                   sizeof(ff_value),                        56,         8};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t tcu_spn_ef0431_0     = { (void*)&tcu_command.parking,        sizeof(tcu_command.parking),			0,	2};
static const j1939_spn_t tcu_spn_ef0431_1     = { (void*)&tcu_command.startstop,      sizeof(tcu_command.complect),			2,	2};
static const j1939_spn_t tcu_spn_ef0431_2     = { (void*)&tcu_command.complect,       sizeof(tcu_command.complect),			8,	8};
static const j1939_spn_t tcu_spn_ef0431_3     = { (void*)&tcu_command.complectGst,    sizeof(tcu_command.complectGst),		16,	8};
static const j1939_spn_t tcu_spn_ef0431_4     = { (void*)&tcu_command.speed,          sizeof(tcu_command.speed),				24,	8};
static const j1939_spn_t tcu_spn_ef0431_5     = { (void*)&tcu_command.diesel,         sizeof(tcu_command.diesel),				32,	16};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t tcu_spn_f00400_0     = { (void*)&tcu_command.j1939_diesel.rpm,     sizeof(tcu_command.j1939_diesel.rpm),    24,  16};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t *j1939_pgn_fed904_list[] = {   &tcu_spn_fed904_0,&tcu_spn_fed904_1,&tcu_spn_fed904_2,&tcu_spn_fed904_3,
                                                        &tcu_spn_fed904_4,&tcu_spn_fed904_5,&tcu_spn_fed904_6,&tcu_spn_fed904_7,
                                                        &tcu_spn_fed904_8,(j1939_spn_t*)NULL};
static const j1939_spn_t *j1939_pgn_feca04_list[] = {   &tcu_spn_feca04_0,&tcu_spn_feca04_1,&tcu_spn_feca04_2,&tcu_spn_feca04_3,
                                                        (j1939_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t *j1939_pgn_ef0431_list[] = {   &tcu_spn_ef0431_0,&tcu_spn_ef0431_1,&tcu_spn_ef0431_2,&tcu_spn_ef0431_3,
                                                        &tcu_spn_ef0431_4, &tcu_spn_ef0431_5, (j1939_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t *j1939_pgn_f00400_list[] = {   &tcu_spn_f00400_0,(j1939_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Rx RSM ID List */
static const rx_j1939_pgn_t j1939_rx_pgn_list[] =
{
        /*  PGN Rx                 SPN List            Signal send */
        {J1939_PGN_EF0431,   j1939_pgn_ef0431_list,   SIG_CAN_J1939_CMD_RX},
        {J1939_PGN_F00400,   j1939_pgn_f00400_list,   SIG_CAN_J1939_ENG_RX},
};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Tx RSM ID List */
static const tx_j1939_pgn_t j1939_tx_pgn_list[] =
{
        /*  PGN Tx              SPN List */
        {J1939_PGN_FED904,   j1939_pgn_fed904_list},
        {J1939_PGN_FECA04,   j1939_pgn_feca04_list},
};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Rx transport protocol List */
static rx_tp_j1939_pgn_t rx_j1939_tp_list[]=
{
        /* source_address   pgn *callback *//*state size_of_bytes max_pack_cts pack_cts_counter bytes_counter*/
        {ADDRESS_BRDCST, 0xfeec00, NULL, {0}},
};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Tx transport protocol List */
static tx_tp_j1939_pgn_t tx_j1939_tp_list[]=
{
        /* dest_address pgn *//*state size_of_bytes max_pack_cts pack_cts_counter bytes_counter*/
        {ADDRESS_BRDCST, (J1939_PGN_FECA04>>8), NULL, {0}},
        {ADDRESS_BRDCST, (J1939_PGN_FEDA04>>8), tp_J1939_SW_ID_X_cb, {0}},

};
#endif /* APPSW_BSP_MKU_TC224_CAN_J1939_PROTOCOL_DATA_H_ */
