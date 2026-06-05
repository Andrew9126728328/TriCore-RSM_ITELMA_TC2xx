/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: MSUOn.c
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

#include "MSUOn.h"

/* Named constants for Chart: '<Root>/MSUOn' */
#define MSUOn_IN_AVAR_IRS              ((uint8_T)1U)
#define MSUOn_IN_AVAR_Valok            ((uint8_T)2U)
#define MSUOn_IN_Avar                  ((uint8_T)3U)
#define MSUOn_IN_Bt                    ((uint8_T)1U)
#define MSUOn_IN_Bt1                   ((uint8_T)2U)
#define MSUOn_IN_Bt2                   ((uint8_T)3U)
#define MSUOn_IN_Bt_MSU1               ((uint8_T)4U)
#define MSUOn_IN_END                   ((uint8_T)5U)
#define MSUOn_IN_ENG                   ((uint8_T)6U)
#define MSUOn_IN_Intro                 ((uint8_T)7U)
#define MSUOn_IN_NO_ACTIVE_CHILD       ((uint8_T)0U)
#define MSUOn_IN_Place_IRS             ((uint8_T)1U)
#define MSUOn_IN_SOST2                 ((uint8_T)2U)
#define MSUOn_IN_SOST3                 ((uint8_T)3U)
#define MSUOn_IN_Sensor_IRS            ((uint8_T)4U)
#define MSUOn_IN_Sensor_privod         ((uint8_T)8U)
#define MSUOn_IN_Sensor_privod2        ((uint8_T)5U)
#define MSUOn_IN_Sensor_privod3        ((uint8_T)6U)
#define MSUOn_IN_Sensor_time           ((uint8_T)7U)
#define MSUOn_IN_WORK                  ((uint8_T)9U)
#define MSUOn_IN_WORK1                 ((uint8_T)8U)
#define MSUOn_IN_algoritmus            ((uint8_T)10U)
#define MSUOn_IN_time2                 ((uint8_T)11U)

/* Block signals and states (default storage) */
DW_MSUOn_T MSUOn_DW;

/* External inputs (root inport signals with default storage) */
ExtU_MSUOn_T MSUOn_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_MSUOn_T MSUOn_Y;

/* Forward declaration for local functions */
static void MSUOn_Bt_MSU1(void);
static void MSUOn_algoritmus(void);
static void MSUOn_BIG(void);

/* Function for Chart: '<Root>/MSUOn' */
static void MSUOn_Bt_MSU1(void)
{
  boolean_T guard1 = false;

  /* During 'Bt_MSU1': '<S1>:13' */
  guard1 = false;
  if (MSUOn_DW.STOP) {
    /* Transition: '<S1>:136' */
    guard1 = true;
  } else if (MSUOn_U.Engine_franch < 500) {
    /* Outport: '<Root>/Out_AVAR' */
    /* Transition: '<S1>:7' */
    MSUOn_Y.Out_AVAR = 1;
    guard1 = true;
  } else if (MSUOn_U.In_ROAD) {
    /* Outport: '<Root>/Out_AVAR' */
    /* Transition: '<S1>:146' */
    MSUOn_Y.Out_AVAR = 5;
    guard1 = true;
  } else {
    switch (MSUOn_DW.is_Bt_MSU1) {
     case MSUOn_IN_Bt:
      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 2;

      /* Inport: '<Root>/Bt_MSU' */
      /* During 'Bt': '<S1>:37' */
      if (!MSUOn_U.Bt_MSU) {
        /* Transition: '<S1>:40' */
        MSUOn_DW.is_Bt_MSU1 = MSUOn_IN_Bt1;

        /* Outport: '<Root>/Out_N' */
        /* Entry 'Bt1': '<S1>:39' */
        MSUOn_Y.Out_N = 3;
      }
      break;

     case MSUOn_IN_Bt1:
      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 3;

      /* Inport: '<Root>/Bt_MSU' */
      /* During 'Bt1': '<S1>:39' */
      if (MSUOn_U.Bt_MSU) {
        /* Transition: '<S1>:42' */
        MSUOn_DW.is_Bt_MSU1 = MSUOn_IN_Bt2;

        /* Outport: '<Root>/Out_N' */
        /* Entry 'Bt2': '<S1>:41' */
        MSUOn_Y.Out_N = 4;
      }
      break;

     default:
      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 4;

      /* Inport: '<Root>/In_IRS' incorporates:
       *  Inport: '<Root>/In_Volok'
       */
      /* During 'Bt2': '<S1>:41' */
      if (MSUOn_U.In_IRS || MSUOn_U.In_Volok) {
        /* Transition: '<S1>:130' */
        MSUOn_DW.is_Bt_MSU1 = MSUOn_IN_NO_ACTIVE_CHILD;
        MSUOn_DW.is_Osnova = MSUOn_IN_algoritmus;
        MSUOn_DW.tp_algoritmus = 1U;
        MSUOn_DW.is_algoritmus = MSUOn_IN_Place_IRS;

        /* Outport: '<Root>/Command_eng' */
        /* Entry 'Place_IRS': '<S1>:129' */
        MSUOn_Y.Command_eng = true;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 7;
      } else if ((!MSUOn_U.In_IRS) && (!MSUOn_U.In_Volok)) {
        /* Transition: '<S1>:133' */
        MSUOn_DW.is_Bt_MSU1 = MSUOn_IN_NO_ACTIVE_CHILD;
        MSUOn_DW.is_Osnova = MSUOn_IN_AVAR_IRS;

        /* Outport: '<Root>/Out_AVAR' */
        /* Entry 'AVAR_IRS': '<S1>:132' */
        MSUOn_Y.Out_AVAR = 4;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 5;
      } else if (MSUOn_U.In_IRS && MSUOn_U.In_Volok) {
        /* Transition: '<S1>:139' */
        MSUOn_DW.is_Bt_MSU1 = MSUOn_IN_NO_ACTIVE_CHILD;
        MSUOn_DW.is_Osnova = MSUOn_IN_AVAR_Valok;

        /* Outport: '<Root>/Out_AVAR' */
        /* Entry 'AVAR_Valok': '<S1>:138' */
        MSUOn_Y.Out_AVAR = 2;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 6;
      }

      /* End of Inport: '<Root>/In_IRS' */
      break;
    }
  }

  if (guard1) {
    /* Exit Internal 'Bt_MSU1': '<S1>:13' */
    MSUOn_DW.is_Bt_MSU1 = MSUOn_IN_NO_ACTIVE_CHILD;
    MSUOn_DW.is_Osnova = MSUOn_IN_Intro;

    /* Outport: '<Root>/Out_MSU' */
    /* Entry 'Intro': '<S1>:1' */
    MSUOn_Y.Out_MSU = false;

    /* Outport: '<Root>/Out_IRS' */
    MSUOn_Y.Out_IRS = false;

    /* Outport: '<Root>/Out_polova' */
    MSUOn_Y.Out_polova = false;
    MSUOn_DW.STATUS_MSU = false;

    /* Outport: '<Root>/IGN_KEY5' */
    MSUOn_Y.IGN_KEY5 = false;

    /* Outport: '<Root>/Command_eng' */
    MSUOn_Y.Command_eng = false;

    /* Outport: '<Root>/Out_HONR' */
    MSUOn_Y.Out_HONR = false;

    /* Outport: '<Root>/Out_NK_OFF' */
    MSUOn_Y.Out_NK_OFF = false;

    /* Outport: '<Root>/Out_LS' */
    MSUOn_Y.Out_LS = false;

    /* Outport: '<Root>/Out_N' */
    MSUOn_Y.Out_N = 0;
  }
}

/* Function for Chart: '<Root>/MSUOn' */
static void MSUOn_algoritmus(void)
{
  boolean_T guard1 = false;

  /* Inport: '<Root>/In_ROAD' */
  /* During 'algoritmus': '<S1>:96' */
  guard1 = false;
  if (MSUOn_DW.EXIT || MSUOn_DW.STOP || MSUOn_U.In_ROAD) {
    /* Transition: '<S1>:81' */
    guard1 = true;
  } else if (MSUOn_U.Engine_franch < 500) {
    /* Outport: '<Root>/Out_AVAR' */
    /* Transition: '<S1>:143' */
    MSUOn_Y.Out_AVAR = 1;
    guard1 = true;
  } else if (MSUOn_U.In_ROAD) {
    /* Outport: '<Root>/Out_AVAR' */
    /* Transition: '<S1>:149' */
    MSUOn_Y.Out_AVAR = 5;
    guard1 = true;
  } else {
    switch (MSUOn_DW.is_algoritmus) {
     case MSUOn_IN_Place_IRS:
      /* Outport: '<Root>/Command_eng' */
      MSUOn_Y.Command_eng = true;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 7;

      /* Inport: '<Root>/Engine_franch' */
      /* During 'Place_IRS': '<S1>:129' */
      if ((!MSUOn_U.In_ROAD) && (MSUOn_U.Engine_franch < 1050)) {
        /* Transition: '<S1>:59' */
        MSUOn_DW.is_algoritmus = MSUOn_IN_SOST2;
        MSUOn_DW.temporalCounter_i1 = 0U;

        /* Outport: '<Root>/IGN_KEY5' */
        /* Entry 'SOST2': '<S1>:58' */
        MSUOn_Y.IGN_KEY5 = true;

        /* Outport: '<Root>/Out_HONR' */
        MSUOn_Y.Out_HONR = true;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 9;
      }

      /* End of Inport: '<Root>/Engine_franch' */
      break;

     case MSUOn_IN_SOST2:
      /* Outport: '<Root>/IGN_KEY5' */
      MSUOn_Y.IGN_KEY5 = true;

      /* Outport: '<Root>/Out_HONR' */
      MSUOn_Y.Out_HONR = true;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 9;

      /* During 'SOST2': '<S1>:58' */
      if (MSUOn_DW.temporalCounter_i1 >= 200U) {
        /* Transition: '<S1>:61' */
        MSUOn_DW.is_algoritmus = MSUOn_IN_SOST3;

        /* Outport: '<Root>/Out_HONR' */
        /* Entry 'SOST3': '<S1>:60' */
        MSUOn_Y.Out_HONR = false;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 10;
      }
      break;

     case MSUOn_IN_SOST3:
      /* Outport: '<Root>/Out_HONR' */
      MSUOn_Y.Out_HONR = false;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 10;

      /* Inport: '<Root>/Bt_MSU' */
      /* During 'SOST3': '<S1>:60' */
      if (MSUOn_U.Bt_MSU && (!MSUOn_DW.EXIT) && (!MSUOn_DW.STOP) &&
          (!MSUOn_U.In_ROAD)) {
        /* Transition: '<S1>:76' */
        MSUOn_DW.is_algoritmus = MSUOn_IN_Sensor_privod2;

        /* Outport: '<Root>/Out_N' */
        /* Entry 'Sensor_privod2': '<S1>:66' */
        MSUOn_Y.Out_N = 11;
      }

      /* End of Inport: '<Root>/Bt_MSU' */
      break;

     case MSUOn_IN_Sensor_IRS:
      /* Outport: '<Root>/Out_IRS' */
      MSUOn_Y.Out_IRS = true;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 14;

      /* During 'Sensor_IRS': '<S1>:89' */
      if (MSUOn_DW.temporalCounter_i1 >= 1000U) {
        /* Transition: '<S1>:128' */
        MSUOn_DW.is_algoritmus = MSUOn_IN_Sensor_time;
        MSUOn_DW.temporalCounter_i1 = 0U;

        /* Outport: '<Root>/Out_MSU' */
        /* Entry 'Sensor_time': '<S1>:92' */
        MSUOn_Y.Out_MSU = true;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 15;
      }
      break;

     case MSUOn_IN_Sensor_privod2:
      /* Inport: '<Root>/NF_OFF' */
      /* During 'Sensor_privod2': '<S1>:66' */
      if (MSUOn_U.NF_OFF) {
        /* Transition: '<S1>:83' */
        MSUOn_DW.is_algoritmus = MSUOn_IN_Sensor_privod3;

        /* Outport: '<Root>/Out_polova' */
        /* Entry 'Sensor_privod3': '<S1>:82' */
        MSUOn_Y.Out_polova = true;

        /* Outport: '<Root>/Out_NK_OFF' */
        MSUOn_Y.Out_NK_OFF = false;

        /* Outport: '<Root>/Out_LS' */
        MSUOn_Y.Out_LS = false;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 12;
      } else {
        /* Transition: '<S1>:85' */
        MSUOn_DW.is_algoritmus = MSUOn_IN_WORK1;
        MSUOn_DW.temporalCounter_i1 = 0U;

        /* Outport: '<Root>/Out_NK_OFF' */
        /* Entry 'WORK1': '<S1>:84' */
        MSUOn_Y.Out_NK_OFF = true;

        /* Outport: '<Root>/Out_LS' */
        MSUOn_Y.Out_LS = true;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 13;
      }
      break;

     case MSUOn_IN_Sensor_privod3:
      /* Outport: '<Root>/Out_polova' */
      MSUOn_Y.Out_polova = true;

      /* Outport: '<Root>/Out_NK_OFF' */
      MSUOn_Y.Out_NK_OFF = false;

      /* Outport: '<Root>/Out_LS' */
      MSUOn_Y.Out_LS = false;

      /* Inport: '<Root>/In_IRS' */
      /* During 'Sensor_privod3': '<S1>:82' */
      if (MSUOn_U.In_IRS) {
        /* Transition: '<S1>:90' */
        MSUOn_DW.is_algoritmus = MSUOn_IN_Sensor_IRS;
        MSUOn_DW.temporalCounter_i1 = 0U;

        /* Outport: '<Root>/Out_IRS' */
        /* Entry 'Sensor_IRS': '<S1>:89' */
        MSUOn_Y.Out_IRS = true;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 14;
      } else {
        /* Transition: '<S1>:94' */
        MSUOn_DW.is_algoritmus = MSUOn_IN_Sensor_time;
        MSUOn_DW.temporalCounter_i1 = 0U;

        /* Outport: '<Root>/Out_MSU' */
        /* Entry 'Sensor_time': '<S1>:92' */
        MSUOn_Y.Out_MSU = true;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 15;
      }

      /* End of Inport: '<Root>/In_IRS' */
      break;

     case MSUOn_IN_Sensor_time:
      /* Outport: '<Root>/Out_MSU' */
      MSUOn_Y.Out_MSU = true;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 15;

      /* During 'Sensor_time': '<S1>:92' */
      if (MSUOn_DW.temporalCounter_i1 >= 500U) {
        /* Transition: '<S1>:98' */
        MSUOn_DW.is_algoritmus = MSUOn_IN_NO_ACTIVE_CHILD;
        MSUOn_DW.tp_algoritmus = 0U;
        MSUOn_DW.is_Osnova = MSUOn_IN_time2;

        /* Outport: '<Root>/IGN_KEY5' */
        /* Entry 'time2': '<S1>:97' */
        MSUOn_Y.IGN_KEY5 = false;
        MSUOn_DW.STATUS_MSU = true;

        /* Outport: '<Root>/Command_eng' */
        MSUOn_Y.Command_eng = false;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 16;
      }
      break;

     default:
      /* Outport: '<Root>/Out_NK_OFF' */
      MSUOn_Y.Out_NK_OFF = true;

      /* Outport: '<Root>/Out_LS' */
      MSUOn_Y.Out_LS = true;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 13;

      /* Inport: '<Root>/NF_OFF' */
      /* During 'WORK1': '<S1>:84' */
      if (MSUOn_U.NF_OFF) {
        /* Transition: '<S1>:86' */
        MSUOn_DW.is_algoritmus = MSUOn_IN_Sensor_privod3;

        /* Outport: '<Root>/Out_polova' */
        /* Entry 'Sensor_privod3': '<S1>:82' */
        MSUOn_Y.Out_polova = true;

        /* Outport: '<Root>/Out_NK_OFF' */
        MSUOn_Y.Out_NK_OFF = false;

        /* Outport: '<Root>/Out_LS' */
        MSUOn_Y.Out_LS = false;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 12;
      } else if ((MSUOn_DW.temporalCounter_i1 >= 600U) && (!MSUOn_U.NF_OFF)) {
        /* Transition: '<S1>:121' */
        MSUOn_DW.is_algoritmus = MSUOn_IN_NO_ACTIVE_CHILD;
        MSUOn_DW.tp_algoritmus = 0U;
        MSUOn_DW.is_Osnova = MSUOn_IN_Avar;

        /* Outport: '<Root>/Out_NK_OFF' */
        /* Entry 'Avar': '<S1>:120' */
        MSUOn_Y.Out_NK_OFF = false;

        /* Outport: '<Root>/Out_LS' */
        MSUOn_Y.Out_LS = false;

        /* Outport: '<Root>/Out_AVAR' */
        MSUOn_Y.Out_AVAR = 3;

        /* Outport: '<Root>/Out_N' */
        MSUOn_Y.Out_N = 20;
      }
      break;
    }
  }

  if (guard1) {
    /* Exit Internal 'algoritmus': '<S1>:96' */
    MSUOn_DW.is_algoritmus = MSUOn_IN_NO_ACTIVE_CHILD;
    MSUOn_DW.tp_algoritmus = 0U;
    MSUOn_DW.is_Osnova = MSUOn_IN_Intro;

    /* Outport: '<Root>/Out_MSU' */
    /* Entry 'Intro': '<S1>:1' */
    MSUOn_Y.Out_MSU = false;

    /* Outport: '<Root>/Out_IRS' */
    MSUOn_Y.Out_IRS = false;

    /* Outport: '<Root>/Out_polova' */
    MSUOn_Y.Out_polova = false;
    MSUOn_DW.STATUS_MSU = false;

    /* Outport: '<Root>/IGN_KEY5' */
    MSUOn_Y.IGN_KEY5 = false;

    /* Outport: '<Root>/Command_eng' */
    MSUOn_Y.Command_eng = false;

    /* Outport: '<Root>/Out_HONR' */
    MSUOn_Y.Out_HONR = false;

    /* Outport: '<Root>/Out_NK_OFF' */
    MSUOn_Y.Out_NK_OFF = false;

    /* Outport: '<Root>/Out_LS' */
    MSUOn_Y.Out_LS = false;

    /* Outport: '<Root>/Out_N' */
    MSUOn_Y.Out_N = 0;
  }

  /* End of Inport: '<Root>/In_ROAD' */
}

/* Function for Chart: '<Root>/MSUOn' */
static void MSUOn_BIG(void)
{
  /* During 'BIG': '<S1>:80' */
  /* During 'Bt_STOP': '<S1>:10' */
  switch (MSUOn_DW.is_Bt_STOP) {
   case MSUOn_IN_Bt:
    /* Inport: '<Root>/Bt_STOP' */
    /* During 'Bt': '<S1>:43' */
    if (MSUOn_U.Bt_STOP) {
      /* Transition: '<S1>:46' */
      MSUOn_DW.is_Bt_STOP = MSUOn_IN_Bt1;
      MSUOn_DW.temporalCounter_i2 = 0U;

      /* Entry 'Bt1': '<S1>:45' */
    }
    break;

   case MSUOn_IN_Bt1:
    /* Inport: '<Root>/Bt_STOP' */
    /* During 'Bt1': '<S1>:45' */
    if (!MSUOn_U.Bt_STOP) {
      /* Transition: '<S1>:49' */
      MSUOn_DW.is_Bt_STOP = MSUOn_IN_Bt;

      /* Entry 'Bt': '<S1>:43' */
      MSUOn_DW.STOP = false;
    } else if (MSUOn_DW.temporalCounter_i2 >= 200U) {
      /* Transition: '<S1>:151' */
      MSUOn_DW.is_Bt_STOP = MSUOn_IN_Bt2;

      /* Entry 'Bt2': '<S1>:150' */
      MSUOn_DW.STOP = true;
    }
    break;

   default:
    /* Inport: '<Root>/Bt_STOP' */
    /* During 'Bt2': '<S1>:150' */
    if (!MSUOn_U.Bt_STOP) {
      /* Transition: '<S1>:152' */
      MSUOn_DW.is_Bt_STOP = MSUOn_IN_Bt1;
      MSUOn_DW.temporalCounter_i2 = 0U;

      /* Entry 'Bt1': '<S1>:45' */
    }
    break;
  }

  /* During 'Bt_MSU': '<S1>:8' */
  switch (MSUOn_DW.is_Bt_MSU) {
   case MSUOn_IN_Bt:
    /* Inport: '<Root>/Bt_MSU' */
    /* During 'Bt': '<S1>:31' */
    if (MSUOn_U.Bt_MSU) {
      /* Transition: '<S1>:35' */
      MSUOn_DW.is_Bt_MSU = MSUOn_IN_Bt1;
    }
    break;

   case MSUOn_IN_Bt1:
    /* Inport: '<Root>/Bt_MSU' */
    /* During 'Bt1': '<S1>:33' */
    if (!MSUOn_U.Bt_MSU) {
      /* Transition: '<S1>:36' */
      MSUOn_DW.is_Bt_MSU = MSUOn_IN_Bt2;

      /* Entry 'Bt2': '<S1>:34' */
      MSUOn_DW.EXIT = true;
    }
    break;

   default:
    /* Inport: '<Root>/Bt_MSU' */
    /* During 'Bt2': '<S1>:34' */
    if (MSUOn_U.Bt_MSU) {
      /* Transition: '<S1>:78' */
      MSUOn_DW.is_Bt_MSU = MSUOn_IN_Bt;

      /* Entry 'Bt': '<S1>:31' */
      MSUOn_DW.EXIT = false;
    }
    break;
  }

  /* During 'Osnova': '<S1>:79' */
  switch (MSUOn_DW.is_Osnova) {
   case MSUOn_IN_AVAR_IRS:
    /* Outport: '<Root>/Out_N' */
    MSUOn_Y.Out_N = 5;

    /* Inport: '<Root>/In_ROAD' */
    /* During 'AVAR_IRS': '<S1>:132' */
    if (MSUOn_DW.EXIT || MSUOn_DW.STOP || MSUOn_U.In_ROAD) {
      /* Transition: '<S1>:147' */
      MSUOn_DW.is_Osnova = MSUOn_IN_Intro;

      /* Outport: '<Root>/Out_MSU' */
      /* Entry 'Intro': '<S1>:1' */
      MSUOn_Y.Out_MSU = false;

      /* Outport: '<Root>/Out_IRS' */
      MSUOn_Y.Out_IRS = false;

      /* Outport: '<Root>/Out_polova' */
      MSUOn_Y.Out_polova = false;
      MSUOn_DW.STATUS_MSU = false;

      /* Outport: '<Root>/IGN_KEY5' */
      MSUOn_Y.IGN_KEY5 = false;

      /* Outport: '<Root>/Command_eng' */
      MSUOn_Y.Command_eng = false;

      /* Outport: '<Root>/Out_HONR' */
      MSUOn_Y.Out_HONR = false;

      /* Outport: '<Root>/Out_NK_OFF' */
      MSUOn_Y.Out_NK_OFF = false;

      /* Outport: '<Root>/Out_LS' */
      MSUOn_Y.Out_LS = false;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 0;
    }
    break;

   case MSUOn_IN_AVAR_Valok:
    /* Outport: '<Root>/Out_N' */
    MSUOn_Y.Out_N = 6;

    /* Inport: '<Root>/In_ROAD' */
    /* During 'AVAR_Valok': '<S1>:138' */
    if (MSUOn_DW.EXIT || MSUOn_DW.STOP || MSUOn_U.In_ROAD) {
      /* Transition: '<S1>:140' */
      MSUOn_DW.is_Osnova = MSUOn_IN_Intro;

      /* Outport: '<Root>/Out_MSU' */
      /* Entry 'Intro': '<S1>:1' */
      MSUOn_Y.Out_MSU = false;

      /* Outport: '<Root>/Out_IRS' */
      MSUOn_Y.Out_IRS = false;

      /* Outport: '<Root>/Out_polova' */
      MSUOn_Y.Out_polova = false;
      MSUOn_DW.STATUS_MSU = false;

      /* Outport: '<Root>/IGN_KEY5' */
      MSUOn_Y.IGN_KEY5 = false;

      /* Outport: '<Root>/Command_eng' */
      MSUOn_Y.Command_eng = false;

      /* Outport: '<Root>/Out_HONR' */
      MSUOn_Y.Out_HONR = false;

      /* Outport: '<Root>/Out_NK_OFF' */
      MSUOn_Y.Out_NK_OFF = false;

      /* Outport: '<Root>/Out_LS' */
      MSUOn_Y.Out_LS = false;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 0;
    }
    break;

   case MSUOn_IN_Avar:
    /* Outport: '<Root>/Out_NK_OFF' */
    MSUOn_Y.Out_NK_OFF = false;

    /* Outport: '<Root>/Out_LS' */
    MSUOn_Y.Out_LS = false;

    /* Outport: '<Root>/Out_N' */
    MSUOn_Y.Out_N = 20;

    /* Inport: '<Root>/In_ROAD' */
    /* During 'Avar': '<S1>:120' */
    if (MSUOn_DW.EXIT || MSUOn_DW.STOP || MSUOn_U.In_ROAD) {
      /* Transition: '<S1>:122' */
      MSUOn_DW.is_Osnova = MSUOn_IN_Intro;

      /* Outport: '<Root>/Out_MSU' */
      /* Entry 'Intro': '<S1>:1' */
      MSUOn_Y.Out_MSU = false;

      /* Outport: '<Root>/Out_IRS' */
      MSUOn_Y.Out_IRS = false;

      /* Outport: '<Root>/Out_polova' */
      MSUOn_Y.Out_polova = false;
      MSUOn_DW.STATUS_MSU = false;

      /* Outport: '<Root>/IGN_KEY5' */
      MSUOn_Y.IGN_KEY5 = false;

      /* Outport: '<Root>/Command_eng' */
      MSUOn_Y.Command_eng = false;

      /* Outport: '<Root>/Out_HONR' */
      MSUOn_Y.Out_HONR = false;

      /* Outport: '<Root>/Out_NK_OFF' */
      MSUOn_Y.Out_NK_OFF = false;

      /* Outport: '<Root>/Out_LS' */
      MSUOn_Y.Out_LS = false;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 0;
    }
    break;

   case MSUOn_IN_Bt_MSU1:
    MSUOn_Bt_MSU1();
    break;

   case MSUOn_IN_END:
    /* Outport: '<Root>/Out_MSU' */
    MSUOn_Y.Out_MSU = false;

    /* Outport: '<Root>/Out_IRS' */
    MSUOn_Y.Out_IRS = false;

    /* Outport: '<Root>/Out_polova' */
    MSUOn_Y.Out_polova = false;

    /* Outport: '<Root>/Out_NK_OFF' */
    MSUOn_Y.Out_NK_OFF = false;

    /* Outport: '<Root>/Out_LS' */
    MSUOn_Y.Out_LS = false;

    /* Outport: '<Root>/Out_N' */
    MSUOn_Y.Out_N = 19;

    /* During 'END': '<S1>:24' */
    if (!MSUOn_DW.STATUS_MSU) {
      /* Transition: '<S1>:26' */
      MSUOn_DW.is_Osnova = MSUOn_IN_Intro;

      /* Outport: '<Root>/Out_MSU' */
      /* Entry 'Intro': '<S1>:1' */
      MSUOn_Y.Out_MSU = false;

      /* Outport: '<Root>/Out_IRS' */
      MSUOn_Y.Out_IRS = false;

      /* Outport: '<Root>/Out_polova' */
      MSUOn_Y.Out_polova = false;
      MSUOn_DW.STATUS_MSU = false;

      /* Outport: '<Root>/IGN_KEY5' */
      MSUOn_Y.IGN_KEY5 = false;

      /* Outport: '<Root>/Command_eng' */
      MSUOn_Y.Command_eng = false;

      /* Outport: '<Root>/Out_HONR' */
      MSUOn_Y.Out_HONR = false;

      /* Outport: '<Root>/Out_NK_OFF' */
      MSUOn_Y.Out_NK_OFF = false;

      /* Outport: '<Root>/Out_LS' */
      MSUOn_Y.Out_LS = false;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 0;
    }
    break;

   case MSUOn_IN_ENG:
    /* Outport: '<Root>/Out_N' */
    MSUOn_Y.Out_N = 1;

    /* During 'ENG': '<S1>:3' */
    if (!MSUOn_DW.STATUS_MSU) {
      /* Transition: '<S1>:14' */
      MSUOn_DW.is_Osnova = MSUOn_IN_Bt_MSU1;

      /* Entry 'Bt_MSU1': '<S1>:13' */
      MSUOn_DW.is_Bt_MSU1 = MSUOn_IN_Bt;

      /* Outport: '<Root>/Out_N' */
      /* Entry 'Bt': '<S1>:37' */
      MSUOn_Y.Out_N = 2;
    }
    break;

   case MSUOn_IN_Intro:
    /* Outport: '<Root>/Out_MSU' */
    MSUOn_Y.Out_MSU = false;

    /* Outport: '<Root>/Out_IRS' */
    MSUOn_Y.Out_IRS = false;

    /* Outport: '<Root>/Out_polova' */
    MSUOn_Y.Out_polova = false;

    /* Outport: '<Root>/IGN_KEY5' */
    MSUOn_Y.IGN_KEY5 = false;

    /* Outport: '<Root>/Command_eng' */
    MSUOn_Y.Command_eng = false;

    /* Outport: '<Root>/Out_HONR' */
    MSUOn_Y.Out_HONR = false;

    /* Outport: '<Root>/Out_NK_OFF' */
    MSUOn_Y.Out_NK_OFF = false;

    /* Outport: '<Root>/Out_LS' */
    MSUOn_Y.Out_LS = false;

    /* Outport: '<Root>/Out_N' */
    MSUOn_Y.Out_N = 0;

    /* Inport: '<Root>/Engine_franch' */
    /* During 'Intro': '<S1>:1' */
    if ((MSUOn_U.Engine_franch > 500) && (!MSUOn_DW.STOP)) {
      /* Transition: '<S1>:6' */
      MSUOn_DW.is_Osnova = MSUOn_IN_ENG;

      /* Outport: '<Root>/Out_AVAR' */
      /* Entry 'ENG': '<S1>:3' */
      MSUOn_Y.Out_AVAR = 0;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 1;
    }

    /* End of Inport: '<Root>/Engine_franch' */
    break;

   case MSUOn_IN_Sensor_privod:
    /* Inport: '<Root>/NF_OFF' */
    /* During 'Sensor_privod': '<S1>:20' */
    if (MSUOn_U.NF_OFF) {
      /* Transition: '<S1>:25' */
      MSUOn_DW.is_Osnova = MSUOn_IN_END;

      /* Outport: '<Root>/Out_MSU' */
      /* Entry 'END': '<S1>:24' */
      MSUOn_Y.Out_MSU = false;

      /* Outport: '<Root>/Out_IRS' */
      MSUOn_Y.Out_IRS = false;

      /* Outport: '<Root>/Out_polova' */
      MSUOn_Y.Out_polova = false;
      MSUOn_DW.STATUS_MSU = false;

      /* Outport: '<Root>/Out_NK_OFF' */
      MSUOn_Y.Out_NK_OFF = false;

      /* Outport: '<Root>/Out_LS' */
      MSUOn_Y.Out_LS = false;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 19;
    } else {
      /* Transition: '<S1>:29' */
      MSUOn_DW.is_Osnova = MSUOn_IN_WORK;
      MSUOn_DW.temporalCounter_i1 = 0U;

      /* Outport: '<Root>/Out_NK_OFF' */
      /* Entry 'WORK': '<S1>:27' */
      MSUOn_Y.Out_NK_OFF = true;

      /* Outport: '<Root>/Out_LS' */
      MSUOn_Y.Out_LS = true;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 18;
    }
    break;

   case MSUOn_IN_WORK:
    /* Outport: '<Root>/Out_NK_OFF' */
    MSUOn_Y.Out_NK_OFF = true;

    /* Outport: '<Root>/Out_LS' */
    MSUOn_Y.Out_LS = true;

    /* Outport: '<Root>/Out_N' */
    MSUOn_Y.Out_N = 18;

    /* Inport: '<Root>/NF_OFF' */
    /* During 'WORK': '<S1>:27' */
    if (MSUOn_U.NF_OFF) {
      /* Transition: '<S1>:30' */
      MSUOn_DW.is_Osnova = MSUOn_IN_END;

      /* Outport: '<Root>/Out_MSU' */
      /* Entry 'END': '<S1>:24' */
      MSUOn_Y.Out_MSU = false;

      /* Outport: '<Root>/Out_IRS' */
      MSUOn_Y.Out_IRS = false;

      /* Outport: '<Root>/Out_polova' */
      MSUOn_Y.Out_polova = false;
      MSUOn_DW.STATUS_MSU = false;

      /* Outport: '<Root>/Out_NK_OFF' */
      MSUOn_Y.Out_NK_OFF = false;

      /* Outport: '<Root>/Out_LS' */
      MSUOn_Y.Out_LS = false;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 19;
    } else if ((MSUOn_DW.temporalCounter_i1 >= 600U) && (!MSUOn_U.NF_OFF)) {
      /* Transition: '<S1>:124' */
      MSUOn_DW.is_Osnova = MSUOn_IN_Avar;

      /* Outport: '<Root>/Out_NK_OFF' */
      /* Entry 'Avar': '<S1>:120' */
      MSUOn_Y.Out_NK_OFF = false;

      /* Outport: '<Root>/Out_LS' */
      MSUOn_Y.Out_LS = false;

      /* Outport: '<Root>/Out_AVAR' */
      MSUOn_Y.Out_AVAR = 3;

      /* Outport: '<Root>/Out_N' */
      MSUOn_Y.Out_N = 20;
    }
    break;

   case MSUOn_IN_algoritmus:
    MSUOn_algoritmus();
    break;

   default:
    /* Outport: '<Root>/IGN_KEY5' */
    MSUOn_Y.IGN_KEY5 = false;

    /* Outport: '<Root>/Command_eng' */
    MSUOn_Y.Command_eng = false;

    /* Outport: '<Root>/Out_N' */
    MSUOn_Y.Out_N = 16;

    /* Inport: '<Root>/Bt_MSU' incorporates:
     *  Inport: '<Root>/In_ROAD'
     */
    /* During 'time2': '<S1>:97' */
    if ((MSUOn_DW.STATUS_MSU && MSUOn_DW.EXIT && (!MSUOn_U.Bt_MSU)) ||
        MSUOn_U.In_ROAD || MSUOn_DW.STOP) {
      /* Transition: '<S1>:119' */
      MSUOn_DW.is_Osnova = MSUOn_IN_Sensor_privod;

      /* Outport: '<Root>/Out_N' */
      /* Entry 'Sensor_privod': '<S1>:20' */
      MSUOn_Y.Out_N = 17;
    }
    break;
  }
}

/* Model step function */
void MSUOn_step(void)
{
  /* Chart: '<Root>/MSUOn' */
  if (MSUOn_DW.temporalCounter_i1 < 1023U) {
    MSUOn_DW.temporalCounter_i1++;
  }

  if (MSUOn_DW.temporalCounter_i2 < 255U) {
    MSUOn_DW.temporalCounter_i2++;
  }

  /* Gateway: MSUOn */
  /* During: MSUOn */
  if (MSUOn_DW.is_active_c3_MSUOn == 0U) {
    /* Entry: MSUOn */
    MSUOn_DW.is_active_c3_MSUOn = 1U;

    /* Entry Internal: MSUOn */
    /* Entry Internal 'BIG': '<S1>:80' */
    /* Entry 'Bt_STOP': '<S1>:10' */
    /* Entry Internal 'Bt_STOP': '<S1>:10' */
    /* Transition: '<S1>:54' */
    MSUOn_DW.is_Bt_STOP = MSUOn_IN_Bt;

    /* Entry 'Bt': '<S1>:43' */
    MSUOn_DW.STOP = false;

    /* Entry 'Bt_MSU': '<S1>:8' */
    /* Entry Internal 'Bt_MSU': '<S1>:8' */
    /* Transition: '<S1>:57' */
    MSUOn_DW.is_Bt_MSU = MSUOn_IN_Bt;

    /* Entry 'Bt': '<S1>:31' */
    MSUOn_DW.EXIT = false;

    /* Entry 'Osnova': '<S1>:79' */
    /* Entry Internal 'Osnova': '<S1>:79' */
    /* Transition: '<S1>:2' */
    MSUOn_DW.is_Osnova = MSUOn_IN_Intro;

    /* Outport: '<Root>/Out_MSU' */
    /* Entry 'Intro': '<S1>:1' */
    MSUOn_Y.Out_MSU = false;

    /* Outport: '<Root>/Out_IRS' */
    MSUOn_Y.Out_IRS = false;

    /* Outport: '<Root>/Out_polova' */
    MSUOn_Y.Out_polova = false;
    MSUOn_DW.STATUS_MSU = false;

    /* Outport: '<Root>/IGN_KEY5' */
    MSUOn_Y.IGN_KEY5 = false;

    /* Outport: '<Root>/Command_eng' */
    MSUOn_Y.Command_eng = false;

    /* Outport: '<Root>/Out_HONR' */
    MSUOn_Y.Out_HONR = false;

    /* Outport: '<Root>/Out_NK_OFF' */
    MSUOn_Y.Out_NK_OFF = false;

    /* Outport: '<Root>/Out_LS' */
    MSUOn_Y.Out_LS = false;

    /* Outport: '<Root>/Out_N' */
    MSUOn_Y.Out_N = 0;
  } else {
    MSUOn_BIG();
  }

  /* End of Chart: '<Root>/MSUOn' */
}

/* Model initialize function */
void MSUOn_initialize(void)
{
  /* (no initialization code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
