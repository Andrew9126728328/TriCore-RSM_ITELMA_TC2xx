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
/*                                              PU                                                                                       */
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t pu_spn_0x100 = { (void*)&pu_data.inputs.di[0].val,        sizeof(pu_data.inputs.di[0].val),           0,                  1};
static const rsm_spn_t pu_spn_0x101 = { (void*)&pu_data.inputs.di[1].val,        sizeof(pu_data.inputs.di[0].val),           1,                  1};
static const rsm_spn_t pu_spn_0x102 = { (void*)&pu_data.inputs.di[2].val,        sizeof(pu_data.inputs.di[0].val),           2,                  1};
//*---------------------------------------------------------------------------------------------------------------------------------------*/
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
static const rsm_spn_t *pu_rsm_id_0x0200_spn_list[] = {&pu_spn_0x206,&pu_spn_0x207,&pu_spn_0x208,&pu_spn_0x209,&pu_spn_0x20a,&pu_spn_0x20b,&pu_spn_0x20c,&pu_spn_0x20d,
                                                    &pu_spn_0x20e,&pu_spn_0x20f,&pu_spn_0x210,&pu_spn_0x211,&pu_spn_0x212,&pu_spn_0x213,(rsm_spn_t*)NULL};
static const rsm_spn_t *pu_rsm_id_0x0201_spn_list[] = {&pu_spn_0x200,&pu_spn_0x201,&pu_spn_0x202,&pu_spn_0x203,&pu_spn_0x204,&pu_spn_0x205,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *pu_rsm_id_0x0300_spn_list[] = { &pu_spn_0x300,&pu_spn_0x301,&pu_spn_0x302,&pu_spn_0x303,&pu_spn_0x304,&pu_spn_0x305,&pu_spn_0x306,&pu_spn_0x307,
                                                        &pu_spn_0x308,&pu_spn_0x309,&pu_spn_0x30a,&pu_spn_0x30b,(rsm_spn_t*)NULL};
static const rsm_spn_t *pu_rsm_id_0x0301_spn_list[] = { &pu_spn_0x30c,&pu_spn_0x30d,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *pu_rsm_id_0x0500_spn_list[] = { &pu_spn_0x500,(rsm_spn_t*)NULL};
static const rsm_spn_t *pu_rsm_id_0x0501_spn_list[] = { &pu_spn_0x501,&pu_spn_0x502,&pu_spn_0x503,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *pu_rsm_id_0x0600_spn_list[] = { &pu_spn_0x600,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/*                                              DBK                                                                                      */
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t dbk_spn_0x100 = { (void*)&dbk_data.inputs.di[0].val,        sizeof(dbk_data.inputs.di[0].val),           0,                  1};
static const rsm_spn_t dbk_spn_0x101 = { (void*)&dbk_data.inputs.di[1].val,        sizeof(dbk_data.inputs.di[0].val),           1,                  1};
static const rsm_spn_t dbk_spn_0x102 = { (void*)&dbk_data.inputs.di[2].val,        sizeof(dbk_data.inputs.di[0].val),           2,                  1};
static const rsm_spn_t dbk_spn_0x103 = { (void*)&dbk_data.inputs.di[3].val,        sizeof(dbk_data.inputs.di[0].val),           3,                  1};
static const rsm_spn_t dbk_spn_0x104 = { (void*)&dbk_data.inputs.di[4].val,        sizeof(dbk_data.inputs.di[0].val),           4,                  1};
static const rsm_spn_t dbk_spn_0x105 = { (void*)&dbk_data.inputs.di[5].val,        sizeof(dbk_data.inputs.di[0].val),           5,                  1};
static const rsm_spn_t dbk_spn_0x106 = { (void*)&dbk_data.inputs.di[6].val,        sizeof(dbk_data.inputs.di[0].val),           6,                  1};
static const rsm_spn_t dbk_spn_0x107 = { (void*)&dbk_data.inputs.di[7].val,        sizeof(dbk_data.inputs.di[0].val),           7,                  1};
static const rsm_spn_t dbk_spn_0x108 = { (void*)&dbk_data.inputs.di[8].val,        sizeof(dbk_data.inputs.di[0].val),           8,                  1};
static const rsm_spn_t dbk_spn_0x109 = { (void*)&dbk_data.inputs.di[9].val,        sizeof(dbk_data.inputs.di[0].val),           9,                  1};
static const rsm_spn_t dbk_spn_0x10A = { (void*)&dbk_data.inputs.di[10].val,       sizeof(dbk_data.inputs.di[0].val),           10,                 1};
static const rsm_spn_t dbk_spn_0x10B = { (void*)&dbk_data.inputs.di[11].val,       sizeof(dbk_data.inputs.di[0].val),           11,                 1};
static const rsm_spn_t dbk_spn_0x10C = { (void*)&dbk_data.inputs.di[12].val,       sizeof(dbk_data.inputs.di[0].val),           12,                 1};
static const rsm_spn_t dbk_spn_0x10D = { (void*)&dbk_data.inputs.di[13].val,       sizeof(dbk_data.inputs.di[0].val),           13,                 1};
static const rsm_spn_t dbk_spn_0x10E = { (void*)&dbk_data.inputs.di[14].val,       sizeof(dbk_data.inputs.di[0].val),           14,                 1};
static const rsm_spn_t dbk_spn_0x10F = { (void*)&dbk_data.inputs.di[15].val,       sizeof(dbk_data.inputs.di[0].val),           15,                 1};
static const rsm_spn_t dbk_spn_0x110 = { (void*)&dbk_data.inputs.di[16].val,       sizeof(dbk_data.inputs.di[0].val),           16,                 1};
static const rsm_spn_t dbk_spn_0x111 = { (void*)&dbk_data.inputs.di[17].val,       sizeof(dbk_data.inputs.di[0].val),           17,                 1};
static const rsm_spn_t dbk_spn_0x112 = { (void*)&dbk_data.inputs.di[18].val,       sizeof(dbk_data.inputs.di[0].val),           18,                 1};
static const rsm_spn_t dbk_spn_0x113 = { (void*)&dbk_data.inputs.di[19].val,       sizeof(dbk_data.inputs.di[0].val),           19,                 1};

static const rsm_spn_t hmi_spn_0x100 = { (void*)&hmi_data.out.ReelModeFact,        sizeof(hmi_data.out.ReelModeFact),           0,                  1};
static const rsm_spn_t hmi_spn_0x101 = { (void*)&hmi_data.out.DrumModeFact,        sizeof(hmi_data.out.DrumModeFact),           1,                  1};
static const rsm_spn_t hmi_spn_0x102 = { (void*)&hmi_data.out.FanModeFact,         sizeof(hmi_data.out.FanModeFact),            2,                  1};
static const rsm_spn_t hmi_spn_0x103 = { (void*)&hmi_data.out.IsRoad,              sizeof(hmi_data.out.IsRoad),                 3,                  1};
static const rsm_spn_t hmi_spn_0x104 = { (void*)&hmi_data.out.IsParking,           sizeof(hmi_data.out.IsParking),              4,                  1};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t dbk_spn_0x200 = { (void*)&dbk_data.outputs.dout[0].setpoint,  sizeof(dbk_data.outputs.dout[0].setpoint),     0,                  2};
static const rsm_spn_t dbk_spn_0x201 = { (void*)&dbk_data.outputs.dout[1].setpoint,  sizeof(dbk_data.outputs.dout[0].setpoint),     2,                  2};
static const rsm_spn_t dbk_spn_0x202 = { (void*)&dbk_data.outputs.dout[2].setpoint,  sizeof(dbk_data.outputs.dout[0].setpoint),     4,                  2};
static const rsm_spn_t dbk_spn_0x203 = { (void*)&dbk_data.outputs.dout[3].setpoint,  sizeof(dbk_data.outputs.dout[0].setpoint),     6,                  2};
static const rsm_spn_t dbk_spn_0x204 = { (void*)&dbk_data.outputs.dout[4].setpoint,  sizeof(dbk_data.outputs.dout[0].setpoint),     8,                  2};
static const rsm_spn_t dbk_spn_0x205 = { (void*)&dbk_data.outputs.dout[5].setpoint,  sizeof(dbk_data.outputs.dout[0].setpoint),     10,                 2};
static const rsm_spn_t hmi_spn_0x210 = { (void*)&hmi_data.in.ReelModeTask,              sizeof(hmi_data.in.ReelModeTask),              0,      2};
static const rsm_spn_t hmi_spn_0x211 = { (void*)&hmi_data.in.ReelBtPlus,                sizeof(hmi_data.in.ReelBtPlus),                2,      2};
static const rsm_spn_t hmi_spn_0x212 = { (void*)&hmi_data.in.ReelBtMinus,               sizeof(hmi_data.in.ReelBtMinus),               4,      2};
static const rsm_spn_t hmi_spn_0x213 = { (void*)&hmi_data.in.ReelBtStart,               sizeof(hmi_data.in.ReelBtStart),               6,      2};
static const rsm_spn_t hmi_spn_0x215 = { (void*)&hmi_data.in.DrumModeTask,              sizeof(hmi_data.in.DrumModeTask),              10,     2};
static const rsm_spn_t hmi_spn_0x216 = { (void*)&hmi_data.in.DrumBtPlus,                sizeof(hmi_data.in.DrumBtPlus),                12,     2};
static const rsm_spn_t hmi_spn_0x217 = { (void*)&hmi_data.in.DrumBtMinus,               sizeof(hmi_data.in.DrumBtMinus),               14,     2};
static const rsm_spn_t hmi_spn_0x218 = { (void*)&hmi_data.in.DrumBtStart,               sizeof(hmi_data.in.DrumBtStart),               16,     2};
static const rsm_spn_t hmi_spn_0x219 = { (void*)&hmi_data.in.DrumBtStop,                sizeof(hmi_data.in.DrumBtStop),                18,     2};
static const rsm_spn_t hmi_spn_0x21A = { (void*)&hmi_data.in.DekaBtPlus,                sizeof(hmi_data.in.DekaBtPlus),                20,     2};
static const rsm_spn_t hmi_spn_0x21B = { (void*)&hmi_data.in.DekaBtMinus,               sizeof(hmi_data.in.DekaBtMinus),               22,     2};
static const rsm_spn_t hmi_spn_0x21C = { (void*)&hmi_data.in.DekaBtStart,               sizeof(hmi_data.in.DekaBtStart),               24,     2};
static const rsm_spn_t hmi_spn_0x21D = { (void*)&hmi_data.in.FanModeTask,               sizeof(hmi_data.in.FanModeTask),               26,     2};
static const rsm_spn_t hmi_spn_0x21E = { (void*)&hmi_data.in.FanBtPlus,                 sizeof(hmi_data.in.FanBtPlus),                 28,     2};
static const rsm_spn_t hmi_spn_0x21F = { (void*)&hmi_data.in.FanBtMinus,                sizeof(hmi_data.in.FanBtMinus),                30,     2};
static const rsm_spn_t hmi_spn_0x220 = { (void*)&hmi_data.in.FanBtStart,                sizeof(hmi_data.in.FanBtStart),                32,     2};
static const rsm_spn_t hmi_spn_0x221 = { (void*)&hmi_data.in.FanBtStop,                 sizeof(hmi_data.in.FanBtStop),                 34,     2};
static const rsm_spn_t hmi_spn_0x222 = { (void*)&hmi_data.in.GstCalibrateStart,         sizeof(hmi_data.in.GstCalibrateStart),         36,     2};
static const rsm_spn_t hmi_spn_0x223 = { (void*)&hmi_data.in.GstCalibrateStop,          sizeof(hmi_data.in.GstCalibrateStop),          38,     2};
static const rsm_spn_t hmi_spn_0x224 = { (void*)&hmi_data.in.BunkerRoofClbrStartOpen,   sizeof(hmi_data.in.BunkerRoofClbrStartOpen),   40,     2};
static const rsm_spn_t hmi_spn_0x225 = { (void*)&hmi_data.in.BunkerRoofClbrStartClose,  sizeof(hmi_data.in.BunkerRoofClbrStartClose),  42,     2};
static const rsm_spn_t hmi_spn_0x226 = { (void*)&hmi_data.in.AugerClbrOpenTask,         sizeof(hmi_data.in.AugerClbrOpenTask),         44,     2};
static const rsm_spn_t hmi_spn_0x227 = { (void*)&hmi_data.in.AugerClbrCloseTask,        sizeof(hmi_data.in.AugerClbrCloseTask),        46,     2};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t dbk_spn_0x300 = { (void*)&dbk_data.outputs.dout[0].status,    sizeof(dbk_data.outputs.dout[0].status),       0,                  4};
static const rsm_spn_t dbk_spn_0x301 = { (void*)&dbk_data.outputs.dout[1].status,    sizeof(dbk_data.outputs.dout[0].status),       4,                  4};
static const rsm_spn_t dbk_spn_0x302 = { (void*)&dbk_data.outputs.dout[2].status,    sizeof(dbk_data.outputs.dout[0].status),       8,                  4};
static const rsm_spn_t dbk_spn_0x303 = { (void*)&dbk_data.outputs.dout[3].status,    sizeof(dbk_data.outputs.dout[0].status),       12,                 4};
static const rsm_spn_t dbk_spn_0x304 = { (void*)&dbk_data.outputs.dout[4].status,    sizeof(dbk_data.outputs.dout[0].status),       16,                 4};
static const rsm_spn_t dbk_spn_0x305 = { (void*)&dbk_data.outputs.dout[5].status,    sizeof(dbk_data.outputs.dout[0].status),       20,                 4};

static const rsm_spn_t hmi_spn_0x300 = { (void*)&hmi_data.out.BunkerStatus,      sizeof(hmi_data.out.BunkerStatus),             0,                  4};
static const rsm_spn_t hmi_spn_0x301 = { (void*)&hmi_data.out.AugerStatus,       sizeof(hmi_data.out.AugerStatus),              4,                  4};
static const rsm_spn_t hmi_spn_0x302 = { (void*)&hmi_data.out.NkStatus,          sizeof(hmi_data.out.NkStatus),                 8,                  4};
static const rsm_spn_t hmi_spn_0x303 = { (void*)&hmi_data.out.IrsValok,          sizeof(hmi_data.out.IrsValok),                 16,                 4};
static const rsm_spn_t hmi_spn_0x304 = { (void*)&hmi_data.out.ChairStatus,       sizeof(hmi_data.out.ChairStatus),              20,                 4};
static const rsm_spn_t hmi_spn_0x305 = { (void*)&hmi_data.out.DieselFilter,      sizeof(hmi_data.out.DieselFilter),             24,                 4};
static const rsm_spn_t hmi_spn_0x306 = { (void*)&hmi_data.out.BunkerRoofStatus,  sizeof(hmi_data.out.BunkerRoofStatus),         28,                 4};
static const rsm_spn_t hmi_spn_0x307 = { (void*)&hmi_data.out.MsuOnStatus,       sizeof(hmi_data.out.MsuOnStatus),              0,                  4};
static const rsm_spn_t hmi_spn_0x308 = { (void*)&hmi_data.out.NkOnStatus,        sizeof(hmi_data.out.NkOnStatus),               4,                  4};
static const rsm_spn_t hmi_spn_0x309 = { (void*)&hmi_data.out.GstAllow,          sizeof(hmi_data.out.GstAllow),                 8,                  4};
static const rsm_spn_t hmi_spn_0x30A = { (void*)&hmi_data.out.GstCalibrateStatus,sizeof(hmi_data.out.GstCalibrateStatus),       16,                 4};
static const rsm_spn_t hmi_spn_0x30B = { (void*)&hmi_data.out.GstNeutral,        sizeof(hmi_data.out.GstNeutral),               20,                 4};
static const rsm_spn_t hmi_spn_0x30C = { (void*)&hmi_data.out.GstDirection,      sizeof(hmi_data.out.GstDirection),             24,                 4};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t dbk_spn_0x400 = { (void*)&dbk_data.outputs.dout[0].mode,      sizeof(dbk_data.outputs.dout[0].mode),         0,                  4};
static const rsm_spn_t dbk_spn_0x401 = { (void*)&dbk_data.outputs.dout[1].mode,      sizeof(dbk_data.outputs.dout[0].mode),         4,                  4};
static const rsm_spn_t dbk_spn_0x402 = { (void*)&dbk_data.outputs.dout[2].mode,      sizeof(dbk_data.outputs.dout[0].mode),         8,                  4};
static const rsm_spn_t dbk_spn_0x403 = { (void*)&dbk_data.outputs.dout[3].mode,      sizeof(dbk_data.outputs.dout[0].mode),         12,                 4};
static const rsm_spn_t dbk_spn_0x404 = { (void*)&dbk_data.outputs.dout[4].mode,      sizeof(dbk_data.outputs.dout[0].mode),         16,                 4};
static const rsm_spn_t dbk_spn_0x405 = { (void*)&dbk_data.outputs.dout[5].mode,      sizeof(dbk_data.outputs.dout[0].mode),         20,                 4};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t dbk_spn_0x500 = { (void*)&dbk_data.inputs.ai[12].val,         sizeof(dbk_data.inputs.ai[0].val),             0,                  16};
static const rsm_spn_t dbk_spn_0x501 = { (void*)&dbk_data.inputs.ai[13].val,         sizeof(dbk_data.inputs.ai[0].val),             16,                 16};
static const rsm_spn_t dbk_spn_0x502 = { (void*)&dbk_data.inputs.ai[14].val,         sizeof(dbk_data.inputs.ai[0].val),             32,                 16};
static const rsm_spn_t dbk_spn_0x503 = { (void*)&dbk_data.inputs.ai[15].val,         sizeof(dbk_data.inputs.ai[0].val),             0,                  16};
static const rsm_spn_t dbk_spn_0x504 = { (void*)&dbk_data.inputs.ai[16].val,         sizeof(dbk_data.inputs.ai[0].val),             16,                 16};
static const rsm_spn_t dbk_spn_0x505 = { (void*)&dbk_data.inputs.ai[17].val,         sizeof(dbk_data.inputs.ai[0].val),             32,                 16};
static const rsm_spn_t dbk_spn_0x506 = { (void*)&dbk_data.inputs.ai[18].val,         sizeof(dbk_data.inputs.ai[0].val),             0,                  16};
static const rsm_spn_t dbk_spn_0x507 = { (void*)&dbk_data.inputs.ai[19].val,         sizeof(dbk_data.inputs.ai[0].val),             16,                 16};
static const rsm_spn_t dbk_spn_0x508 = { (void*)&dbk_data.inputs.ai[20].val,         sizeof(dbk_data.inputs.ai[0].val),             32,                 16};
static const rsm_spn_t dbk_spn_0x520 = { (void*)&dbk_data.inputs.ni[0].freq,         sizeof(dbk_data.inputs.ni[0].freq),            0,                  16};
static const rsm_spn_t dbk_spn_0x521 = { (void*)&dbk_data.inputs.ni[1].freq,         sizeof(dbk_data.inputs.ni[0].freq),            16,                 16};
static const rsm_spn_t dbk_spn_0x522 = { (void*)&dbk_data.inputs.ni[2].freq,         sizeof(dbk_data.inputs.ni[0].freq),            32,                 16};
static const rsm_spn_t dbk_spn_0x523 = { (void*)&dbk_data.inputs.ni[3].freq,         sizeof(dbk_data.inputs.ni[0].freq),            0,                  16};
static const rsm_spn_t dbk_spn_0x524 = { (void*)&dbk_data.inputs.ni[4].freq,         sizeof(dbk_data.inputs.ni[0].freq),            16,                 16};
static const rsm_spn_t dbk_spn_0x525 = { (void*)&dbk_data.inputs.ni[5].freq,         sizeof(dbk_data.inputs.ni[0].freq),            32,                 16};
static const rsm_spn_t dbk_spn_0x526 = { (void*)&dbk_data.inputs.ni[6].freq,         sizeof(dbk_data.inputs.ni[0].freq),            0,                  16};
static const rsm_spn_t dbk_spn_0x527 = { (void*)&dbk_data.inputs.ni[7].freq,         sizeof(dbk_data.inputs.ni[0].freq),            16,                 16};
static const rsm_spn_t dbk_spn_0x528 = { (void*)&dbk_data.inputs.ni[8].freq,         sizeof(dbk_data.inputs.ni[0].freq),            32,                 16};
static const rsm_spn_t dbk_spn_0x529 = { (void*)&dbk_data.inputs.ni[9].freq,         sizeof(dbk_data.inputs.ni[0].freq),            0,                  16};
static const rsm_spn_t dbk_spn_0x52a = { (void*)&dbk_data.inputs.ni[10].freq,        sizeof(dbk_data.inputs.ni[0].freq),            16,                 16};
static const rsm_spn_t dbk_spn_0x52b = { (void*)&dbk_data.inputs.ni[11].freq,        sizeof(dbk_data.inputs.ni[0].freq),            32,                 16};

static const rsm_spn_t hmi_spn_0x500 = { (void*)&hmi_data.out.ReelFreqTask,            sizeof(hmi_data.out.ReelFreqTask),            0,    16};
static const rsm_spn_t hmi_spn_0x501 = { (void*)&hmi_data.out.ReelFreqFact,            sizeof(hmi_data.out.ReelFreqFact),            16,   16};
static const rsm_spn_t hmi_spn_0x502 = { (void*)&hmi_data.out.DrumFreqTask,            sizeof(hmi_data.out.DrumFreqTask),            32,   16};
static const rsm_spn_t hmi_spn_0x503 = { (void*)&hmi_data.out.DrumFreqFact,            sizeof(hmi_data.out.DrumFreqTask),            0,    16};
static const rsm_spn_t hmi_spn_0x504 = { (void*)&hmi_data.out.DekaDeltaTask,           sizeof(hmi_data.out.DekaDeltaTask),           16,   16};
static const rsm_spn_t hmi_spn_0x505 = { (void*)&hmi_data.out.DekaDeltaFact,           sizeof(hmi_data.out.DekaDeltaFact),           32,   16};
static const rsm_spn_t hmi_spn_0x506 = { (void*)&hmi_data.out.FanFreqTask,             sizeof(hmi_data.out.FanFreqTask),             0,    16};
static const rsm_spn_t hmi_spn_0x507 = { (void*)&hmi_data.out.FanFreqFact,             sizeof(hmi_data.out.FanFreqFact),             16,   16};
static const rsm_spn_t hmi_spn_0x508 = { (void*)&hmi_data.out.AdaptLenTask,            sizeof(hmi_data.out.AdaptLenTask),            32,   16};
static const rsm_spn_t hmi_spn_0x509 = { (void*)&hmi_data.out.PolovaFreq,              sizeof(hmi_data.out.PolovaFreq),              0,    16};
static const rsm_spn_t hmi_spn_0x50A = { (void*)&hmi_data.out.IrsFreq,                 sizeof(hmi_data.out.IrsFreq),                 16,   16};
static const rsm_spn_t hmi_spn_0x50B = { (void*)&hmi_data.out.TransVelocity,           sizeof(hmi_data.out.TransVelocity),           32,   16};
static const rsm_spn_t hmi_spn_0x50C = { (void*)&hmi_data.out.DieselFreq,              sizeof(hmi_data.out.DieselFreq),              0,    16};
static const rsm_spn_t hmi_spn_0x50D = { (void*)&hmi_data.out.DieselPOil,              sizeof(hmi_data.out.DieselPOil),              16,   16};
static const rsm_spn_t hmi_spn_0x50E = { (void*)&hmi_data.out.ElectroUbat,             sizeof(hmi_data.out.ElectroUbat),             32,   16};
static const rsm_spn_t hmi_spn_0x50F = { (void*)&hmi_data.out.GrainScrewFreq,          sizeof(hmi_data.out.GrainScrewFreq),          0,    16};
static const rsm_spn_t hmi_spn_0x510 = { (void*)&hmi_data.out.SpikeScrewFreq,          sizeof(hmi_data.out.SpikeScrewFreq),          16,   16};
static const rsm_spn_t hmi_spn_0x511 = { (void*)&hmi_data.out.ClearShaftFreq,          sizeof(hmi_data.out.ClearShaftFreq),          32,   16};
static const rsm_spn_t hmi_spn_0x512 = { (void*)&hmi_data.out.GstA,                    sizeof(hmi_data.out.GstA),                    0,    16};
static const rsm_spn_t hmi_spn_0x513 = { (void*)&hmi_data.out.GstB,                    sizeof(hmi_data.out.GstB),                    16,   16};
static const rsm_spn_t hmi_spn_0x514 = { (void*)&hmi_data.out.GstC,                    sizeof(hmi_data.out.GstC),                    32,   16};
static const rsm_spn_t hmi_spn_0x515 = { (void*)&hmi_data.out.GstD,                    sizeof(hmi_data.out.GstD),                    0,    16};
static const rsm_spn_t hmi_spn_0x516 = { (void*)&hmi_data.out.GstValue,                sizeof(hmi_data.out.GstValue),                16,   16};
static const rsm_spn_t hmi_spn_0x517 = { (void*)&hmi_data.out.StrawWalkerFreq,         sizeof(hmi_data.out.StrawWalkerFreq),         32,   16};
static const rsm_spn_t hmi_spn_0x518 = { (void*)&hmi_data.out.BunkerRoofClbrValue,     sizeof(hmi_data.out.BunkerRoofClbrValue),     0,    16};
static const rsm_spn_t hmi_spn_0x519 = { (void*)&hmi_data.out.BunkerRoofClbrOpenFact,  sizeof(hmi_data.out.BunkerRoofClbrOpenFact),  16,   16};
static const rsm_spn_t hmi_spn_0x51A = { (void*)&hmi_data.out.BunkerRoofClbrCloseFact, sizeof(hmi_data.out.BunkerRoofClbrCloseFact), 32,   16};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t hmi_spn_0x600 = { (void*)&hmi_data.in.FanFreqTask,                  sizeof(hmi_data.in.FanFreqTask),             0,    16};
static const rsm_spn_t hmi_spn_0x601 = { (void*)&hmi_data.in.DrumFreqTask,                 sizeof(hmi_data.in.DrumFreqTask),            16,   16};
static const rsm_spn_t hmi_spn_0x602 = { (void*)&hmi_data.in.DekaDeltaTask,                sizeof(hmi_data.in.DekaDeltaTask),           32,   16};
static const rsm_spn_t hmi_spn_0x603 = { (void*)&hmi_data.in.BunkerRoofClbrOpenTask,       sizeof(hmi_data.in.BunkerRoofClbrOpenTask),  0,    16};
static const rsm_spn_t hmi_spn_0x604 = { (void*)&hmi_data.in.BunkerRoofClbrCloseTask,      sizeof(hmi_data.in.BunkerRoofClbrCloseTask), 16,   16};
static const rsm_spn_t hmi_spn_0x605 = { (void*)&hmi_data.in.AdaptLenTask,                 sizeof(hmi_data.in.AdaptLenTask),            32,   16};
static const rsm_spn_t hmi_spn_0x606 = { (void*)&hmi_data.in.ReelFreqFact,                 sizeof(hmi_data.in.ReelFreqFact),            0,    16};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t dbk_spn_0x700 = { (void*)&dbk_data.inputs.ni[0].cntr,         sizeof(dbk_data.inputs.ni[0].cntr),            0,                  8};
static const rsm_spn_t dbk_spn_0x701 = { (void*)&dbk_data.inputs.ni[1].cntr,         sizeof(dbk_data.inputs.ni[0].cntr),            8,                  8};
static const rsm_spn_t dbk_spn_0x702 = { (void*)&dbk_data.inputs.ni[2].cntr,         sizeof(dbk_data.inputs.ni[0].cntr),            16,                 8};
static const rsm_spn_t dbk_spn_0x703 = { (void*)&dbk_data.inputs.ni[3].cntr,         sizeof(dbk_data.inputs.ni[0].cntr),            24,                 8};
static const rsm_spn_t dbk_spn_0x704 = { (void*)&dbk_data.inputs.ni[4].cntr,         sizeof(dbk_data.inputs.ni[0].cntr),            32,                 8};
static const rsm_spn_t dbk_spn_0x705 = { (void*)&dbk_data.inputs.ni[5].cntr,         sizeof(dbk_data.inputs.ni[0].cntr),            40,                 8};
static const rsm_spn_t dbk_spn_0x706 = { (void*)&dbk_data.inputs.ni[6].cntr,         sizeof(dbk_data.inputs.ni[0].cntr),            0,                  8};
static const rsm_spn_t dbk_spn_0x707 = { (void*)&dbk_data.inputs.ni[7].cntr,         sizeof(dbk_data.inputs.ni[0].cntr),            8,                  8};
static const rsm_spn_t dbk_spn_0x708 = { (void*)&dbk_data.inputs.ni[8].cntr,         sizeof(dbk_data.inputs.ni[0].cntr),            16,                 8};
static const rsm_spn_t dbk_spn_0x709 = { (void*)&dbk_data.inputs.ni[9].cntr,         sizeof(dbk_data.inputs.ni[0].cntr),            24,                 8};
static const rsm_spn_t dbk_spn_0x70a = { (void*)&dbk_data.inputs.ni[10].cntr,        sizeof(dbk_data.inputs.ni[0].cntr),            32,                 8};
static const rsm_spn_t dbk_spn_0x70b = { (void*)&dbk_data.inputs.ni[11].cntr,        sizeof(dbk_data.inputs.ni[0].cntr),            40,                 8};

static const rsm_spn_t hmi_spn_0x700 = { (void*)&hmi_data.out.BunkerFullProcent,       sizeof(hmi_data.out.BunkerFullProcent),      0,     8};
static const rsm_spn_t hmi_spn_0x701 = { (void*)&hmi_data.out.DieselLoad,              sizeof(hmi_data.out.DieselLoad),             8,     8};
static const rsm_spn_t hmi_spn_0x702 = { (void*)&hmi_data.out.DieselTemp,              sizeof(hmi_data.out.DieselTemp),             16,    8};
static const rsm_spn_t hmi_spn_0x703 = { (void*)&hmi_data.out.TransTemp,               sizeof(hmi_data.out.TransTemp),              24,    8};
static const rsm_spn_t hmi_spn_0x704 = { (void*)&hmi_data.out.DieselFuelTank,          sizeof(hmi_data.out.DieselFuelTank),         32,    8};
static const rsm_spn_t hmi_spn_0x705 = { (void*)&hmi_data.out.DieselFilterProcent,     sizeof(hmi_data.out.DieselFilterProcent),    40,    8};
static const rsm_spn_t hmi_spn_0x706 = { (void*)&hmi_data.out.BunkerRoofProcent,       sizeof(hmi_data.out.BunkerRoofProcent),      0,     8};
static const rsm_spn_t hmi_spn_0x707 = { (void*)&hmi_data.out.AugerClbrOpenFact,       sizeof(hmi_data.out.AugerClbrOpenFact),      8,     8};
static const rsm_spn_t hmi_spn_0x708 = { (void*)&hmi_data.out.AugerClbrCloseFact,      sizeof(hmi_data.out.AugerClbrCloseFact),     16,    8};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Lists of SPN for every RSM ID */
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *dbk_rsm_id_0x0100_spn_list[] = {&dbk_spn_0x100,&dbk_spn_0x101,&dbk_spn_0x102,&dbk_spn_0x103,&dbk_spn_0x104,&dbk_spn_0x105,&dbk_spn_0x106,&dbk_spn_0x107,
                                                    &dbk_spn_0x108,&dbk_spn_0x109,&dbk_spn_0x10A,&dbk_spn_0x10B,&dbk_spn_0x10C,&dbk_spn_0x10D,&dbk_spn_0x10E,&dbk_spn_0x10F,
                                                    &dbk_spn_0x110,&dbk_spn_0x111,&dbk_spn_0x112,&dbk_spn_0x113,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0100_spn_list[] = {&hmi_spn_0x100,&hmi_spn_0x101,&hmi_spn_0x102,&hmi_spn_0x103,&hmi_spn_0x104,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *dbk_rsm_id_0x0200_spn_list[] = {&dbk_spn_0x200,&dbk_spn_0x201,&dbk_spn_0x202,&dbk_spn_0x203,&dbk_spn_0x204,&dbk_spn_0x205,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0210_spn_list[] = {&hmi_spn_0x210,&hmi_spn_0x211,&hmi_spn_0x212,&hmi_spn_0x213,&hmi_spn_0x215,
                                                        &hmi_spn_0x216,&hmi_spn_0x217,&hmi_spn_0x218,&hmi_spn_0x219,&hmi_spn_0x21A,&hmi_spn_0x21B,
                                                        &hmi_spn_0x21C,&hmi_spn_0x21D,&hmi_spn_0x21E,&hmi_spn_0x21F,&hmi_spn_0x220,&hmi_spn_0x221,
                                                        &hmi_spn_0x222,&hmi_spn_0x223,&hmi_spn_0x224,&hmi_spn_0x225,&hmi_spn_0x226,&hmi_spn_0x227,(rsm_spn_t*)NULL};/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *dbk_rsm_id_0x0300_spn_list[] = {&dbk_spn_0x300,&dbk_spn_0x301,&dbk_spn_0x302,&dbk_spn_0x303,&dbk_spn_0x304,&dbk_spn_0x305,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0300_spn_list[] = {&hmi_spn_0x300,&hmi_spn_0x301,&hmi_spn_0x302,&hmi_spn_0x303,
                                                        &hmi_spn_0x304,&hmi_spn_0x305,&hmi_spn_0x306,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0301_spn_list[] = {&hmi_spn_0x307,&hmi_spn_0x308,&hmi_spn_0x309,&hmi_spn_0x30A,
                                                        &hmi_spn_0x30B,&hmi_spn_0x30C,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *dbk_rsm_id_0x0400_spn_list[] = {&dbk_spn_0x400,&dbk_spn_0x401,&dbk_spn_0x402,&dbk_spn_0x403,&dbk_spn_0x404,&dbk_spn_0x405,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *dbk_rsm_id_0x0500_spn_list[] = {&dbk_spn_0x500,&dbk_spn_0x501,&dbk_spn_0x502,(rsm_spn_t*)NULL};
static const rsm_spn_t *dbk_rsm_id_0x0501_spn_list[] = {&dbk_spn_0x503,&dbk_spn_0x504,&dbk_spn_0x505,(rsm_spn_t*)NULL};
static const rsm_spn_t *dbk_rsm_id_0x0502_spn_list[] = {&dbk_spn_0x506,&dbk_spn_0x507,&dbk_spn_0x508,(rsm_spn_t*)NULL};
static const rsm_spn_t *dbk_rsm_id_0x0520_spn_list[] = {&dbk_spn_0x520,&dbk_spn_0x521,&dbk_spn_0x522,(rsm_spn_t*)NULL};
static const rsm_spn_t *dbk_rsm_id_0x0521_spn_list[] = {&dbk_spn_0x523,&dbk_spn_0x524,&dbk_spn_0x525,(rsm_spn_t*)NULL};
static const rsm_spn_t *dbk_rsm_id_0x0522_spn_list[] = {&dbk_spn_0x526,&dbk_spn_0x527,&dbk_spn_0x528,(rsm_spn_t*)NULL};
static const rsm_spn_t *dbk_rsm_id_0x0523_spn_list[] = {&dbk_spn_0x529,&dbk_spn_0x52a,&dbk_spn_0x52b,(rsm_spn_t*)NULL};

static const rsm_spn_t *hmi_rsm_id_0x0500_spn_list[] = {&hmi_spn_0x500,&hmi_spn_0x501,&hmi_spn_0x502,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0501_spn_list[] = {&hmi_spn_0x503,&hmi_spn_0x504,&hmi_spn_0x505,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0502_spn_list[] = {&hmi_spn_0x506,&hmi_spn_0x507,&hmi_spn_0x508,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0503_spn_list[] = {&hmi_spn_0x509,&hmi_spn_0x50A,&hmi_spn_0x50B,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0504_spn_list[] = {&hmi_spn_0x50C,&hmi_spn_0x50D,&hmi_spn_0x50E,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0505_spn_list[] = {&hmi_spn_0x50F,&hmi_spn_0x510,&hmi_spn_0x511,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0506_spn_list[] = {&hmi_spn_0x512,&hmi_spn_0x513,&hmi_spn_0x514,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0507_spn_list[] = {&hmi_spn_0x515,&hmi_spn_0x516,&hmi_spn_0x517,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0508_spn_list[] = {&hmi_spn_0x518,&hmi_spn_0x519,&hmi_spn_0x51A,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *hmi_rsm_id_0x0600_spn_list[] = {&hmi_spn_0x600,&hmi_spn_0x601,&hmi_spn_0x602,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0601_spn_list[] = {&hmi_spn_0x603,&hmi_spn_0x604,&hmi_spn_0x605,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0602_spn_list[] = {&hmi_spn_0x606,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
static const rsm_spn_t *dbk_rsm_id_0x0700_spn_list[] = {&dbk_spn_0x700,&dbk_spn_0x701,&dbk_spn_0x702,&dbk_spn_0x703,&dbk_spn_0x704,&dbk_spn_0x705,(rsm_spn_t*)NULL};
static const rsm_spn_t *dbk_rsm_id_0x0701_spn_list[] = {&dbk_spn_0x706,&dbk_spn_0x707,&dbk_spn_0x708,&dbk_spn_0x709,&dbk_spn_0x70a,&dbk_spn_0x70b,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0700_spn_list[] = {&hmi_spn_0x700,&hmi_spn_0x701,&hmi_spn_0x702,&hmi_spn_0x703,&hmi_spn_0x704,&hmi_spn_0x705,(rsm_spn_t*)NULL};
static const rsm_spn_t *hmi_rsm_id_0x0701_spn_list[] = {&hmi_spn_0x706,&hmi_spn_0x707,&hmi_spn_0x708,(rsm_spn_t*)NULL};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Rx RSM ID List */
static const rx_rsm_pgn_t rx_pgn_list[] =
{
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_PU,         RSM_ID_0x1000,  pu_rsm_id_0x01000_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_PU,         RSM_ID_0x100,   pu_rsm_id_0x0100_spn_list},
        {CAN_J1939_PROP_PEER2PEER,  ADDRESS_DBK,        RSM_ID_0x210,   hmi_rsm_id_0x0210_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_PU,         RSM_ID_0x300,   pu_rsm_id_0x0300_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_PU,         RSM_ID_0x301,   pu_rsm_id_0x0301_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_PU,         RSM_ID_0x500,   pu_rsm_id_0x0500_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_PU,         RSM_ID_0x501,   pu_rsm_id_0x0501_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_DBK,        RSM_ID_0x100,   dbk_rsm_id_0x0100_spn_list},
        {CAN_J1939_PROP_PEER2PEER,  ADDRESS_DBK,        RSM_ID_0x300,   dbk_rsm_id_0x0300_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_DBK,        RSM_ID_0x500,   dbk_rsm_id_0x0500_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_DBK,        RSM_ID_0x501,   dbk_rsm_id_0x0501_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_DBK,        RSM_ID_0x502,   dbk_rsm_id_0x0502_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_DBK,        RSM_ID_0x520,   dbk_rsm_id_0x0520_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_DBK,        RSM_ID_0x521,   dbk_rsm_id_0x0521_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_DBK,        RSM_ID_0x522,   dbk_rsm_id_0x0522_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_DBK,        RSM_ID_0x523,   dbk_rsm_id_0x0523_spn_list},
        {CAN_J1939_PROP_PEER2PEER,  ADDRESS_DBK,        RSM_ID_0x600,   hmi_rsm_id_0x0600_spn_list},
        {CAN_J1939_PROP_PEER2PEER,  ADDRESS_DBK,        RSM_ID_0x601,   hmi_rsm_id_0x0601_spn_list},
        {CAN_J1939_PROP_PEER2PEER,  ADDRESS_DBK,        RSM_ID_0x602,   hmi_rsm_id_0x0602_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_DBK,        RSM_ID_0x700,   dbk_rsm_id_0x0700_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_DBK,        RSM_ID_0x701,   dbk_rsm_id_0x0701_spn_list},
};
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/* Tx RSM ID List */
static const tx_rsm_pgn_t tx_pgn_list[] =
{
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x100,  hmi_rsm_id_0x0100_spn_list},
        {CAN_J1939_PROP_PEER2PEER,  ADDRESS_PU,         RSM_ID_0x200,  pu_rsm_id_0x0200_spn_list},
        {CAN_J1939_PROP_PEER2PEER,  ADDRESS_PU,         RSM_ID_0x201,  pu_rsm_id_0x0201_spn_list},
        {CAN_J1939_PROP_PEER2PEER,  ADDRESS_PU,         RSM_ID_0x600,  pu_rsm_id_0x0600_spn_list},
        {CAN_J1939_PROP_PEER2PEER,  ADDRESS_DBK,        RSM_ID_0x200,  dbk_rsm_id_0x0200_spn_list},
        {CAN_J1939_PROP_PEER2PEER,  ADDRESS_DBK,        RSM_ID_0x400,  dbk_rsm_id_0x0400_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x300,  hmi_rsm_id_0x0300_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x301,  hmi_rsm_id_0x0301_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x500,  hmi_rsm_id_0x0500_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x501,  hmi_rsm_id_0x0501_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x502,  hmi_rsm_id_0x0502_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x503,  hmi_rsm_id_0x0503_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x504,  hmi_rsm_id_0x0504_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x505,  hmi_rsm_id_0x0505_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x506,  hmi_rsm_id_0x0506_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x507,  hmi_rsm_id_0x0507_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x508,  hmi_rsm_id_0x0508_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x700,  hmi_rsm_id_0x0700_spn_list},
        {CAN_J1939_PROP_BROADCAST,  ADDRESS_BRCST_RSM,  RSM_ID_0x701,  hmi_rsm_id_0x0701_spn_list},
};

#endif /* CAN_RSM_PROTOCOL_DATA_H */
