/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MSURegulator.c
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

#include "MSURegulator.h"

/* Named constants for Chart: '<Root>/Task' */
#define MSURegulator_IN_Bt_0           ((uint8_T)1U)
#define MSURegulator_IN_Bt_1           ((uint8_T)2U)
#define MSURegulator_IN_Bt_2           ((uint8_T)3U)
#define MSURegulator_IN_Delo           ((uint8_T)1U)
#define MSURegulator_IN_Intro          ((uint8_T)1U)
#define MSURegulator_IN_TASK_1         ((uint8_T)2U)
#define MSURegulator_IN_TASK_3         ((uint8_T)3U)
#define MSURegulator_IN_TASK_4         ((uint8_T)4U)
#define MSURegulator_IN_TASK_7         ((uint8_T)5U)
#define MSURegulator_IN_TASK_8         ((uint8_T)6U)
#define MSURegulator_IN_Time_IN        ((uint8_T)1U)
#define MSURegulator_IN_Time_OUT       ((uint8_T)2U)
#define MSURegulator_IN_Vhod           ((uint8_T)2U)
#define MSURegulator_IN_Vhod_g         ((uint8_T)3U)
#define MSURegulator_IN_vihod          ((uint8_T)4U)
#ifndef UCHAR_MAX
#include <limits.h>
#endif

#if ( UCHAR_MAX != (0xFFU) ) || ( SCHAR_MAX != (0x7F) )
#error Code was generated for compiler with different sized uchar/char. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( USHRT_MAX != (0xFFFFU) ) || ( SHRT_MAX != (0x7FFF) )
#error Code was generated for compiler with different sized ushort/short. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( UINT_MAX != (0xFFFFFFFFU) ) || ( INT_MAX != (0x7FFFFFFF) )
#error Code was generated for compiler with different sized uint/int. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( ULONG_MAX != (0xFFFFFFFFU) ) || ( LONG_MAX != (0x7FFFFFFF) )
#error Code was generated for compiler with different sized ulong/long. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

/* Skipping ulong_long/long_long check: insufficient preprocessor integer range. */

/* Block signals and states (default storage) */
DW_MSURegulator_T MSURegulator_DW;

/* External inputs (root inport signals with default storage) */
ExtU_MSURegulator_T MSURegulator_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_MSURegulator_T MSURegulator_Y;

/* Real-time model */
static RT_MODEL_MSURegulator_T MSURegulator_M_;
RT_MODEL_MSURegulator_T *const MSURegulator_M = &MSURegulator_M_;

/* Model step function */
void MSURegulator_step(void)
{
  /* local block i/o variables */
  boolean_T rtb_Auto_Mode_o1;
  boolean_T rtb_Auto_Mode_o2;
  boolean_T rtb_Auto_Mode_o3;
  boolean_T rtb_Compare_mx;
  boolean_T rtb_LogicalOperator1_a;
  boolean_T rtb_LogicalOperator2_b;
  boolean_T rtb_LogicalOperator3;
  boolean_T rtb_LogicalOperator4;
  boolean_T rtb_LogicalOperator_b;

  /* RelationalOperator: '<S10>/Compare' incorporates:
   *  Inport: '<Root>/In_IsRoad'
   */
  rtb_LogicalOperator2_b = !MSURegulator_U.In_IsRoad;

  /* RelationalOperator: '<S12>/Compare' incorporates:
   *  Inport: '<Root>/In_OnMSU'
   */
  rtb_Compare_mx = !MSURegulator_U.In_OnMSU;

  /* DiscreteIntegrator: '<S3>/Discrete-Time Integrator1' */
  if (rtb_Compare_mx && (MSURegulator_DW.DiscreteTimeIntegrator1_PrevRes <= 0))
  {
    MSURegulator_DW.DiscreteTimeIntegrator1_DSTATE = 0.0;
  }

  if (MSURegulator_DW.DiscreteTimeIntegrator1_DSTATE >= 20.0) {
    MSURegulator_DW.DiscreteTimeIntegrator1_DSTATE = 20.0;
  } else if (MSURegulator_DW.DiscreteTimeIntegrator1_DSTATE <= 0.0) {
    MSURegulator_DW.DiscreteTimeIntegrator1_DSTATE = 0.0;
  }

  /* Logic: '<S3>/Logical Operator1' incorporates:
   *  Constant: '<S6>/Constant'
   *  DiscreteIntegrator: '<S3>/Discrete-Time Integrator1'
   *  Inport: '<Root>/In_OnMSU'
   *  RelationalOperator: '<S6>/Compare'
   */
  rtb_LogicalOperator1_a = (MSURegulator_U.In_OnMSU &&
    (MSURegulator_DW.DiscreteTimeIntegrator1_DSTATE >= 10.0));

  /* Logic: '<S3>/Logical Operator' incorporates:
   *  Constant: '<S5>/Constant'
   *  Inport: '<Root>/In_AutoMode'
   *  Inport: '<Root>/In_FaultSensor'
   *  Inport: '<Root>/In_FreqDiesel'
   *  Inport: '<Root>/In_OnSTOP'
   *  RelationalOperator: '<S5>/Compare'
   *  RelationalOperator: '<S8>/Compare'
   *  RelationalOperator: '<S9>/Compare'
   */
  rtb_LogicalOperator_b = (rtb_LogicalOperator2_b &&
    (!MSURegulator_U.In_FaultSensor) && (MSURegulator_U.In_FreqDiesel > 1800) &&
    rtb_LogicalOperator1_a && (!MSURegulator_U.In_OnSTOP) &&
    MSURegulator_U.In_AutoMode);

  /* Logic: '<Root>/Logical Operator4' incorporates:
   *  Inport: '<Root>/In_BtMinus'
   *  Logic: '<S3>/Logical Operator'
   *  RelationalOperator: '<S1>/Compare'
   */
  rtb_LogicalOperator4 = (rtb_LogicalOperator_b && MSURegulator_U.In_BtMinus);

  /* Logic: '<Root>/Logical Operator3' incorporates:
   *  Inport: '<Root>/In_BtPlus'
   *  Logic: '<S3>/Logical Operator'
   *  RelationalOperator: '<S1>/Compare'
   */
  rtb_LogicalOperator3 = (MSURegulator_U.In_BtPlus && rtb_LogicalOperator_b);

  /* Chart: '<Root>/Task' incorporates:
   *  Constant: '<Root>/Constant'
   *  Logic: '<S3>/Logical Operator'
   *  RelationalOperator: '<S1>/Compare'
   */
  if (MSURegulator_DW.temporalCounter_i1 < 127U) {
    MSURegulator_DW.temporalCounter_i1++;
  }

  if (MSURegulator_DW.temporalCounter_i2 < 1U) {
    MSURegulator_DW.temporalCounter_i2++;
  }

  if (MSURegulator_DW.temporalCounter_i3 < 127U) {
    MSURegulator_DW.temporalCounter_i3++;
  }

  if (MSURegulator_DW.temporalCounter_i4 < 255U) {
    MSURegulator_DW.temporalCounter_i4++;
  }

  if (MSURegulator_DW.is_active_c3_MSURegulator == 0U) {
    MSURegulator_DW.is_active_c3_MSURegulator = 1U;
    MSURegulator_DW.is_Bt_PLUS_10 = MSURegulator_IN_Bt_0;
    MSURegulator_DW.P10 = 0;
    MSURegulator_DW.is_Bt_MINUS_10 = MSURegulator_IN_Bt_0;
    MSURegulator_DW.M10 = 0;
    MSURegulator_DW.is_Time_out_zadanie = MSURegulator_IN_Vhod_g;

    /* Outport: '<Root>/Zad_reg' */
    MSURegulator_Y.Zad_reg = 0;
    MSURegulator_DW.is_TASK = MSURegulator_IN_Intro;
    MSURegulator_DW.is_Pehaty = MSURegulator_IN_Vhod;
    MSURegulator_DW.i = 0;
    MSURegulator_DW.Task_W = 400;
  } else {
    int64_T tmp;
    int32_T qY;
    switch (MSURegulator_DW.is_Bt_PLUS_10) {
     case MSURegulator_IN_Bt_0:
      if (rtb_LogicalOperator3 && (MSURegulator_DW.Task_W <= 940)) {
        MSURegulator_DW.is_Bt_PLUS_10 = MSURegulator_IN_Bt_1;
        MSURegulator_DW.temporalCounter_i1 = 0U;
        MSURegulator_DW.P10 = 1;
      }
      break;

     case MSURegulator_IN_Bt_1:
      if (!rtb_LogicalOperator3) {
        tmp = 10LL * MSURegulator_DW.P10;
        if (tmp > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if ((MSURegulator_DW.i < 0) && ((int32_T)tmp < MIN_int32_T
             - MSURegulator_DW.i)) {
          qY = MIN_int32_T;
        } else if ((MSURegulator_DW.i > 0) && ((int32_T)tmp > MAX_int32_T
                    - MSURegulator_DW.i)) {
          qY = MAX_int32_T;
        } else {
          qY = MSURegulator_DW.i + (int32_T)tmp;
        }

        tmp = 10LL * MSURegulator_DW.T;
        if (tmp > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if ((qY >= 0) && ((int32_T)tmp < qY - MAX_int32_T)) {
          MSURegulator_DW.i = MAX_int32_T;
        } else if ((qY < 0) && ((int32_T)tmp > qY - MIN_int32_T)) {
          MSURegulator_DW.i = MIN_int32_T;
        } else {
          MSURegulator_DW.i = qY - (int32_T)tmp;
        }

        MSURegulator_DW.is_Bt_PLUS_10 = MSURegulator_IN_Bt_0;
        MSURegulator_DW.P10 = 0;
      } else if ((MSURegulator_DW.temporalCounter_i1 >= 100U) &&
                 (MSURegulator_DW.Task_W <= 900)) {
        MSURegulator_DW.is_Bt_PLUS_10 = MSURegulator_IN_Bt_2;
        MSURegulator_DW.T = 1;
        if (MSURegulator_DW.i > 2147483597) {
          MSURegulator_DW.i = MAX_int32_T;
        } else {
          MSURegulator_DW.i += 50;
        }
      }
      break;

     default:
      /* case IN_Bt_2: */
      if (rtb_LogicalOperator3) {
        MSURegulator_DW.is_Bt_PLUS_10 = MSURegulator_IN_Bt_1;
        MSURegulator_DW.temporalCounter_i1 = 0U;
        MSURegulator_DW.P10 = 1;
      } else {
        MSURegulator_DW.is_Bt_PLUS_10 = MSURegulator_IN_Bt_0;
        MSURegulator_DW.P10 = 0;
      }
      break;
    }

    switch (MSURegulator_DW.is_Bt_MINUS_10) {
     case MSURegulator_IN_Bt_0:
      if (rtb_LogicalOperator4 && (MSURegulator_DW.Task_W >= 210)) {
        MSURegulator_DW.is_Bt_MINUS_10 = MSURegulator_IN_Bt_1;
        MSURegulator_DW.temporalCounter_i3 = 0U;
        MSURegulator_DW.M10 = 1;
      }
      break;

     case MSURegulator_IN_Bt_1:
      if (!rtb_LogicalOperator4) {
        tmp = 10LL * MSURegulator_DW.M10;
        if (tmp > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if ((MSURegulator_DW.i >= 0) && ((int32_T)tmp < MSURegulator_DW.i -
             MAX_int32_T)) {
          qY = MAX_int32_T;
        } else if ((MSURegulator_DW.i < 0) && ((int32_T)tmp > MSURegulator_DW.i
                    - MIN_int32_T)) {
          qY = MIN_int32_T;
        } else {
          qY = MSURegulator_DW.i - (int32_T)tmp;
        }

        tmp = 10LL * MSURegulator_DW.T;
        if (tmp > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if ((qY < 0) && ((int32_T)tmp < MIN_int32_T - qY)) {
          MSURegulator_DW.i = MIN_int32_T;
        } else if ((qY > 0) && ((int32_T)tmp > MAX_int32_T - qY)) {
          MSURegulator_DW.i = MAX_int32_T;
        } else {
          MSURegulator_DW.i = qY + (int32_T)tmp;
        }

        MSURegulator_DW.is_Bt_MINUS_10 = MSURegulator_IN_Bt_0;
        MSURegulator_DW.M10 = 0;
      } else if ((MSURegulator_DW.temporalCounter_i3 >= 100U) &&
                 (MSURegulator_DW.Task_W >= 250)) {
        MSURegulator_DW.is_Bt_MINUS_10 = MSURegulator_IN_Bt_2;
        MSURegulator_DW.T = 1;
        if (MSURegulator_DW.i < -2147483598) {
          MSURegulator_DW.i = MIN_int32_T;
        } else {
          MSURegulator_DW.i -= 50;
        }
      }
      break;

     default:
      /* case IN_Bt_2: */
      if (rtb_LogicalOperator4) {
        MSURegulator_DW.is_Bt_MINUS_10 = MSURegulator_IN_Bt_1;
        MSURegulator_DW.temporalCounter_i3 = 0U;
        MSURegulator_DW.M10 = 1;
      } else {
        MSURegulator_DW.is_Bt_MINUS_10 = MSURegulator_IN_Bt_0;
        MSURegulator_DW.M10 = 0;
      }
      break;
    }

    switch (MSURegulator_DW.is_Time_out_zadanie) {
     case MSURegulator_IN_Time_IN:
      if (MSURegulator_DW.G == 0) {
        MSURegulator_DW.is_Time_out_zadanie = MSURegulator_IN_vihod;
      }
      break;

     case MSURegulator_IN_Time_OUT:
      if (MSURegulator_DW.temporalCounter_i4 >= 200U) {
        MSURegulator_DW.is_Time_out_zadanie = MSURegulator_IN_Time_IN;

        /* Outport: '<Root>/Zad_reg' */
        MSURegulator_Y.Zad_reg = MSURegulator_DW.Task_W;
      }
      break;

     case MSURegulator_IN_Vhod_g:
      if (rtb_LogicalOperator_b) {
        MSURegulator_DW.is_Time_out_zadanie = MSURegulator_IN_vihod;
      }
      break;

     default:
      /* case IN_vihod: */
      if (!rtb_LogicalOperator_b) {
        MSURegulator_DW.is_Time_out_zadanie = MSURegulator_IN_Vhod_g;

        /* Outport: '<Root>/Zad_reg' */
        MSURegulator_Y.Zad_reg = 0;
      } else if (MSURegulator_DW.G == 1) {
        MSURegulator_DW.is_Time_out_zadanie = MSURegulator_IN_Time_OUT;
        MSURegulator_DW.temporalCounter_i4 = 0U;
      }
      break;
    }

    switch (MSURegulator_DW.is_TASK) {
     case MSURegulator_IN_Intro:
      if ((!rtb_LogicalOperator4) || (!rtb_LogicalOperator3)) {
        MSURegulator_DW.is_TASK = MSURegulator_IN_TASK_1;
        MSURegulator_DW.M10 = 0;
        MSURegulator_DW.T = 0;
        MSURegulator_DW.G = 0;
      }
      break;

     case MSURegulator_IN_TASK_1:
      if (rtb_LogicalOperator4) {
        MSURegulator_DW.is_TASK = MSURegulator_IN_TASK_7;
      } else if (rtb_LogicalOperator3) {
        MSURegulator_DW.is_TASK = MSURegulator_IN_TASK_3;
      }
      break;

     case MSURegulator_IN_TASK_3:
      if (!rtb_LogicalOperator3) {
        MSURegulator_DW.is_TASK = MSURegulator_IN_TASK_4;
        MSURegulator_DW.temporalCounter_i2 = 0U;
        MSURegulator_DW.G = 1;
      }
      break;

     case MSURegulator_IN_TASK_4:
      if (MSURegulator_DW.temporalCounter_i2 >= 1U) {
        MSURegulator_DW.is_TASK = MSURegulator_IN_TASK_1;
        MSURegulator_DW.M10 = 0;
        MSURegulator_DW.T = 0;
        MSURegulator_DW.G = 0;
      }
      break;

     case MSURegulator_IN_TASK_7:
      if (!rtb_LogicalOperator4) {
        MSURegulator_DW.is_TASK = MSURegulator_IN_TASK_8;
        MSURegulator_DW.temporalCounter_i2 = 0U;
        MSURegulator_DW.G = 1;
      }
      break;

     default:
      /* case IN_TASK_8: */
      if (MSURegulator_DW.temporalCounter_i2 >= 1U) {
        MSURegulator_DW.is_TASK = MSURegulator_IN_TASK_1;
        MSURegulator_DW.M10 = 0;
        MSURegulator_DW.T = 0;
        MSURegulator_DW.G = 0;
      }
      break;
    }

    if (MSURegulator_DW.is_Pehaty == 1) {
      if (MSURegulator_DW.i > 2147483247) {
        MSURegulator_DW.Task_W = MAX_int32_T;
      } else {
        MSURegulator_DW.Task_W = MSURegulator_DW.i + 400;
      }

      /* case IN_Vhod: */
    } else if ((!rtb_LogicalOperator4) || (!rtb_LogicalOperator3)) {
      MSURegulator_DW.is_Pehaty = MSURegulator_IN_Delo;
    }
  }

  /* End of Chart: '<Root>/Task' */

  /* Logic: '<Root>/Logical Operator5' incorporates:
   *  Constant: '<S2>/Constant'
   *  Logic: '<S3>/Logical Operator'
   *  Outport: '<Root>/Zad_reg'
   *  RelationalOperator: '<S2>/Compare'
   */
  rtb_LogicalOperator3 = (rtb_LogicalOperator_b && (MSURegulator_Y.Zad_reg > 0));

  /* ModelReference: '<Root>/Auto_Mode' incorporates:
   *  Inport: '<Root>/In_AutoMode'
   *  Inport: '<Root>/In_FreqThresherFact'
   *  Inport: '<Root>/In_Preg'
   *  Outport: '<Root>/Zad_reg'
   *  Outport: '<Root>/out_ErrCode'
   */
  Auto_Mode(&MSURegulator_U.In_FreqThresherFact, &MSURegulator_Y.Zad_reg,
            &MSURegulator_U.In_AutoMode, &rtb_LogicalOperator3,
            &MSURegulator_U.In_Preg, &rtb_Auto_Mode_o1, &rtb_Auto_Mode_o2,
            &rtb_Auto_Mode_o3, &MSURegulator_Y.out_ErrCode,
            &(MSURegulator_DW.Auto_Mode_InstanceData.rtdw));

  /* Logic: '<S3>/Logical Operator2' incorporates:
   *  Inport: '<Root>/In_AutoMode'
   *  RelationalOperator: '<S11>/Compare'
   */
  rtb_LogicalOperator2_b = (rtb_LogicalOperator2_b && rtb_LogicalOperator1_a &&
    (!MSURegulator_U.In_AutoMode));

  /* ModelReference: '<Root>/Manual_Mode' incorporates:
   *  Inport: '<Root>/In_AutoMode'
   *  Inport: '<Root>/In_BtMinus'
   *  Inport: '<Root>/In_BtPlus'
   */
  Manual_Mode(&MSURegulator_U.In_AutoMode, &MSURegulator_U.In_BtPlus,
              &MSURegulator_U.In_BtMinus, &rtb_LogicalOperator2_b,
              &rtb_LogicalOperator1_a, &rtb_LogicalOperator3,
              &rtb_LogicalOperator4);

  /* Outport: '<Root>/out_CmdPlus' incorporates:
   *  Logic: '<Root>/Logical Operator'
   *  ModelReference: '<Root>/Auto_Mode'
   *  ModelReference: '<Root>/Manual_Mode'
   */
  MSURegulator_Y.out_CmdPlus = (rtb_Auto_Mode_o1 || rtb_LogicalOperator1_a);

  /* Outport: '<Root>/out_CmdMinus' incorporates:
   *  Logic: '<Root>/Logical Operator1'
   *  ModelReference: '<Root>/Auto_Mode'
   *  ModelReference: '<Root>/Manual_Mode'
   */
  MSURegulator_Y.out_CmdMinus = (rtb_Auto_Mode_o2 || rtb_LogicalOperator3);

  /* Outport: '<Root>/out_CmdLS' incorporates:
   *  Logic: '<Root>/Logical Operator2'
   *  ModelReference: '<Root>/Auto_Mode'
   *  ModelReference: '<Root>/Manual_Mode'
   */
  MSURegulator_Y.out_CmdLS = (rtb_Auto_Mode_o3 || rtb_LogicalOperator4);

  /* Saturate: '<Root>/Saturation' */
  if (MSURegulator_DW.Task_W > 950) {
    /* Outport: '<Root>/out_FreqThresherTask' */
    MSURegulator_Y.out_FreqThresherTask = 950;
  } else if (MSURegulator_DW.Task_W < 200) {
    /* Outport: '<Root>/out_FreqThresherTask' */
    MSURegulator_Y.out_FreqThresherTask = 200;
  } else {
    /* Outport: '<Root>/out_FreqThresherTask' */
    MSURegulator_Y.out_FreqThresherTask = MSURegulator_DW.Task_W;
  }

  /* End of Saturate: '<Root>/Saturation' */

  /* Outport: '<Root>/Blok' incorporates:
   *  Logic: '<S3>/Logical Operator'
   */
  MSURegulator_Y.Blok = rtb_LogicalOperator_b;

  /* Update for DiscreteIntegrator: '<S3>/Discrete-Time Integrator1' incorporates:
   *  Inport: '<Root>/In_OnMSU'
   */
  MSURegulator_DW.DiscreteTimeIntegrator1_DSTATE += MSURegulator_U.In_OnMSU ?
    0.01 : 0.0;
  if (MSURegulator_DW.DiscreteTimeIntegrator1_DSTATE >= 20.0) {
    MSURegulator_DW.DiscreteTimeIntegrator1_DSTATE = 20.0;
  } else if (MSURegulator_DW.DiscreteTimeIntegrator1_DSTATE <= 0.0) {
    MSURegulator_DW.DiscreteTimeIntegrator1_DSTATE = 0.0;
  }

  MSURegulator_DW.DiscreteTimeIntegrator1_PrevRes = (int8_T)rtb_Compare_mx;

  /* End of Update for DiscreteIntegrator: '<S3>/Discrete-Time Integrator1' */
}

/* Model initialize function */
void MSURegulator_initialize(void)
{
  /* Model Initialize function for ModelReference Block: '<Root>/Auto_Mode' */
  Auto_Mode_initialize(rtmGetErrorStatusPointer(MSURegulator_M),
                       &(MSURegulator_DW.Auto_Mode_InstanceData.rtm));

  /* Model Initialize function for ModelReference Block: '<Root>/Manual_Mode' */
  Manual_Mode_initialize(rtmGetErrorStatusPointer(MSURegulator_M),
    &(MSURegulator_DW.Manual_Mode_InstanceData.rtm));

  /* InitializeConditions for DiscreteIntegrator: '<S3>/Discrete-Time Integrator1' */
  MSURegulator_DW.DiscreteTimeIntegrator1_PrevRes = 2;

  /* SystemInitialize for ModelReference: '<Root>/Auto_Mode' */
  Auto_Mode_Init(&(MSURegulator_DW.Auto_Mode_InstanceData.rtdw));
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
