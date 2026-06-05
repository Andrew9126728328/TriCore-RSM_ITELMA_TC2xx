/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MSURegulator.h
 *
 * Code generated for Simulink model 'MSURegulator'.
 *
 * Model version                  : 1.306
 * Simulink Coder version         : 9.6 (R2021b) 14-May-2021
 * C/C++ source code generated on : Fri Jun 17 14:26:06 2022
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Infineon->TriCore
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#ifndef RTW_HEADER_MSURegulator_h_
#define RTW_HEADER_MSURegulator_h_
#ifndef MSURegulator_COMMON_INCLUDES_
#define MSURegulator_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* MSURegulator_COMMON_INCLUDES_ */

/* Child system includes */
#include "Auto_Mode.h"
#include "Manual_Mode.h"

/* Model Code Variants */

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmGetErrorStatusPointer
#define rtmGetErrorStatusPointer(rtm)  ((const char_T **)(&((rtm)->errorStatus)))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM_MSURegulator_T RT_MODEL_MSURegulator_T;

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  MdlrefDW_Auto_Mode_T Auto_Mode_InstanceData;/* '<Root>/Auto_Mode' */
  MdlrefDW_Manual_Mode_T Manual_Mode_InstanceData;/* '<Root>/Manual_Mode' */
  real_T DiscreteTimeIntegrator1_DSTATE;/* '<S3>/Discrete-Time Integrator1' */
  int32_T Task_W;                      /* '<Root>/Task' */
  int32_T M10;                         /* '<Root>/Task' */
  int32_T P10;                         /* '<Root>/Task' */
  int32_T i;                           /* '<Root>/Task' */
  int32_T T;                           /* '<Root>/Task' */
  int32_T G;                           /* '<Root>/Task' */
  int8_T DiscreteTimeIntegrator1_PrevRes;/* '<S3>/Discrete-Time Integrator1' */
  uint8_T is_active_c3_MSURegulator;   /* '<Root>/Task' */
  uint8_T is_Bt_PLUS_10;               /* '<Root>/Task' */
  uint8_T is_TASK;                     /* '<Root>/Task' */
  uint8_T is_Bt_MINUS_10;              /* '<Root>/Task' */
  uint8_T is_Pehaty;                   /* '<Root>/Task' */
  uint8_T is_Time_out_zadanie;         /* '<Root>/Task' */
  uint8_T temporalCounter_i1;          /* '<Root>/Task' */
  uint8_T temporalCounter_i2;          /* '<Root>/Task' */
  uint8_T temporalCounter_i3;          /* '<Root>/Task' */
  uint8_T temporalCounter_i4;          /* '<Root>/Task' */
} DW_MSURegulator_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  boolean_T In_AutoMode;               /* '<Root>/In_AutoMode' */
  boolean_T In_IsRoad;                 /* '<Root>/In_IsRoad' */
  boolean_T In_FaultSensor;            /* '<Root>/In_FaultSensor' */
  boolean_T In_OnMSU;                  /* '<Root>/In_OnMSU' */
  boolean_T In_OnSTOP;                 /* '<Root>/In_OnSTOP' */
  boolean_T In_BtPlus;                 /* '<Root>/In_BtPlus' */
  boolean_T In_BtMinus;                /* '<Root>/In_BtMinus' */
  int32_T In_FreqThresherFact;         /* '<Root>/In_FreqThresherFact' */
  int32_T In_FreqDiesel;               /* '<Root>/In_FreqDiesel' */
  int32_T In_Preg;                     /* '<Root>/In_Preg' */
} ExtU_MSURegulator_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  boolean_T out_CmdPlus;               /* '<Root>/out_CmdPlus' */
  boolean_T out_CmdMinus;              /* '<Root>/out_CmdMinus' */
  boolean_T out_CmdLS;                 /* '<Root>/out_CmdLS' */
  boolean_T out_ErrCode;               /* '<Root>/out_ErrCode' */
  int32_T out_FreqThresherTask;        /* '<Root>/out_FreqThresherTask' */
  int32_T Zad_reg;                     /* '<Root>/Zad_reg' */
  boolean_T Blok;                      /* '<Root>/Blok' */
} ExtY_MSURegulator_T;

/* Real-time Model Data Structure */
struct tag_RTM_MSURegulator_T {
  const char_T *errorStatus;
};

/* Block signals and states (default storage) */
extern DW_MSURegulator_T MSURegulator_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_MSURegulator_T MSURegulator_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_MSURegulator_T MSURegulator_Y;

/* Model entry point functions */
extern void MSURegulator_initialize(void);
extern void MSURegulator_step(void);

/* Real-time Model object */
extern RT_MODEL_MSURegulator_T *const MSURegulator_M;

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
 * '<Root>' : 'MSURegulator'
 * '<S1>'   : 'MSURegulator/Compare To Constant'
 * '<S2>'   : 'MSURegulator/Compare To Zero'
 * '<S3>'   : 'MSURegulator/Launch conditions'
 * '<S4>'   : 'MSURegulator/Task'
 * '<S5>'   : 'MSURegulator/Launch conditions/Compare To Constant'
 * '<S6>'   : 'MSURegulator/Launch conditions/Compare To Constant1'
 * '<S7>'   : 'MSURegulator/Launch conditions/Compare To Constant2'
 * '<S8>'   : 'MSURegulator/Launch conditions/Compare To Zero'
 * '<S9>'   : 'MSURegulator/Launch conditions/Compare To Zero1'
 * '<S10>'  : 'MSURegulator/Launch conditions/Compare To Zero2'
 * '<S11>'  : 'MSURegulator/Launch conditions/Compare To Zero3'
 * '<S12>'  : 'MSURegulator/Launch conditions/Compare To Zero4'
 */
#endif                                 /* RTW_HEADER_MSURegulator_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
