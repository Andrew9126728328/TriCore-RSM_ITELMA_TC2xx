/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: Auto_Mode.c
 *
 * Code generated for Simulink model 'Auto_Mode'.
 *
 * Model version                  : 1.242
 * Simulink Coder version         : 9.6 (R2021b) 14-May-2021
 * C/C++ source code generated on : Fri Jun 17 14:25:57 2022
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Infineon->TriCore
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "Auto_Mode.h"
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

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         (*((rtm)->errorStatus))
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    (*((rtm)->errorStatus) = (val))
#endif

#ifndef rtmGetErrorStatusPointer
#define rtmGetErrorStatusPointer(rtm)  (rtm)->errorStatus
#endif

#ifndef rtmSetErrorStatusPointer
#define rtmSetErrorStatusPointer(rtm, val) ((rtm)->errorStatus = (val))
#endif

/* System initialize for referenced model: 'Auto_Mode' */
void Auto_Mode_Init(DW_Auto_Mode_f_T *localDW)
{
  /* InitializeConditions for DiscreteIntegrator: '<S1>/Discrete-Time Integrator1' */
  localDW->DiscreteTimeIntegrator1_PrevRes = 2;
}

/* Output and update for referenced model: 'Auto_Mode' */
void Auto_Mode(const int32_T *rtu_In_FreqThresherFact1, const int32_T
               *rtu_In_FreqThresherTask, const boolean_T *rtu_In_AutoMode1,
               const boolean_T *rtu_In_Blokerovka, const int32_T *rtu_In_Preg,
               boolean_T *rty_out_CmdPlus1, boolean_T *rty_out_CmdMinus1,
               boolean_T *rty_out_CmdLS1, boolean_T *rty_out_ErrCode1,
               DW_Auto_Mode_f_T *localDW)
{
  int64_T rtb_Product1;
  int32_T rtb_Sum2_tmp;
  int32_T rtb_Sum3;
  boolean_T rtb_Compare_m;
  boolean_T rtb_LogicalOperator_g;

  /* RelationalOperator: '<S6>/Compare' */
  rtb_LogicalOperator_g = *rtu_In_AutoMode1;

  /* Sum: '<S1>/Sum2' incorporates:
   *  Sum: '<S2>/Sum3'
   */
  rtb_Sum2_tmp = *rtu_In_FreqThresherTask - *rtu_In_FreqThresherFact1;

  /* Product: '<S1>/Product3' incorporates:
   *  Sum: '<S1>/Sum2'
   */
  rtb_Sum3 = rtb_LogicalOperator_g ? rtb_Sum2_tmp : 0;

  /* Abs: '<S1>/Abs1' */
  if (rtb_Sum3 < 0) {
    rtb_Sum3 = -rtb_Sum3;
  }

  /* End of Abs: '<S1>/Abs1' */

  /* RelationalOperator: '<S3>/Compare' incorporates:
   *  Constant: '<S3>/Constant'
   */
  rtb_Compare_m = (rtb_Sum3 > 20);

  /* Sum: '<S1>/Sum3' incorporates:
   *  Constant: '<S4>/Constant'
   *  RelationalOperator: '<S4>/Compare'
   *  RelationalOperator: '<S7>/Compare'
   */
  rtb_Sum3 = (localDW->DiscreteTimeIntegrator1_DSTATE >= 31.0) + !rtb_Compare_m;

  /* DiscreteIntegrator: '<S1>/Discrete-Time Integrator1' */
  if ((rtb_Sum3 > 0) && (localDW->DiscreteTimeIntegrator1_PrevRes <= 0)) {
    localDW->DiscreteTimeIntegrator1_DSTATE = 0.0;
  }

  if (localDW->DiscreteTimeIntegrator1_DSTATE >= 100.0) {
    localDW->DiscreteTimeIntegrator1_DSTATE = 100.0;
  } else if (localDW->DiscreteTimeIntegrator1_DSTATE <= 0.0) {
    localDW->DiscreteTimeIntegrator1_DSTATE = 0.0;
  }

  /* Logic: '<S1>/Logical Operator1' incorporates:
   *  Constant: '<S5>/Constant'
   *  DiscreteIntegrator: '<S1>/Discrete-Time Integrator1'
   *  Logic: '<S1>/Logical Operator'
   *  RelationalOperator: '<S5>/Compare'
   */
  *rty_out_ErrCode1 = ((*rtu_In_Blokerovka) && (rtb_LogicalOperator_g &&
    (localDW->DiscreteTimeIntegrator1_DSTATE >= 29.0)));

  /* Logic: '<S2>/Logical Operator' */
  rtb_LogicalOperator_g = ((*rtu_In_Blokerovka) && rtb_LogicalOperator_g);

  /* Product: '<S2>/Product1' */
  rtb_Product1 = (int64_T)rtb_Sum2_tmp * *rtu_In_Preg;

  /* Product: '<S2>/Product' incorporates:
   *  Product: '<S2>/Product1'
   */
  rtb_Product1 = rtb_LogicalOperator_g ? rtb_Product1 : 0LL;

  /* RelationalOperator: '<S9>/Compare' incorporates:
   *  Constant: '<S9>/Constant'
   *  Product: '<S2>/Product'
   */
  *rty_out_CmdMinus1 = (rtb_Product1 < 0LL);

  /* RelationalOperator: '<S10>/Compare' incorporates:
   *  Constant: '<S10>/Constant'
   *  Product: '<S2>/Product'
   */
  *rty_out_CmdPlus1 = (rtb_Product1 > 0LL);

  /* Logic: '<S2>/Logical Operator1' */
  *rty_out_CmdLS1 = ((*rty_out_CmdMinus1) || (*rty_out_CmdPlus1));

  /* Update for DiscreteIntegrator: '<S1>/Discrete-Time Integrator1' */
  localDW->DiscreteTimeIntegrator1_DSTATE += rtb_Compare_m ? 0.01 : 0.0;
  if (localDW->DiscreteTimeIntegrator1_DSTATE >= 100.0) {
    localDW->DiscreteTimeIntegrator1_DSTATE = 100.0;
  } else if (localDW->DiscreteTimeIntegrator1_DSTATE <= 0.0) {
    localDW->DiscreteTimeIntegrator1_DSTATE = 0.0;
  }

  if (rtb_Sum3 > 0) {
    localDW->DiscreteTimeIntegrator1_PrevRes = 1;
  } else {
    localDW->DiscreteTimeIntegrator1_PrevRes = 0;
  }

  /* End of Update for DiscreteIntegrator: '<S1>/Discrete-Time Integrator1' */
}

/* Model initialize function */
void Auto_Mode_initialize(const char_T **rt_errorStatus, RT_MODEL_Auto_Mode_T *
  const Auto_Mode_M)
{
  /* Registration code */

  /* initialize error status */
  rtmSetErrorStatusPointer(Auto_Mode_M, rt_errorStatus);
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
