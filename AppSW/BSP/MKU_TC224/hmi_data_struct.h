/*
 * hmi_data_struct.h
 *
 *  Created on: 4 рту. 2022 у.
 *      Author: 038070
 */

#ifndef BSP_DBK12_TC234_HMI_DATA_STRUCT_H_
#define BSP_DBK12_TC234_HMI_DATA_STRUCT_H_

typedef struct
{
    struct
    {
        uint16_t    Request;
        uint16_t    ReelFreqFact;
        uint16_t    DrumFreqTask;
        uint16_t    DekaDeltaTask;
        uint16_t    FanFreqTask;
        uint16_t    AdaptLenTask;
        uint16_t    BunkerRoofClbrOpenTask;
        uint16_t    BunkerRoofClbrCloseTask;
        uint8_t     ReelModeTask;
        uint8_t     ReelBtPlus;
        uint8_t     ReelBtMinus;
        uint8_t     ReelBtStart;
        uint8_t     DrumModeTask;
        uint8_t     DrumBtPlus;
        uint8_t     DrumBtMinus;
        uint8_t     DrumBtStart;
        uint8_t     DrumBtStop;
        uint8_t     DekaBtPlus;
        uint8_t     DekaBtMinus;
        uint8_t     DekaBtStart;
        uint8_t     FanModeTask;
        uint8_t     FanBtPlus;
        uint8_t     FanBtMinus;
        uint8_t     FanBtStart;
        uint8_t     FanBtStop;
        uint8_t     GstCalibrateStart;
        uint8_t     GstCalibrateStop;
        uint8_t     BunkerRoofClbrStartOpen;
        uint8_t     BunkerRoofClbrStartClose;
        uint8_t     AugerClbrOpenTask;
        uint8_t     AugerClbrCloseTask;
    }in;
    struct
    {
        uint16_t    ReelFreqTask;
        uint16_t    ReelFreqFact;
        uint16_t    DrumFreqTask;
        uint16_t    DrumFreqFact;
        uint16_t    DekaDeltaTask;
        uint16_t    DekaDeltaFact;
        uint16_t    FanFreqTask;
        uint16_t    FanFreqFact;
        uint16_t    AdaptLenTask;
        uint16_t    PolovaFreq;
        uint16_t    IrsFreq;
        uint16_t    TransVelocity;
        uint16_t    DieselFreq;
        uint16_t    DieselPOil;
        uint16_t    ElectroUbat;
        uint16_t    GrainScrewFreq;
        uint16_t    SpikeScrewFreq;
        uint16_t    ClearShaftFreq;
        uint16_t    GstA;
        uint16_t    GstB;
        uint16_t    GstC;
        uint16_t    GstD;
        uint16_t    GstValue;
        uint16_t    StrawWalkerFreq;
        uint16_t    BunkerRoofClbrValue;
        uint16_t    BunkerRoofClbrOpenFact;
        uint16_t    BunkerRoofClbrCloseFact;
        uint8_t     BunkerFullProcent;
        uint8_t     ReelModeFact;
        uint8_t     DrumModeFact;
        uint8_t     FanModeFact;
        uint8_t     DieselLoad;
        uint8_t     IsRoad;
        uint8_t     IsParking;
        uint8_t     BunkerStatus;
        uint8_t     AugerStatus;
        uint8_t     NkStatus;
        uint8_t     IrsValok;
        uint8_t     ChairStatus;
        uint8_t     DieselFilter;
        uint8_t     BunkerRoofStatus;
        uint8_t     MsuOnStatus;
        uint8_t     NkOnStatus;
        uint8_t     DieselTemp;
        uint8_t     TransTemp;
        uint8_t     DieselFuelTank;
        uint8_t     DieselFilterProcent;
        uint8_t     BunkerRoofProcent;
        uint8_t     GstAllow;
        uint8_t     GstCalibrateStatus;
        uint8_t     GstNeutral;
        uint8_t     GstDirection;
        uint8_t     AugerClbrOpenFact;
        uint8_t     AugerClbrCloseFact;
    }out;
}hmi_data_t;
/*---------------------------------------------------------------------------------------------------------------------------------------*/
extern hmi_data_t hmi_data,hmi_data_old;
#endif /* BSP_DBK12_TC234_HMI_DATA_STRUCT_H_ */
