/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: Auto_Mode.h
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

#ifndef RTW_HEADER_Auto_Mode_h_
#define RTW_HEADER_Auto_Mode_h_
#ifndef Auto_Mode_COMMON_INCLUDES_
#define Auto_Mode_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* Auto_Mode_COMMON_INCLUDES_ */

/* Model Code Variants */

/* Forward declaration for rtModel */
typedef struct tag_RTM_Auto_Mode_T RT_MODEL_Auto_Mode_T;

/* Block signals and states (default storage) for model 'Auto_Mode' */
typedef struct {
  real_T DiscreteTimeIntegrator1_DSTATE;/* '<S1>/Discrete-Time Integrator1' */
  int8_T DiscreteTimeIntegrator1_PrevRes;/* '<S1>/Discrete-Time Integrator1' */
} DW_Auto_Mode_f_T;

/* Real-time Model Data Structure */
struct tag_RTM_Auto_Mode_T {
  const char_T **errorStatus;
};

typedef struct {
  DW_Auto_Mode_f_T rtdw;
  RT_MODEL_Auto_Mode_T rtm;
} MdlrefDW_Auto_Mode_T;

/* Model reference registration function */
extern void Auto_Mode_initialize(const char_T **rt_errorStatus,
  RT_MODEL_Auto_Mode_T *const Auto_Mode_M);
extern void Auto_Mode_Init(DW_Auto_Mode_f_T *localDW);
extern void Auto_Mode(const int32_T *rtu_In_FreqThresherFact1, const int32_T
                      *rtu_In_FreqThresherTask, const boolean_T
                      *rtu_In_AutoMode1, const boolean_T *rtu_In_Blokerovka,
                      const int32_T *rtu_In_Preg, boolean_T *rty_out_CmdPlus1,
                      boolean_T *rty_out_CmdMinus1, boolean_T *rty_out_CmdLS1,
                      boolean_T *rty_out_ErrCode1, DW_Auto_Mode_f_T *localDW);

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
 * '<Root>' : 'Auto_Mode'
 * '<S1>'   : 'Auto_Mode/Flag_Error'
 * '<S2>'   : 'Auto_Mode/Regulitor_Drive'
 * '<S3>'   : 'Auto_Mode/Flag_Error/Compare To Constant'
 * '<S4>'   : 'Auto_Mode/Flag_Error/Compare To Constant1'
 * '<S5>'   : 'Auto_Mode/Flag_Error/Compare To Constant2'
 * '<S6>'   : 'Auto_Mode/Flag_Error/Compare To Constant3'
 * '<S7>'   : 'Auto_Mode/Flag_Error/Compare To Zero1'
 * '<S8>'   : 'Auto_Mode/Regulitor_Drive/Compare To Constant'
 * '<S9>'   : 'Auto_Mode/Regulitor_Drive/Compare To Zero'
 * '<S10>'  : 'Auto_Mode/Regulitor_Drive/Compare To Zero1'
 */
#endif                                 /* RTW_HEADER_Auto_Mode_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
