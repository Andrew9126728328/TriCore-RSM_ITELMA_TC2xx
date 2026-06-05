/*
 * can_rsm_protocol_data.h
 *
 *  Created on: 19 апр. 2022 г.
 *      Author: 038070
 */
#ifndef CAN_RSM_PROTOCOL_DATA_H
#define CAN_RSM_PROTOCOL_DATA_H

#include "can_rsm_protocol.h"

/*---------------------------------------------------------------------------------------------------------------------------------------*/
/*                                           Variable                           Size of Variable                               RSM ID Position     Lenth In RSM ID */
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t spn_0x100 = { (void*)&dbk12_data.inputs.di[0].val,        sizeof(dbk12_data.inputs.di[0].val),           0,                  1};
static const rsm_spn_t spn_0x101 = { (void*)&dbk12_data.inputs.di[1].val,        sizeof(dbk12_data.inputs.di[0].val),           1,                  1};
static const rsm_spn_t spn_0x102 = { (void*)&dbk12_data.inputs.di[2].val,        sizeof(dbk12_data.inputs.di[0].val),           2,                  1};
static const rsm_spn_t spn_0x103 = { (void*)&dbk12_data.inputs.di[3].val,        sizeof(dbk12_data.inputs.di[0].val),           3,                  1};
static const rsm_spn_t spn_0x104 = { (void*)&dbk12_data.inputs.di[4].val,        sizeof(dbk12_data.inputs.di[0].val),           4,                  1};
static const rsm_spn_t spn_0x105 = { (void*)&dbk12_data.inputs.di[5].val,        sizeof(dbk12_data.inputs.di[0].val),           5,                  1};
static const rsm_spn_t spn_0x106 = { (void*)&dbk12_data.inputs.di[6].val,        sizeof(dbk12_data.inputs.di[0].val),           6,                  1};
static const rsm_spn_t spn_0x107 = { (void*)&dbk12_data.inputs.di[7].val,        sizeof(dbk12_data.inputs.di[0].val),           7,                  1};
static const rsm_spn_t spn_0x108 = { (void*)&dbk12_data.inputs.di[8].val,        sizeof(dbk12_data.inputs.di[0].val),           8,                  1};
static const rsm_spn_t spn_0x109 = { (void*)&dbk12_data.inputs.di[9].val,        sizeof(dbk12_data.inputs.di[0].val),           9,                  1};
static const rsm_spn_t spn_0x10A = { (void*)&dbk12_data.inputs.di[10].val,       sizeof(dbk12_data.inputs.di[0].val),           10,                 1};
static const rsm_spn_t spn_0x10B = { (void*)&dbk12_data.inputs.di[11].val,       sizeof(dbk12_data.inputs.di[0].val),           11,                 1};
static const rsm_spn_t spn_0x10C = { (void*)&dbk12_data.inputs.di[12].val,       sizeof(dbk12_data.inputs.di[0].val),           12,                 1};
static const rsm_spn_t spn_0x10D = { (void*)&dbk12_data.inputs.di[13].val,       sizeof(dbk12_data.inputs.di[0].val),           13,                 1};
static const rsm_spn_t spn_0x10E = { (void*)&dbk12_data.inputs.di[14].val,       sizeof(dbk12_data.inputs.di[0].val),           14,                 1};
static const rsm_spn_t spn_0x10F = { (void*)&dbk12_data.inputs.di[15].val,       sizeof(dbk12_data.inputs.di[0].val),           15,                 1};
static const rsm_spn_t spn_0x110 = { (void*)&dbk12_data.inputs.di[16].val,       sizeof(dbk12_data.inputs.di[0].val),           16,                 1};
static const rsm_spn_t spn_0x111 = { (void*)&dbk12_data.inputs.di[17].val,       sizeof(dbk12_data.inputs.di[0].val),           17,                 1};
static const rsm_spn_t spn_0x112 = { (void*)&dbk12_data.inputs.di[18].val,       sizeof(dbk12_data.inputs.di[0].val),           18,                 1};
static const rsm_spn_t spn_0x113 = { (void*)&dbk12_data.inputs.di[19].val,       sizeof(dbk12_data.inputs.di[0].val),           19,                 1};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t spn_0x200 = { (void*)&dbk12_data.outputs.dout[0].setpoint,  sizeof(dbk12_data.outputs.dout[0].setpoint),     0,                  2};
static const rsm_spn_t spn_0x201 = { (void*)&dbk12_data.outputs.dout[1].setpoint,  sizeof(dbk12_data.outputs.dout[0].setpoint),     2,                  2};
static const rsm_spn_t spn_0x202 = { (void*)&dbk12_data.outputs.dout[2].setpoint,  sizeof(dbk12_data.outputs.dout[0].setpoint),     4,                  2};
static const rsm_spn_t spn_0x203 = { (void*)&dbk12_data.outputs.dout[3].setpoint,  sizeof(dbk12_data.outputs.dout[0].setpoint),     6,                  2};
static const rsm_spn_t spn_0x204 = { (void*)&dbk12_data.outputs.dout[4].setpoint,  sizeof(dbk12_data.outputs.dout[0].setpoint),     8,                  2};
static const rsm_spn_t spn_0x205 = { (void*)&dbk12_data.outputs.dout[5].setpoint,  sizeof(dbk12_data.outputs.dout[0].setpoint),     10,                 2};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t spn_0x300 = { (void*)&dbk12_data.outputs.dout[0].status,    sizeof(dbk12_data.outputs.dout[0].status),       0,                  4};
static const rsm_spn_t spn_0x301 = { (void*)&dbk12_data.outputs.dout[1].status,    sizeof(dbk12_data.outputs.dout[0].status),       4,                  4};
static const rsm_spn_t spn_0x302 = { (void*)&dbk12_data.outputs.dout[2].status,    sizeof(dbk12_data.outputs.dout[0].status),       8,                  4};
static const rsm_spn_t spn_0x303 = { (void*)&dbk12_data.outputs.dout[3].status,    sizeof(dbk12_data.outputs.dout[0].status),       12,                 4};
static const rsm_spn_t spn_0x304 = { (void*)&dbk12_data.outputs.dout[4].status,    sizeof(dbk12_data.outputs.dout[0].status),       16,                 4};
static const rsm_spn_t spn_0x305 = { (void*)&dbk12_data.outputs.dout[5].status,    sizeof(dbk12_data.outputs.dout[0].status),       20,                 4};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t spn_0x400 = { (void*)&dbk12_data.outputs.dout[0].mode,      sizeof(dbk12_data.outputs.dout[0].mode),         0,                  4};
static const rsm_spn_t spn_0x401 = { (void*)&dbk12_data.outputs.dout[1].mode,      sizeof(dbk12_data.outputs.dout[0].mode),         4,                  4};
static const rsm_spn_t spn_0x402 = { (void*)&dbk12_data.outputs.dout[2].mode,      sizeof(dbk12_data.outputs.dout[0].mode),         8,                  4};
static const rsm_spn_t spn_0x403 = { (void*)&dbk12_data.outputs.dout[3].mode,      sizeof(dbk12_data.outputs.dout[0].mode),         12,                 4};
static const rsm_spn_t spn_0x404 = { (void*)&dbk12_data.outputs.dout[4].mode,      sizeof(dbk12_data.outputs.dout[0].mode),         16,                 4};
static const rsm_spn_t spn_0x405 = { (void*)&dbk12_data.outputs.dout[5].mode,      sizeof(dbk12_data.outputs.dout[0].mode),         20,                 4};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t spn_0x500 = { (void*)&dbk12_data.inputs.ai[RDI_1_1_ADC].val,      sizeof(dbk12_data.inputs.ai[0].val),         0,                  16};
static const rsm_spn_t spn_0x501 = { (void*)&dbk12_data.inputs.ai[RDI_1_2_ADC].val,      sizeof(dbk12_data.inputs.ai[0].val),         16,                 16};
static const rsm_spn_t spn_0x502 = { (void*)&dbk12_data.inputs.ai[RDI_1_3_ADC].val,      sizeof(dbk12_data.inputs.ai[0].val),         32,                 16};
static const rsm_spn_t spn_0x503 = { (void*)&dbk12_data.inputs.ai[RDI_1_6_ADC].val,      sizeof(dbk12_data.inputs.ai[0].val),         0,                  16};
static const rsm_spn_t spn_0x504 = { (void*)&dbk12_data.inputs.ai[RDI_1_7_ADC].val,      sizeof(dbk12_data.inputs.ai[0].val),         16,                 16};
static const rsm_spn_t spn_0x505 = { (void*)&dbk12_data.inputs.ai[RDI_1_22_ADC].val,     sizeof(dbk12_data.inputs.ai[0].val),         32,                 16};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Lists of SPN for every RSM ID */
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *rsm_id_0x0100_spn_list[] = {&spn_0x100,&spn_0x101,&spn_0x102,&spn_0x103,&spn_0x104,&spn_0x105,&spn_0x106,&spn_0x107,
                                                    &spn_0x108,&spn_0x109,&spn_0x10A,&spn_0x10B,&spn_0x10C,&spn_0x10D,&spn_0x10E,&spn_0x10F,
                                                    &spn_0x110,&spn_0x111,&spn_0x112,&spn_0x113,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *rsm_id_0x0200_spn_list[] = {&spn_0x200,&spn_0x201,&spn_0x202,&spn_0x203,&spn_0x204,&spn_0x205,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *rsm_id_0x0300_spn_list[] = {&spn_0x300,&spn_0x301,&spn_0x302,&spn_0x303,&spn_0x304,&spn_0x305,(rsm_spn_t*)NULL};
static const rsm_spn_t *rsm_id_0x0400_spn_list[] = {&spn_0x400,&spn_0x401,&spn_0x402,&spn_0x403,&spn_0x404,&spn_0x405,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *rsm_id_0x0500_spn_list[] = {&spn_0x500,&spn_0x501,&spn_0x502,(rsm_spn_t*)NULL};
static const rsm_spn_t *rsm_id_0x0501_spn_list[] = {&spn_0x503,&spn_0x504,&spn_0x505,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Rx RSM ID List */
static const rx_rsm_pgn_t rx_pgn_list[] =
{
    {CAN_J1939_PROP_PEER2PEER,  ADDRESS_MKU,    0x0200,  rsm_id_0x0200_spn_list},
    {CAN_J1939_PROP_PEER2PEER,  ADDRESS_MKU,    0x0400,  rsm_id_0x0400_spn_list},
};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Tx RSM ID List */
static const tx_rsm_pgn_t tx_pgn_list[] =
{
    {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  0x0100,  rsm_id_0x0100_spn_list},
    {CAN_J1939_PROP_PEER2PEER,  ADDRESS_MKU,        0x0300,  rsm_id_0x0300_spn_list},
    {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  0x0500,  rsm_id_0x0500_spn_list},
    {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  0x0501,  rsm_id_0x0501_spn_list},
};

#endif /* CAN_RSM_PROTOCOL_DATA_H */
