/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: NK_ON.h
 *
 * Code generated for Simulink model 'NK_ON'.
 *
 * Model version                  : 1.149
 * Simulink Coder version         : 9.6 (R2021b) 14-May-2021
 * C/C++ source code generated on : Sat Jun 18 10:40:10 2022
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_NK_ON_h_
#define RTW_HEADER_NK_ON_h_
#ifndef NK_ON_COMMON_INCLUDES_
#define NK_ON_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* NK_ON_COMMON_INCLUDES_ */

#include "NK_ON_types.h"

/* Shared type includes */
#include "multiword_types.h"

/* Macros for accessing real-time model data structure */

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  uint16_T temporalCounter_i1;         /* '<Root>/Chart' */
  uint8_T is_active_c3_NK_ON;          /* '<Root>/Chart' */
  uint8_T is_c3_NK_ON;                 /* '<Root>/Chart' */
  uint8_T is_Algorytmuse2;             /* '<Root>/Chart' */
  uint8_T is_Algorytmuse;              /* '<Root>/Chart' */
} DW_NK_ON_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  boolean_T In_MSU;                    /* '<Root>/In_MSU' */
  boolean_T In_Mode;                   /* '<Root>/In_Mode' */
  boolean_T In_NK_ON;                  /* '<Root>/In_NK_ON' */
  boolean_T In_Road;                   /* '<Root>/In_Road' */
  boolean_T In_VKL_NK;                 /* '<Root>/In_VKL_NK' */
  uint16_T In_W;                       /* '<Root>/In_W' */
  boolean_T In_chair;                  /* '<Root>/In_chair' */
  boolean_T AVAR_NK;                   /* '<Root>/AVAR_NK' */
  boolean_T QS;                        /* '<Root>/QS' */
  boolean_T RED_STOP;                  /* '<Root>/RED_STOP' */
  boolean_T In_NK_OFF;                 /* '<Root>/In_NK_OFF' */
} ExtU_NK_ON_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  uint16_T ERROR;                      /* '<Root>/ERROR' */
  boolean_T Horn;                      /* '<Root>/Horn' */
  boolean_T Ign_KEY5;                  /* '<Root>/Ign_KEY5' */
  boolean_T Out_MOTO_ON;               /* '<Root>/Out_MOTO_ON' */
  boolean_T Out_vkl_LS;                /* '<Root>/Out_vkl_LS' */
  boolean_T Out_vkl_NK;                /* '<Root>/Out_vkl_NK' */
  boolean_T Out_midle;                 /* '<Root>/Out_midle' */
  boolean_T Out_vikl_NK;               /* '<Root>/Out_vikl_NK' */
  uint16_T Statnk;                     /* '<Root>/Statnk' */
} ExtY_NK_ON_T;

/* Block signals and states (default storage) */
extern DW_NK_ON_T NK_ON_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_NK_ON_T NK_ON_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_NK_ON_T NK_ON_Y;

/* Model entry point functions */
extern void NK_ON_initialize(void);
extern void NK_ON_step(void);
extern void NK_ON_terminate(void);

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
 * '<Root>' : 'NK_ON'
 * '<S1>'   : 'NK_ON/Chart'
 */
#endif                                 /* RTW_HEADER_NK_ON_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
