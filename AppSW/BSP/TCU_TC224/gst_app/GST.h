/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: GST.h
 *
 * Code generated for Simulink model 'GST'.
 *
 * Model version                  : 1.855
 * Simulink Coder version         : 9.6 (R2021b) 14-May-2021
 * C/C++ source code generated on : Tue Aug  9 17:54:23 2022
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_GST_h_
#define RTW_HEADER_GST_h_
#include <math.h>
#ifndef GST_COMMON_INCLUDES_
#define GST_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* GST_COMMON_INCLUDES_ */

#include "GST_types.h"

/* Macros for accessing real-time model data structure */

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  int64_T PrevY;                       /* '<S19>/A5' */
  int64_T PrevY_d;                     /* '<S18>/A5' */
  int32_T DataTypeConversion9;         /* '<Root>/Data Type Conversion9' */
  int32_T DataTypeConversion10;        /* '<Root>/Data Type Conversion10' */
  int32_T Lock_PrF;                    /* '<Root>/Control_GST' */
  int32_T Lock_PrB;                    /* '<Root>/Control_GST' */
  int32_T A;                           /* '<Root>/CalibrationGstMcm' */
  int32_T B;                           /* '<Root>/CalibrationGstMcm' */
  int32_T C;                           /* '<Root>/CalibrationGstMcm' */
  int32_T D;                           /* '<Root>/CalibrationGstMcm' */
  int32_T Lock_Pr;                     /* '<Root>/Control_GST' */
  int32_T d;                           /* '<Root>/Control_GST' */
  int32_T d_f;                         /* '<Root>/CalibrationGstMcm' */
  int32_T Q;                           /* '<Root>/CalibrationGstMcm' */
  int32_T Dr;                          /* '<Root>/CalibrationGstMcm' */
  int32_T Dd;                          /* '<Root>/CalibrationGstMcm' */
  uint16_T DataTypeConversion12;       /* '<Root>/Data Type Conversion12' */
  uint16_T DataTypeConversion7;        /* '<Root>/Data Type Conversion7' */
  uint16_T temporalCounter_i1;         /* '<Root>/CalibrationGstMcm' */
  uint8_T is_active_c7_GST;            /* '<Root>/Time1' */
  uint8_T is_c7_GST;                   /* '<Root>/Time1' */
  uint8_T temporalCounter_i1_g;        /* '<Root>/Time1' */
  uint8_T is_active_c4_GST;            /* '<Root>/Time' */
  uint8_T is_c4_GST;                   /* '<Root>/Time' */
  uint8_T temporalCounter_i1_m;        /* '<Root>/Time' */
  uint8_T is_active_c3_GST;            /* '<Root>/Control_GST' */
  uint8_T is_Napravlenie_peremeshenia; /* '<Root>/Control_GST' */
  uint8_T is_Procenty;                 /* '<Root>/Control_GST' */
  uint8_T is_Znachenie_zadania;        /* '<Root>/Control_GST' */
  uint8_T is_Neytral;                  /* '<Root>/Control_GST' */
  uint8_T temporalCounter_i1_i;        /* '<Root>/Control_GST' */
  uint8_T temporalCounter_i2;          /* '<Root>/Control_GST' */
  uint8_T is_active_c2_GST;            /* '<Root>/Check_C_N' */
  uint8_T is_c2_GST;                   /* '<Root>/Check_C_N' */
  uint8_T temporalCounter_i1_c;        /* '<Root>/Check_C_N' */
  uint8_T is_active_c1_GST;            /* '<Root>/CalibrationGstMcm' */
  uint8_T is_c1_GST;                   /* '<Root>/CalibrationGstMcm' */
  uint8_T is_cikl;                     /* '<Root>/CalibrationGstMcm' */
  boolean_T Sign;                      /* '<Root>/Time1' */
  boolean_T BACK_GST;                  /* '<Root>/Control_GST' */
  boolean_T bloking;                   /* '<Root>/Check_C_N' */
  boolean_T CalibrOn;                  /* '<Root>/CalibrationGstMcm' */
} DW_GST_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  boolean_T inExtNeutral;              /* '<Root>/inExtNeutral' */
  int32_T inExtJoystick;               /* '<Root>/inExtJoystick' */
  boolean_T inNetCalibrateStart;       /* '<Root>/inNetCalibrateStart' */
  int16_T inMemDriveMin;               /* '<Root>/inMemDriveMin' */
  int16_T inMemDriveMax;               /* '<Root>/inMemDriveMax' */
  int16_T inMemRearMin;                /* '<Root>/inMemRearMin' */
  int16_T inMemRearMax;                /* '<Root>/inMemRearMax' */
  boolean_T inBspNeutralU;             /* '<Root>/inBspNeutralU' */
  boolean_T inBspPWMDriveBreak;        /* '<Root>/inBspPWMDriveBreak' */
  boolean_T inBspPWMRearBreak;         /* '<Root>/inBspPWMRearBreak' */
  boolean_T inBspStopLEDBreak;         /* '<Root>/inBspStopLEDBreak' */
  boolean_T inExtFilterClogged;        /* '<Root>/inExtFilterClogged' */
  boolean_T inNetLimitSpeed;           /* '<Root>/inNetLimitSpeed' */
  int16_T inComplectDriveIMax;         /* '<Root>/inComplectDriveIMax' */
  int16_T inComplectDriveIMin;         /* '<Root>/inComplectDriveIMin' */
  int32_T inDbgFiltr;                  /* '<Root>/inDbgFiltr' */
  uint16_T inDieselRate;               /* '<Root>/inDieselRate' */
  boolean_T inNetParking;              /* '<Root>/inNetParking' */
  boolean_T inNetCalibrateStop;        /* '<Root>/inNetCalibrateStop' */
  int16_T inComplectRearIMax;          /* '<Root>/inComplectRearIMax' */
  int16_T inComplectRearIMin;          /* '<Root>/inComplectRearIMin' */
  int16_T inExtDriveI;                 /* '<Root>/inExtDriveI' */
  int16_T inExtRearI;                  /* '<Root>/inExtRearI' */
  boolean_T inBspPWMDriveShort;        /* '<Root>/inBspPWMDriveShort' */
  boolean_T inBspPWMRearShort;         /* '<Root>/inBspPWMRearShort' */
  boolean_T inBspStopLEDShort;         /* '<Root>/inBspStopLEDShort' */
  boolean_T inMemCalibrateOk;          /* '<Root>/inMemCalibrateOk' */
  int32_T inMemdDOWN;                  /* '<Root>/inMemdDOWN' */
  int32_T IinMemdUP;                   /* '<Root>/IinMemdUP' */
} ExtU_GST_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  int16_T outNetJoystick;              /* '<Root>/outNetJoystick' */
  boolean_T outExtStopLED;             /* '<Root>/outExtStopLED' */
  int16_T outExtPWMDrive;              /* '<Root>/outExtPWMDrive' */
  int16_T outExtPWMRear;               /* '<Root>/outExtPWMRear' */
  int16_T outNetDriveMin;              /* '<Root>/outNetDriveMin' */
  int16_T outNetDriveMax;              /* '<Root>/outNetDriveMax' */
  int16_T outNetRearMin;               /* '<Root>/outNetRearMin' */
  int16_T outNetRearMax;               /* '<Root>/outNetRearMax' */
  uint8_T outNetCalibrateCmd;          /* '<Root>/outNetCalibrateCmd' */
  uint32_T outNetCtrlError;            /* '<Root>/outNetCtrlError' */
  boolean_T outNetNeural;              /* '<Root>/outNetNeural' */
  uint32_T outNetTechError;            /* '<Root>/outNetTechError' */
  boolean_T outNetCalibrateAllow;      /* '<Root>/outNetCalibrateAllow' */
  uint8_T outNetMode;                  /* '<Root>/outNetMode' */
  uint8_T outDbdSostCalibr;            /* '<Root>/outDbdSostCalibr' */
  int32_T outMemdDOWN;                 /* '<Root>/outMemdDOWN' */
  int32_T outMemdUP;                   /* '<Root>/outMemdUP' */
} ExtY_GST_T;

/* Block signals and states (default storage) */
extern DW_GST_T GST_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_GST_T GST_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_GST_T GST_Y;

/* Model entry point functions */
extern void GST_initialize(void);
extern void GST_step(void);
extern void GST_terminate(void);

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<Root>/Logical Operator2' : Unused code path elimination
 * Block '<S22>/Data Type Duplicate' : Unused code path elimination
 * Block '<S22>/Data Type Propagation' : Unused code path elimination
 * Block '<S24>/Data Type Duplicate' : Unused code path elimination
 * Block '<S24>/Data Type Propagation' : Unused code path elimination
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'GST'
 * '<S1>'   : 'GST/CalibrationGstMcm'
 * '<S2>'   : 'GST/Check_C_N'
 * '<S3>'   : 'GST/Compare To Constant'
 * '<S4>'   : 'GST/Compare To Constant1'
 * '<S5>'   : 'GST/Compare To Constant10'
 * '<S6>'   : 'GST/Compare To Constant11'
 * '<S7>'   : 'GST/Compare To Constant12'
 * '<S8>'   : 'GST/Compare To Constant2'
 * '<S9>'   : 'GST/Compare To Constant3'
 * '<S10>'  : 'GST/Compare To Constant4'
 * '<S11>'  : 'GST/Compare To Constant5'
 * '<S12>'  : 'GST/Compare To Constant6'
 * '<S13>'  : 'GST/Compare To Constant7'
 * '<S14>'  : 'GST/Compare To Constant8'
 * '<S15>'  : 'GST/Compare To Zero'
 * '<S16>'  : 'GST/Compare To Zero2'
 * '<S17>'  : 'GST/Control_GST'
 * '<S18>'  : 'GST/Subsystem'
 * '<S19>'  : 'GST/Subsystem1'
 * '<S20>'  : 'GST/Time'
 * '<S21>'  : 'GST/Time1'
 * '<S22>'  : 'GST/Subsystem/Saturation Dynamic'
 * '<S23>'  : 'GST/Subsystem1/Compare To Zero1'
 * '<S24>'  : 'GST/Subsystem1/Saturation Dynamic'
 */
#endif                                 /* RTW_HEADER_GST_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
