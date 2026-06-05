/*
 * CAN_j1939_protocol_data.h
 *
 *  Created on: 26 апр. 2022 г.
 *      Author: 038070
 */

#ifndef APPSW_BSP_MKU_TC224_CAN_J1939_PROTOCOL_DATA_H_
#define APPSW_BSP_MKU_TC224_CAN_J1939_PROTOCOL_DATA_H_

#include <stdint.h>
#include <stdlib.h>
#include "can_j1939_protocol.h"

/*---------------------------------------------------------------------------------------------------------------------------------------*/
/*                                           Variable                           Size of Variable                               PGN Position         Lenth In PGN */
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/*                                              Eng                                                                                       */
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const uint8_t pgn_0000[8] = {0xf1,0,0,0xff,0x07,0xff,0xff,0xff};
static const j1939_spn_t eng_spn_0x190_0000     = { (void*)&mku_data.engine.setpoint.rpm,     sizeof(mku_data.engine.setpoint.rpm),         8,        16};
static const j1939_spn_t eng_pgn_0000_1         = { (void*)&pgn_0000[0],                      sizeof(uint8_t),         0,         8};
static const j1939_spn_t eng_pgn_0000_4         = { (void*)&pgn_0000[3],                      sizeof(uint8_t),         24,        8};
static const j1939_spn_t eng_pgn_0000_5         = { (void*)&pgn_0000[4],                      sizeof(uint8_t),         32,        8};
static const j1939_spn_t eng_pgn_0000_6         = { (void*)&pgn_0000[5],                      sizeof(uint8_t),         40,        8};
static const j1939_spn_t eng_pgn_0000_7         = { (void*)&pgn_0000[6],                      sizeof(uint8_t),         48,        8};
static const j1939_spn_t eng_pgn_0000_8         = { (void*)&pgn_0000[7],                      sizeof(uint8_t),         56,        8};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t eng_spn_0x092_f003     = { (void*)&mku_data.engine.feedback.load,                  sizeof(mku_data.engine.feedback.load),              16,         8};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t eng_spn_0x100_feef     = { (void*)&mku_data.engine.feedback.oil_press,             sizeof(mku_data.engine.feedback.oil_press),         24,         8};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t eng_spn_0x110_feee     = { (void*)&mku_data.engine.feedback.cool_temp,             sizeof(mku_data.engine.feedback.cool_temp),         0,          8};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t eng_spn_0x183_fef2     = { (void*)&mku_data.engine.feedback.fuel_rate,             sizeof(mku_data.engine.feedback.fuel_rate),         0,          16};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t eng_spn_0x190_f004     = { (void*)&mku_data.engine.feedback.rpm,                   sizeof(mku_data.engine.feedback.rpm),               24,         16};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t eng_spn_0x247_fee5     = { (void*)&mku_data.engine.feedback.hours_of_oper_total,   sizeof(mku_data.engine.feedback.hours_of_oper_total),0,         32};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t eng_spn_0x250_fee9     = { (void*)&mku_data.engine.feedback.fuel_used_total,       sizeof(mku_data.engine.feedback.fuel_used_total),    32,        32};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t jstck_pgn_0000_0       = { (void*)&jstck_data.quick_stop,              sizeof(uint8_t),         0,        4};
static const j1939_spn_t jstck_pgn_0000_1       = { (void*)&jstck_data.key[0],                  sizeof(uint8_t),         4,        2};
static const j1939_spn_t jstck_pgn_0000_2       = { (void*)&jstck_data.key[1],                  sizeof(uint8_t),         6,        2};
static const j1939_spn_t jstck_pgn_0000_3       = { (void*)&jstck_data.key[2],                  sizeof(uint8_t),         8,        2};
static const j1939_spn_t jstck_pgn_0000_4       = { (void*)&jstck_data.key[3],                  sizeof(uint8_t),         10,       2};
static const j1939_spn_t jstck_pgn_0000_5       = { (void*)&jstck_data.key[4],                  sizeof(uint8_t),         12,       2};
static const j1939_spn_t jstck_pgn_0000_6       = { (void*)&jstck_data.key[5],                  sizeof(uint8_t),         14,       2};
static const j1939_spn_t jstck_pgn_0000_7       = { (void*)&jstck_data.key[6],                  sizeof(uint8_t),         16,       2};
static const j1939_spn_t jstck_pgn_0000_8       = { (void*)&jstck_data.key[7],                  sizeof(uint8_t),         18,       2};
static const j1939_spn_t jstck_pgn_0000_9       = { (void*)&jstck_data.key[8],                  sizeof(uint8_t),         20,       2};
static const j1939_spn_t jstck_pgn_0000_a       = { (void*)&jstck_data.key[9],                  sizeof(uint8_t),         22,       2};
static const j1939_spn_t jstck_pgn_0000_b       = { (void*)&jstck_data.key[10],                 sizeof(uint8_t),         24,       2};
static const j1939_spn_t jstck_pgn_0000_c       = { (void*)&jstck_data.key[11],                 sizeof(uint8_t),         26,       2};
static const j1939_spn_t jstck_pgn_0000_d       = { (void*)&jstck_data.key[12],                 sizeof(uint8_t),         28,       2};
static const j1939_spn_t jstck_pgn_0000_e       = { (void*)&jstck_data.key[13],                 sizeof(uint8_t),         30,       2};
static const j1939_spn_t jstck_pgn_0000_f       = { (void*)&jstck_data.key[14],                 sizeof(uint8_t),         32,       2};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const j1939_spn_t *j1939_pgn_0000_list[] = {&eng_pgn_0000_1,&eng_spn_0x190_0000,&eng_pgn_0000_4,&eng_pgn_0000_5,&eng_pgn_0000_6,&eng_pgn_0000_7,&eng_pgn_0000_8,(j1939_spn_t*)NULL};
static const j1939_spn_t *j1939_pgn_f003_list[] = {&eng_spn_0x092_f003,(j1939_spn_t*)NULL};
static const j1939_spn_t *j1939_pgn_f004_list[] = {&eng_spn_0x190_f004,(j1939_spn_t*)NULL};
static const j1939_spn_t *j1939_pgn_fee5_list[] = {&eng_spn_0x247_fee5,(j1939_spn_t*)NULL};
static const j1939_spn_t *j1939_pgn_fee9_list[] = {&eng_spn_0x250_fee9,(j1939_spn_t*)NULL};
static const j1939_spn_t *j1939_pgn_feee_list[] = {&eng_spn_0x110_feee,(j1939_spn_t*)NULL};
static const j1939_spn_t *j1939_pgn_feef_list[] = {&eng_spn_0x100_feef,(j1939_spn_t*)NULL};
static const j1939_spn_t *j1939_pgn_fef2_list[] = {&eng_spn_0x183_fef2,(j1939_spn_t*)NULL};
static const j1939_spn_t *j1939_pgn_ff40cf_list[] = {&jstck_pgn_0000_0,
                                                     &jstck_pgn_0000_1,&jstck_pgn_0000_2,&jstck_pgn_0000_3,&jstck_pgn_0000_4,&jstck_pgn_0000_5,
                                                     &jstck_pgn_0000_6,&jstck_pgn_0000_7,&jstck_pgn_0000_8,&jstck_pgn_0000_9,&jstck_pgn_0000_a,
                                                     &jstck_pgn_0000_b,&jstck_pgn_0000_c,&jstck_pgn_0000_d,&jstck_pgn_0000_e,&jstck_pgn_0000_f,
                                                     (j1939_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Rx RSM ID List */
static const rx_j1939_pgn_t j1939_rx_pgn_list[] =
{
        /*  PGN Rx                 SPN List            Signal send */
        {J1939_PGN_F00300,   j1939_pgn_f003_list,   SIG_CAN_J1939_ENG_RX},
        {J1939_PGN_F00400,   j1939_pgn_f004_list,   SIG_CAN_J1939_ENG_RX},
        {J1939_PGN_FEE500,   j1939_pgn_fee5_list,   SIG_CAN_J1939_ENG_RX},
        {J1939_PGN_FEE900,   j1939_pgn_fee9_list,   SIG_CAN_J1939_ENG_RX},
        {J1939_PGN_FEEE00,   j1939_pgn_feee_list,   SIG_CAN_J1939_ENG_RX},
        {J1939_PGN_FEEF00,   j1939_pgn_feef_list,   SIG_CAN_J1939_ENG_RX},
        {J1939_PGN_FEF200,   j1939_pgn_fef2_list,   SIG_CAN_J1939_ENG_RX},
        {J1939_PGN_FF40CF,   j1939_pgn_ff40cf_list, SIG_CAN_J1939_JSTCK_RX},
};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Tx RSM ID List */
static const tx_j1939_pgn_t j1939_tx_pgn_list[] =
{
        /*  PGN Tx              SPN List */
        {J1939_PGN_0000F6,   j1939_pgn_0000_list},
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
        {0, 0, {0}},
};
#endif /* APPSW_BSP_MKU_TC224_CAN_J1939_PROTOCOL_DATA_H_ */
