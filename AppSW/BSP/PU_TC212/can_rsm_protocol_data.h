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
static const rsm_spn_t pu_spn_0x100 = { (void*)&pu_data.inputs.di[0].val,        sizeof(pu_data.inputs.di[0].val),           0,                  1};
static const rsm_spn_t pu_spn_0x101 = { (void*)&pu_data.inputs.di[1].val,        sizeof(pu_data.inputs.di[0].val),           1,                  1};
static const rsm_spn_t pu_spn_0x102 = { (void*)&pu_data.inputs.di[2].val,        sizeof(pu_data.inputs.di[0].val),           2,                  1};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t pu_spn_0x1000 = { (void*)&pu_data.key_board.scancode,     sizeof(pu_data.key_board.scancode),         0,                  8*sizeof(pu_data.key_board.scancode)};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t pu_spn_0x200 = { (void*)&pu_data.outputs.dout[1].setpoint,  sizeof(pu_data.outputs.dout[0].setpoint),     0,                  2};
static const rsm_spn_t pu_spn_0x201 = { (void*)&pu_data.outputs.dout[2].setpoint,  sizeof(pu_data.outputs.dout[0].setpoint),     2,                  2};
static const rsm_spn_t pu_spn_0x202 = { (void*)&pu_data.outputs.dout[3].setpoint,  sizeof(pu_data.outputs.dout[0].setpoint),     4,                  2};
static const rsm_spn_t pu_spn_0x203 = { (void*)&pu_data.outputs.dout[4].setpoint,  sizeof(pu_data.outputs.dout[0].setpoint),     6,                  2};
static const rsm_spn_t pu_spn_0x204 = { (void*)&pu_data.outputs.dout[5].setpoint,  sizeof(pu_data.outputs.dout[0].setpoint),     8,                  2};
static const rsm_spn_t pu_spn_0x205 = { (void*)&pu_data.outputs.dout[6].setpoint,  sizeof(pu_data.outputs.dout[0].setpoint),     10,                 2};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t pu_spn_0x206 = { (void*)&pu_data.outputs.dout[7].setpoint,  sizeof(pu_data.outputs.dout[0].setpoint),     0,                  2};
static const rsm_spn_t pu_spn_0x207 = { (void*)&pu_data.outputs.dout[8].setpoint,  sizeof(pu_data.outputs.dout[0].setpoint),     2,                  2};
static const rsm_spn_t pu_spn_0x208 = { (void*)&pu_data.outputs.dout[9].setpoint,  sizeof(pu_data.outputs.dout[0].setpoint),     4,                  2};
static const rsm_spn_t pu_spn_0x209 = { (void*)&pu_data.outputs.dout[10].setpoint, sizeof(pu_data.outputs.dout[0].setpoint),     6,                  2};
static const rsm_spn_t pu_spn_0x20a = { (void*)&pu_data.outputs.dout[11].setpoint, sizeof(pu_data.outputs.dout[0].setpoint),     8,                  2};
static const rsm_spn_t pu_spn_0x20b = { (void*)&pu_data.outputs.dout[12].setpoint, sizeof(pu_data.outputs.dout[0].setpoint),     10,                 2};
static const rsm_spn_t pu_spn_0x20c = { (void*)&pu_data.outputs.dout[13].setpoint, sizeof(pu_data.outputs.dout[0].setpoint),     12,                 2};
static const rsm_spn_t pu_spn_0x20d = { (void*)&pu_data.outputs.dout[14].setpoint, sizeof(pu_data.outputs.dout[0].setpoint),     14,                 2};
static const rsm_spn_t pu_spn_0x20e = { (void*)&pu_data.outputs.dout[15].setpoint, sizeof(pu_data.outputs.dout[0].setpoint),     16,                 2};
static const rsm_spn_t pu_spn_0x20f = { (void*)&pu_data.outputs.dout[16].setpoint, sizeof(pu_data.outputs.dout[0].setpoint),     18,                 2};
static const rsm_spn_t pu_spn_0x210 = { (void*)&pu_data.outputs.dout[17].setpoint, sizeof(pu_data.outputs.dout[0].setpoint),     20,                 2};
static const rsm_spn_t pu_spn_0x211 = { (void*)&pu_data.outputs.dout[18].setpoint, sizeof(pu_data.outputs.dout[0].setpoint),     22,                 2};
static const rsm_spn_t pu_spn_0x212 = { (void*)&pu_data.outputs.dout[19].setpoint, sizeof(pu_data.outputs.dout[0].setpoint),     24,                 2};
static const rsm_spn_t pu_spn_0x213 = { (void*)&pu_data.outputs.dout[20].setpoint, sizeof(pu_data.outputs.dout[0].setpoint),     26,                 2};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t pu_spn_0x300 = { (void*)&pu_data.outputs.dout[7].status,    sizeof(pu_data.outputs.dout[0].status),     0,                  4};
static const rsm_spn_t pu_spn_0x301 = { (void*)&pu_data.outputs.dout[8].status,    sizeof(pu_data.outputs.dout[0].status),     4,                  4};
static const rsm_spn_t pu_spn_0x302 = { (void*)&pu_data.outputs.dout[9].status,    sizeof(pu_data.outputs.dout[0].status),     8,                  4};
static const rsm_spn_t pu_spn_0x303 = { (void*)&pu_data.outputs.dout[10].status,   sizeof(pu_data.outputs.dout[0].status),     12,                 4};
static const rsm_spn_t pu_spn_0x304 = { (void*)&pu_data.outputs.dout[11].status,   sizeof(pu_data.outputs.dout[0].status),     16,                 4};
static const rsm_spn_t pu_spn_0x305 = { (void*)&pu_data.outputs.dout[12].status,   sizeof(pu_data.outputs.dout[0].status),     20,                 4};
static const rsm_spn_t pu_spn_0x306 = { (void*)&pu_data.outputs.dout[13].status,   sizeof(pu_data.outputs.dout[0].status),     24,                 4};
static const rsm_spn_t pu_spn_0x307 = { (void*)&pu_data.outputs.dout[14].status,   sizeof(pu_data.outputs.dout[0].status),     28,                 4};
static const rsm_spn_t pu_spn_0x308 = { (void*)&pu_data.outputs.dout[15].status,   sizeof(pu_data.outputs.dout[0].status),     32,                 4};
static const rsm_spn_t pu_spn_0x309 = { (void*)&pu_data.outputs.dout[16].status,   sizeof(pu_data.outputs.dout[0].status),     36,                 4};
static const rsm_spn_t pu_spn_0x30a = { (void*)&pu_data.outputs.dout[17].status,   sizeof(pu_data.outputs.dout[0].status),     40,                 4};
static const rsm_spn_t pu_spn_0x30b = { (void*)&pu_data.outputs.dout[18].status,   sizeof(pu_data.outputs.dout[0].status),     44,                 4};
static const rsm_spn_t pu_spn_0x30c = { (void*)&pu_data.outputs.dout[19].status,   sizeof(pu_data.outputs.dout[0].status),     0,                  4};
static const rsm_spn_t pu_spn_0x30d = { (void*)&pu_data.outputs.dout[20].status,   sizeof(pu_data.outputs.dout[0].status),     4,                  4};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t pu_spn_0x500 = { (void*)&pu_data.inputs.ai[0].val,         sizeof(pu_data.inputs.ai[0].val),             0,                  16};
static const rsm_spn_t pu_spn_0x501 = { (void*)&pu_data.inputs.ai[1].val,         sizeof(pu_data.inputs.ai[0].val),             0,                  16};
static const rsm_spn_t pu_spn_0x502 = { (void*)&pu_data.inputs.ai[2].val,         sizeof(pu_data.inputs.ai[0].val),             16,                  16};
static const rsm_spn_t pu_spn_0x503 = { (void*)&pu_data.inputs.ai[3].val,         sizeof(pu_data.inputs.ai[0].val),             32,                  16};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t pu_spn_0x600 = { (void*)&pu_data.outputs.pwm[0].setpoint,   sizeof(pu_data.outputs.pwm[0].setpoint),      0,           8*sizeof(pu_data.outputs.pwm[0].setpoint)};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Lists of SPN for every RSM ID */
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *pu_rsm_id_0x0100_spn_list[] = { &pu_spn_0x100,&pu_spn_0x101,&pu_spn_0x102,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *pu_rsm_id_0x01000_spn_list[] = {&pu_spn_0x1000,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *pu_rsm_id_0x0200_spn_list[] = { &pu_spn_0x206,&pu_spn_0x207,&pu_spn_0x208,&pu_spn_0x209,&pu_spn_0x20a,&pu_spn_0x20b,&pu_spn_0x20c,&pu_spn_0x20d,
                                                        &pu_spn_0x20e,&pu_spn_0x20f,&pu_spn_0x210,&pu_spn_0x211,&pu_spn_0x212,&pu_spn_0x213,(rsm_spn_t*)NULL};
static const rsm_spn_t *pu_rsm_id_0x0201_spn_list[] = { &pu_spn_0x200,&pu_spn_0x201,&pu_spn_0x202,&pu_spn_0x203,&pu_spn_0x204,&pu_spn_0x205,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *pu_rsm_id_0x0300_spn_list[] = { &pu_spn_0x300,&pu_spn_0x301,&pu_spn_0x302,&pu_spn_0x303,&pu_spn_0x304,&pu_spn_0x305,&pu_spn_0x306,&pu_spn_0x307,
                                                        &pu_spn_0x308,&pu_spn_0x309,&pu_spn_0x30a,&pu_spn_0x30b,(rsm_spn_t*)NULL};
static const rsm_spn_t *pu_rsm_id_0x0301_spn_list[] = { &pu_spn_0x30c,&pu_spn_0x30d,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *pu_rsm_id_0x0500_spn_list[] = { &pu_spn_0x500,(rsm_spn_t*)NULL};
static const rsm_spn_t *pu_rsm_id_0x0501_spn_list[] = { &pu_spn_0x501,&pu_spn_0x502,&pu_spn_0x503,(rsm_spn_t*)NULL};
static const rsm_spn_t *pu_rsm_id_0x0600_spn_list[] = { &pu_spn_0x600,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Rx RSM ID List */
static const rx_rsm_pgn_t rx_pgn_list[] =
{
    {CAN_J1939_PROP_PEER2PEER,  ADDRESS_MKU,    RSM_ID_0x200,  pu_rsm_id_0x0200_spn_list},
    {CAN_J1939_PROP_PEER2PEER,  ADDRESS_MKU,    RSM_ID_0x201,  pu_rsm_id_0x0201_spn_list},
    {CAN_J1939_PROP_PEER2PEER,  ADDRESS_MKU,    RSM_ID_0x600,  pu_rsm_id_0x0600_spn_list},
};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Tx RSM ID List */
static const tx_rsm_pgn_t tx_pgn_list[] =
{
    {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x1000,  pu_rsm_id_0x01000_spn_list},
    {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x100,   pu_rsm_id_0x0100_spn_list},
    {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x300,   pu_rsm_id_0x0300_spn_list},
    {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x301,   pu_rsm_id_0x0301_spn_list},
    {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x500,   pu_rsm_id_0x0500_spn_list},
    {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x501,   pu_rsm_id_0x0501_spn_list},
};

#endif /* CAN_RSM_PROTOCOL_DATA_H */
