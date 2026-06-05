/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: Manual_Mode.c
 *
 * Code generated for Simulink model 'Manual_Mode'.
 *
 * Model version                  : 1.204
 * Simulink Coder version         : 9.6 (R2021b) 14-May-2021
 * C/C++ source code generated on : Fri Jun 17 14:26:00 2022
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Infineon->TriCore
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#include "Manual_Mode.h"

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

/* Output and update for referenced model: 'Manual_Mode' */
void Manual_Mode(const boolean_T *rtu_Auto_Mode, const boolean_T *rtu_In_, const
                 boolean_T *rtu_In__c, const boolean_T *rtu_In_Blokirovka,
                 boolean_T *rty_u, boolean_T *rty_u_g, boolean_T *rty_Ls)
{
  boolean_T rtb_Compare;

  /* RelationalOperator: '<S1>/Compare' */
  rtb_Compare = !*rtu_Auto_Mode;

  /* Logic: '<Root>/Logical Operator' */
  rtb_Compare = ((*rtu_In_Blokirovka) && rtb_Compare);

  /* Logic: '<Root>/Logical Operator1' */
  *rty_u = ((*rtu_In_) && rtb_Compare);

  /* Logic: '<Root>/Logical Operator2' */
  *rty_u_g = (rtb_Compare && (*rtu_In__c));

  /* Logic: '<Root>/Logical Operator3' */
  *rty_Ls = ((*rty_u) || (*rty_u_g));
}

/* Model initialize function */
void Manual_Mode_initialize(const char_T **rt_errorStatus,
  RT_MODEL_Manual_Mode_T *const Manual_Mode_M)
{
  /* Registration code */

  /* initialize error status */
  rtmSetErrorStatusPointer(Manual_Mode_M, rt_errorStatus);
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
