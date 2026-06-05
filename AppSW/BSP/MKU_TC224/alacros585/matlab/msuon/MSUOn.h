/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MSUOn.h
 *
 * Code generated for Simulink model 'MSUOn'.
 *
 * Model version                  : 1.95
 * Simulink Coder version         : 9.6 (R2021b) 14-May-2021
 * C/C++ source code generated on : Fri Jun 17 13:08:07 2022
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Infineon->TriCore
 * Code generation objectives:
 *    1. Execution efficiency
 *    2. RAM efficiency
 * Validation result: Not run
 */

#ifndef RTW_HEADER_MSUOn_h_
#define RTW_HEADER_MSUOn_h_
#ifndef MSUOn_COMMON_INCLUDES_
#define MSUOn_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* MSUOn_COMMON_INCLUDES_ */

/* Model Code Variants */

/* Macros for accessing real-time model data structure */

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  uint16_T temporalCounter_i1;         /* '<Root>/MSUOn' */
  uint8_T tp_algoritmus;               /* '<Root>/MSUOn' */
  uint8_T is_active_c3_MSUOn;          /* '<Root>/MSUOn' */
  uint8_T is_Osnova;                   /* '<Root>/MSUOn' */
  uint8_T is_algoritmus;               /* '<Root>/MSUOn' */
  uint8_T is_Bt_MSU1;                  /* '<Root>/MSUOn' */
  uint8_T is_Bt_MSU;                   /* '<Root>/MSUOn' */
  uint8_T is_Bt_STOP;                  /* '<Root>/MSUOn' */
  uint8_T temporalCounter_i2;          /* '<Root>/MSUOn' */
  boolean_T EXIT;                      /* '<Root>/MSUOn' */
  boolean_T STATUS_MSU;                /* '<Root>/MSUOn' */
  boolean_T STOP;                      /* '<Root>/MSUOn' */
} DW_MSUOn_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  uint16_T Engine_franch;              /* '<Root>/Engine_franch' */
  boolean_T Bt_MSU;                    /* '<Root>/Bt_MSU' */
  boolean_T In_ROAD;                   /* '<Root>/In_ROAD' */
  boolean_T Bt_STOP;                   /* '<Root>/Bt_STOP' */
  boolean_T NF_OFF;                    /* '<Root>/NF_OFF' */
  boolean_T In_IRS;                    /* '<Root>/In_IRS' */
  boolean_T In_Volok;                  /* '<Root>/In_Volok' */
} ExtU_MSUOn_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  boolean_T Out_MSU;                   /* '<Root>/Out_MSU' */
  boolean_T Out_IRS;                   /* '<Root>/Out_IRS' */
  boolean_T Out_polova;                /* '<Root>/Out_polova' */
  boolean_T Out_LS;                    /* '<Root>/Out_LS' */
  boolean_T Out_NK_OFF;                /* '<Root>/Out_NK_OFF' */
  boolean_T Out_HONR;                  /* '<Root>/Out_HONR' */
  boolean_T Command_eng;               /* '<Root>/Command_eng' */
  boolean_T IGN_KEY5;                  /* '<Root>/IGN_KEY5' */
  int8_T Out_AVAR;                     /* '<Root>/Out_AVAR' */
  int8_T Out_N;                        /* '<Root>/Out_N' */
} ExtY_MSUOn_T;

/* Block signals and states (default storage) */
extern DW_MSUOn_T MSUOn_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_MSUOn_T MSUOn_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_MSUOn_T MSUOn_Y;

/* Model entry point functions */
extern void MSUOn_initialize(void);
extern void MSUOn_step(void);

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
 * '<Root>' : 'MSUOn'
 * '<S1>'   : 'MSUOn/MSUOn'
 */
#endif                                 /* RTW_HEADER_MSUOn_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
