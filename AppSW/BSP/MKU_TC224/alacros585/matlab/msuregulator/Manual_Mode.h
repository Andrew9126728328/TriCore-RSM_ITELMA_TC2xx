/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: Manual_Mode.h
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

#ifndef RTW_HEADER_Manual_Mode_h_
#define RTW_HEADER_Manual_Mode_h_
#ifndef Manual_Mode_COMMON_INCLUDES_
#define Manual_Mode_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* Manual_Mode_COMMON_INCLUDES_ */

/* Model Code Variants */

/* Forward declaration for rtModel */
typedef struct tag_RTM_Manual_Mode_T RT_MODEL_Manual_Mode_T;

/* Real-time Model Data Structure */
struct tag_RTM_Manual_Mode_T {
  const char_T **errorStatus;
};

typedef struct {
  RT_MODEL_Manual_Mode_T rtm;
} MdlrefDW_Manual_Mode_T;

/* Model reference registration function */
extern void Manual_Mode_initialize(const char_T **rt_errorStatus,
  RT_MODEL_Manual_Mode_T *const Manual_Mode_M);
extern void Manual_Mode(const boolean_T *rtu_Auto_Mode, const boolean_T *rtu_In_,
  const boolean_T *rtu_In__c, const boolean_T *rtu_In_Blokirovka, boolean_T
  *rty_u, boolean_T *rty_u_g, boolean_T *rty_Ls);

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
 * '<Root>' : 'Manual_Mode'
 * '<S1>'   : 'Manual_Mode/Compare To Zero'
 */
#endif                                 /* RTW_HEADER_Manual_Mode_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
