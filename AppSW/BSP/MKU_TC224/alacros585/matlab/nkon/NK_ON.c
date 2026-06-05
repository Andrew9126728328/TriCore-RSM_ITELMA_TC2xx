/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: NK_ON.c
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

#include "NK_ON.h"
#include "NK_ON_private.h"

/* Named constants for Chart: '<Root>/Chart' */
#define NK_ON_IN_Alg                   ((uint8_T)1U)
#define NK_ON_IN_Alg2                  ((uint8_T)1U)
#define NK_ON_IN_Alg3                  ((uint8_T)2U)
#define NK_ON_IN_Algorytmuse           ((uint8_T)1U)
#define NK_ON_IN_Algorytmuse2          ((uint8_T)2U)
#define NK_ON_IN_Block1                ((uint8_T)3U)
#define NK_ON_IN_Block2                ((uint8_T)4U)
#define NK_ON_IN_ERROR                 ((uint8_T)5U)
#define NK_ON_IN_ERROR1                ((uint8_T)6U)
#define NK_ON_IN_ERROR2                ((uint8_T)7U)
#define NK_ON_IN_NO_ACTIVE_CHILD       ((uint8_T)0U)
#define NK_ON_IN_OTKL_NK               ((uint8_T)8U)
#define NK_ON_IN_OTKL_NK2              ((uint8_T)9U)
#define NK_ON_IN_Task_W                ((uint8_T)2U)
#define NK_ON_IN_Time1                 ((uint8_T)3U)
#define NK_ON_IN_Vhod                  ((uint8_T)10U)
#define NK_ON_IN_Vkl                   ((uint8_T)3U)
#define NK_ON_IN_inicializacia         ((uint8_T)11U)

/* Block signals and states (default storage) */
DW_NK_ON_T NK_ON_DW;

/* External inputs (root inport signals with default storage) */
ExtU_NK_ON_T NK_ON_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_NK_ON_T NK_ON_Y;

/* Forward declaration for local functions */
static void NK_ON_Algorytmuse(void);
static void NK_ON_Algorytmuse2(void);

/* Function for Chart: '<Root>/Chart' */
static void NK_ON_Algorytmuse(void)
{
  uint16_T ERROR;
  uint16_T Statnk;
  uint16_T temporalCounter_i1;
  uint8_T is_Algorytmuse;
  uint8_T is_c3_NK_ON;
  boolean_T Horn;
  boolean_T Ign_KEY5;
  boolean_T In_Mode;
  boolean_T Out_midle;
  boolean_T Out_vkl_LS;
  boolean_T Out_vkl_NK;

  /* Outport: '<Root>/Out_vkl_LS' */
  Out_vkl_LS = NK_ON_Y.Out_vkl_LS;

  /* Outport: '<Root>/Out_vkl_NK' */
  Out_vkl_NK = NK_ON_Y.Out_vkl_NK;

  /* Outport: '<Root>/Horn' */
  Horn = NK_ON_Y.Horn;

  /* Outport: '<Root>/Out_midle' */
  Out_midle = NK_ON_Y.Out_midle;

  /* Outport: '<Root>/Ign_KEY5' */
  Ign_KEY5 = NK_ON_Y.Ign_KEY5;
  is_c3_NK_ON = NK_ON_DW.is_c3_NK_ON;
  ERROR = NK_ON_Y.ERROR;
  temporalCounter_i1 = NK_ON_DW.temporalCounter_i1;
  is_Algorytmuse = NK_ON_DW.is_Algorytmuse;

  /* Inport: '<Root>/In_Mode' incorporates:
   *  Inport: '<Root>/AVAR_NK'
   *  Inport: '<Root>/In_Road'
   *  Inport: '<Root>/In_VKL_NK'
   *  Inport: '<Root>/In_chair'
   *  Inport: '<Root>/QS'
   *  Inport: '<Root>/RED_STOP'
   */
  In_Mode = NK_ON_U.In_Mode;
  if (!In_Mode) {
    is_Algorytmuse = NK_ON_IN_NO_ACTIVE_CHILD;
    is_c3_NK_ON = NK_ON_IN_ERROR;
    temporalCounter_i1 = 0U;
    ERROR = (uint16_T)(ERROR & 0x02);

    /* Outport: '<Root>/Horn' */
    Horn = false;

    /* Outport: '<Root>/Statnk' */
    Statnk = 7U;
  } else if ((!NK_ON_U.In_VKL_NK) || NK_ON_U.In_Road || NK_ON_U.QS ||
             NK_ON_U.RED_STOP || NK_ON_U.AVAR_NK || (!NK_ON_U.In_chair)) {
    is_Algorytmuse = NK_ON_IN_NO_ACTIVE_CHILD;
    is_c3_NK_ON = NK_ON_IN_Vhod;
    ERROR = 0U;

    /* Outport: '<Root>/Ign_KEY5' */
    Ign_KEY5 = false;

    /* Outport: '<Root>/Out_midle' */
    Out_midle = false;

    /* Outport: '<Root>/Horn' */
    Horn = false;

    /* Outport: '<Root>/Out_vkl_NK' */
    Out_vkl_NK = false;

    /* Outport: '<Root>/Out_vkl_LS' */
    Out_vkl_LS = false;

    /* Outport: '<Root>/Out_MOTO_ON' */
    NK_ON_Y.Out_MOTO_ON = false;

    /* Outport: '<Root>/Out_vikl_NK' */
    NK_ON_Y.Out_vikl_NK = false;

    /* Outport: '<Root>/Statnk' */
    Statnk = 0U;
  } else {
    switch (is_Algorytmuse) {
     case NK_ON_IN_Alg:
      /* Outport: '<Root>/Ign_KEY5' */
      Ign_KEY5 = true;

      /* Outport: '<Root>/Horn' */
      Horn = true;

      /* Outport: '<Root>/Statnk' */
      Statnk = 6U;
      if (temporalCounter_i1 >= 200U) {
        is_Algorytmuse = NK_ON_IN_NO_ACTIVE_CHILD;
        is_c3_NK_ON = NK_ON_IN_Algorytmuse2;
        NK_ON_DW.is_Algorytmuse2 = NK_ON_IN_Alg2;
        temporalCounter_i1 = 0U;

        /* Outport: '<Root>/Horn' */
        Horn = false;

        /* Outport: '<Root>/Out_vkl_NK' */
        Out_vkl_NK = true;

        /* Outport: '<Root>/Out_vkl_LS' */
        Out_vkl_LS = true;

        /* Outport: '<Root>/Statnk' */
        Statnk = 8U;
      }
      break;

     case NK_ON_IN_Task_W:
      /* Outport: '<Root>/Out_midle' */
      Out_midle = true;

      /* Outport: '<Root>/Statnk' */
      Statnk = 5U;

      /* Inport: '<Root>/In_W' */
      if (NK_ON_U.In_W < 1050) {
        is_Algorytmuse = NK_ON_IN_Alg;
        temporalCounter_i1 = 0U;

        /* Outport: '<Root>/Ign_KEY5' */
        Ign_KEY5 = true;

        /* Outport: '<Root>/Horn' */
        Horn = true;

        /* Outport: '<Root>/Statnk' */
        Statnk = 6U;
      }

      /* End of Inport: '<Root>/In_W' */
      break;

     default:
      /* Outport: '<Root>/Statnk' */
      /* case IN_Vkl: */
      Statnk = 4U;
      if (In_Mode) {
        is_Algorytmuse = NK_ON_IN_Task_W;

        /* Outport: '<Root>/Out_midle' */
        Out_midle = true;

        /* Outport: '<Root>/Statnk' */
        Statnk = 5U;
      }
      break;
    }
  }

  /* End of Inport: '<Root>/In_Mode' */
  NK_ON_DW.is_Algorytmuse = is_Algorytmuse;
  NK_ON_DW.temporalCounter_i1 = temporalCounter_i1;
  NK_ON_Y.ERROR = ERROR;
  NK_ON_DW.is_c3_NK_ON = is_c3_NK_ON;

  /* Outport: '<Root>/Ign_KEY5' */
  NK_ON_Y.Ign_KEY5 = Ign_KEY5;

  /* Outport: '<Root>/Out_midle' */
  NK_ON_Y.Out_midle = Out_midle;

  /* Outport: '<Root>/Statnk' */
  NK_ON_Y.Statnk = Statnk;

  /* Outport: '<Root>/Horn' */
  NK_ON_Y.Horn = Horn;

  /* Outport: '<Root>/Out_vkl_NK' */
  NK_ON_Y.Out_vkl_NK = Out_vkl_NK;

  /* Outport: '<Root>/Out_vkl_LS' */
  NK_ON_Y.Out_vkl_LS = Out_vkl_LS;
}

/* Function for Chart: '<Root>/Chart' */
static void NK_ON_Algorytmuse2(void)
{
  uint16_T Statnk;
  uint16_T temporalCounter_i1;
  uint8_T is_Algorytmuse2;
  uint8_T is_c3_NK_ON;
  boolean_T Horn;
  boolean_T Ign_KEY5;
  boolean_T In_NK_ON;
  boolean_T Out_MOTO_ON;
  boolean_T Out_midle;
  boolean_T Out_vkl_LS;
  boolean_T Out_vkl_NK;

  /* Outport: '<Root>/Ign_KEY5' */
  Ign_KEY5 = NK_ON_Y.Ign_KEY5;

  /* Outport: '<Root>/Out_vkl_LS' */
  Out_vkl_LS = NK_ON_Y.Out_vkl_LS;

  /* Outport: '<Root>/Out_MOTO_ON' */
  Out_MOTO_ON = NK_ON_Y.Out_MOTO_ON;

  /* Outport: '<Root>/Out_vkl_NK' */
  Out_vkl_NK = NK_ON_Y.Out_vkl_NK;

  /* Outport: '<Root>/Out_midle' */
  Out_midle = NK_ON_Y.Out_midle;

  /* Outport: '<Root>/Horn' */
  Horn = NK_ON_Y.Horn;
  is_c3_NK_ON = NK_ON_DW.is_c3_NK_ON;
  temporalCounter_i1 = NK_ON_DW.temporalCounter_i1;
  is_Algorytmuse2 = NK_ON_DW.is_Algorytmuse2;

  /* Inport: '<Root>/In_NK_ON' */
  In_NK_ON = NK_ON_U.In_NK_ON;

  /* Inport: '<Root>/In_MSU' incorporates:
   *  Inport: '<Root>/AVAR_NK'
   *  Inport: '<Root>/In_Mode'
   *  Inport: '<Root>/In_Road'
   *  Inport: '<Root>/In_VKL_NK'
   *  Inport: '<Root>/In_chair'
   *  Inport: '<Root>/QS'
   *  Inport: '<Root>/RED_STOP'
   */
  if ((!NK_ON_U.In_MSU) || (!NK_ON_U.In_VKL_NK) || NK_ON_U.In_Road || NK_ON_U.QS
      || NK_ON_U.RED_STOP || NK_ON_U.AVAR_NK || (!NK_ON_U.In_Mode) ||
      (!NK_ON_U.In_chair)) {
    is_Algorytmuse2 = NK_ON_IN_NO_ACTIVE_CHILD;
    is_c3_NK_ON = NK_ON_IN_OTKL_NK;
    temporalCounter_i1 = 0U;

    /* Outport: '<Root>/Out_vikl_NK' */
    NK_ON_Y.Out_vikl_NK = true;

    /* Outport: '<Root>/Out_vkl_LS' */
    Out_vkl_LS = true;

    /* Outport: '<Root>/Out_vkl_NK' */
    Out_vkl_NK = false;

    /* Outport: '<Root>/Out_MOTO_ON' */
    Out_MOTO_ON = false;

    /* Outport: '<Root>/Ign_KEY5' */
    Ign_KEY5 = false;

    /* Outport: '<Root>/Statnk' */
    Statnk = 12U;
  } else {
    switch (is_Algorytmuse2) {
     case NK_ON_IN_Alg2:
      /* Outport: '<Root>/Horn' */
      Horn = false;

      /* Outport: '<Root>/Out_vkl_NK' */
      Out_vkl_NK = true;

      /* Outport: '<Root>/Out_vkl_LS' */
      Out_vkl_LS = true;

      /* Outport: '<Root>/Statnk' */
      Statnk = 8U;

      /* Inport: '<Root>/In_NK_ON' incorporates:
       *  Inport: '<Root>/In_NK_OFF'
       */
      if ((!In_NK_ON) || NK_ON_U.In_NK_OFF) {
        is_Algorytmuse2 = NK_ON_IN_Time1;
        temporalCounter_i1 = 0U;

        /* Outport: '<Root>/Statnk' */
        Statnk = 10U;
      } else if (In_NK_ON && (temporalCounter_i1 >= 300U)) {
        is_Algorytmuse2 = NK_ON_IN_Alg3;

        /* Outport: '<Root>/Out_midle' */
        Out_midle = false;

        /* Outport: '<Root>/Out_MOTO_ON' */
        Out_MOTO_ON = true;

        /* Outport: '<Root>/Ign_KEY5' */
        Ign_KEY5 = false;

        /* Outport: '<Root>/Out_vkl_NK' */
        Out_vkl_NK = false;

        /* Outport: '<Root>/Out_vkl_LS' */
        Out_vkl_LS = false;

        /* Outport: '<Root>/Statnk' */
        Statnk = 9U;
      }
      break;

     case NK_ON_IN_Alg3:
      /* Outport: '<Root>/Out_midle' */
      Out_midle = false;

      /* Outport: '<Root>/Out_MOTO_ON' */
      Out_MOTO_ON = true;

      /* Outport: '<Root>/Ign_KEY5' */
      Ign_KEY5 = false;

      /* Outport: '<Root>/Out_vkl_NK' */
      Out_vkl_NK = false;

      /* Outport: '<Root>/Out_vkl_LS' */
      Out_vkl_LS = false;

      /* Outport: '<Root>/Statnk' */
      Statnk = 9U;
      break;

     default:
      /* Outport: '<Root>/Statnk' */
      /* Inport: '<Root>/In_NK_ON' */
      /* case IN_Time1: */
      Statnk = 10U;
      if (temporalCounter_i1 >= 600U) {
        is_Algorytmuse2 = NK_ON_IN_NO_ACTIVE_CHILD;
        is_c3_NK_ON = NK_ON_IN_ERROR1;
        temporalCounter_i1 = 0U;

        /* Outport: '<Root>/ERROR' */
        NK_ON_Y.ERROR = (uint16_T)(NK_ON_Y.ERROR & 0x04);

        /* Outport: '<Root>/Out_vkl_NK' */
        Out_vkl_NK = false;

        /* Outport: '<Root>/Out_vkl_LS' */
        Out_vkl_LS = false;

        /* Outport: '<Root>/Statnk' */
        Statnk = 11U;
      } else if (In_NK_ON) {
        is_Algorytmuse2 = NK_ON_IN_Alg2;
        temporalCounter_i1 = 0U;

        /* Outport: '<Root>/Horn' */
        Horn = false;

        /* Outport: '<Root>/Out_vkl_NK' */
        Out_vkl_NK = true;

        /* Outport: '<Root>/Out_vkl_LS' */
        Out_vkl_LS = true;

        /* Outport: '<Root>/Statnk' */
        Statnk = 8U;
      }
      break;
    }
  }

  /* End of Inport: '<Root>/In_MSU' */
  NK_ON_DW.is_Algorytmuse2 = is_Algorytmuse2;
  NK_ON_DW.temporalCounter_i1 = temporalCounter_i1;
  NK_ON_DW.is_c3_NK_ON = is_c3_NK_ON;

  /* Outport: '<Root>/Horn' */
  NK_ON_Y.Horn = Horn;

  /* Outport: '<Root>/Out_midle' */
  NK_ON_Y.Out_midle = Out_midle;

  /* Outport: '<Root>/Statnk' */
  NK_ON_Y.Statnk = Statnk;

  /* Outport: '<Root>/Out_vkl_NK' */
  NK_ON_Y.Out_vkl_NK = Out_vkl_NK;

  /* Outport: '<Root>/Out_MOTO_ON' */
  NK_ON_Y.Out_MOTO_ON = Out_MOTO_ON;

  /* Outport: '<Root>/Out_vkl_LS' */
  NK_ON_Y.Out_vkl_LS = Out_vkl_LS;

  /* Outport: '<Root>/Ign_KEY5' */
  NK_ON_Y.Ign_KEY5 = Ign_KEY5;
}

/* Model step function */
void NK_ON_step(void)
{
  boolean_T In_NK_OFF;
  boolean_T In_Road;
  boolean_T In_VKL_NK;
  boolean_T In_chair;

  /* Inport: '<Root>/In_VKL_NK' */
  In_VKL_NK = NK_ON_U.In_VKL_NK;

  /* Inport: '<Root>/In_NK_OFF' */
  In_NK_OFF = NK_ON_U.In_NK_OFF;

  /* Inport: '<Root>/In_chair' */
  In_chair = NK_ON_U.In_chair;

  /* Inport: '<Root>/In_Road' */
  In_Road = NK_ON_U.In_Road;

  /* Chart: '<Root>/Chart' incorporates:
   *  Inport: '<Root>/In_NK_OFF'
   *  Inport: '<Root>/In_NK_ON'
   *  Inport: '<Root>/In_Road'
   *  Inport: '<Root>/In_VKL_NK'
   *  Inport: '<Root>/In_W'
   *  Inport: '<Root>/In_chair'
   *  Inport: '<Root>/RED_STOP'
   */
  if (NK_ON_DW.temporalCounter_i1 < 1023U) {
    NK_ON_DW.temporalCounter_i1++;
  }

  if (NK_ON_DW.is_active_c3_NK_ON == 0U) {
    NK_ON_DW.is_active_c3_NK_ON = 1U;
    NK_ON_DW.is_c3_NK_ON = NK_ON_IN_Vhod;

    /* Outport: '<Root>/ERROR' */
    NK_ON_Y.ERROR = 0U;

    /* Outport: '<Root>/Ign_KEY5' */
    NK_ON_Y.Ign_KEY5 = false;

    /* Outport: '<Root>/Out_midle' */
    NK_ON_Y.Out_midle = false;

    /* Outport: '<Root>/Horn' */
    NK_ON_Y.Horn = false;

    /* Outport: '<Root>/Out_vkl_NK' */
    NK_ON_Y.Out_vkl_NK = false;

    /* Outport: '<Root>/Out_vkl_LS' */
    NK_ON_Y.Out_vkl_LS = false;

    /* Outport: '<Root>/Out_MOTO_ON' */
    NK_ON_Y.Out_MOTO_ON = false;

    /* Outport: '<Root>/Out_vikl_NK' */
    NK_ON_Y.Out_vikl_NK = false;

    /* Outport: '<Root>/Statnk' */
    NK_ON_Y.Statnk = 0U;
  } else {
    switch (NK_ON_DW.is_c3_NK_ON) {
     case NK_ON_IN_Algorytmuse:
      NK_ON_Algorytmuse();
      break;

     case NK_ON_IN_Algorytmuse2:
      NK_ON_Algorytmuse2();
      break;

     case NK_ON_IN_Block1:
      /* Outport: '<Root>/Statnk' */
      NK_ON_Y.Statnk = 1U;
      if (!In_Road) {
        NK_ON_DW.is_c3_NK_ON = NK_ON_IN_Vhod;

        /* Outport: '<Root>/ERROR' */
        NK_ON_Y.ERROR = 0U;

        /* Outport: '<Root>/Ign_KEY5' */
        NK_ON_Y.Ign_KEY5 = false;

        /* Outport: '<Root>/Out_midle' */
        NK_ON_Y.Out_midle = false;

        /* Outport: '<Root>/Horn' */
        NK_ON_Y.Horn = false;

        /* Outport: '<Root>/Out_vkl_NK' */
        NK_ON_Y.Out_vkl_NK = false;

        /* Outport: '<Root>/Out_vkl_LS' */
        NK_ON_Y.Out_vkl_LS = false;

        /* Outport: '<Root>/Out_MOTO_ON' */
        NK_ON_Y.Out_MOTO_ON = false;

        /* Outport: '<Root>/Out_vikl_NK' */
        NK_ON_Y.Out_vikl_NK = false;

        /* Outport: '<Root>/Statnk' */
        NK_ON_Y.Statnk = 0U;
      }
      break;

     case NK_ON_IN_Block2:
      /* Outport: '<Root>/Statnk' */
      NK_ON_Y.Statnk = 2U;
      if (In_chair) {
        NK_ON_DW.is_c3_NK_ON = NK_ON_IN_Vhod;

        /* Outport: '<Root>/ERROR' */
        NK_ON_Y.ERROR = 0U;

        /* Outport: '<Root>/Ign_KEY5' */
        NK_ON_Y.Ign_KEY5 = false;

        /* Outport: '<Root>/Out_midle' */
        NK_ON_Y.Out_midle = false;

        /* Outport: '<Root>/Horn' */
        NK_ON_Y.Horn = false;

        /* Outport: '<Root>/Out_vkl_NK' */
        NK_ON_Y.Out_vkl_NK = false;

        /* Outport: '<Root>/Out_vkl_LS' */
        NK_ON_Y.Out_vkl_LS = false;

        /* Outport: '<Root>/Out_MOTO_ON' */
        NK_ON_Y.Out_MOTO_ON = false;

        /* Outport: '<Root>/Out_vikl_NK' */
        NK_ON_Y.Out_vikl_NK = false;

        /* Outport: '<Root>/Statnk' */
        NK_ON_Y.Statnk = 0U;
      }
      break;

     case NK_ON_IN_ERROR:
      /* Outport: '<Root>/Horn' */
      NK_ON_Y.Horn = false;

      /* Outport: '<Root>/Statnk' */
      NK_ON_Y.Statnk = 7U;
      if (NK_ON_DW.temporalCounter_i1 >= 200U) {
        NK_ON_DW.is_c3_NK_ON = NK_ON_IN_Vhod;

        /* Outport: '<Root>/ERROR' */
        NK_ON_Y.ERROR = 0U;

        /* Outport: '<Root>/Ign_KEY5' */
        NK_ON_Y.Ign_KEY5 = false;

        /* Outport: '<Root>/Out_midle' */
        NK_ON_Y.Out_midle = false;

        /* Outport: '<Root>/Horn' */
        NK_ON_Y.Horn = false;

        /* Outport: '<Root>/Out_vkl_NK' */
        NK_ON_Y.Out_vkl_NK = false;

        /* Outport: '<Root>/Out_vkl_LS' */
        NK_ON_Y.Out_vkl_LS = false;

        /* Outport: '<Root>/Out_MOTO_ON' */
        NK_ON_Y.Out_MOTO_ON = false;

        /* Outport: '<Root>/Out_vikl_NK' */
        NK_ON_Y.Out_vikl_NK = false;

        /* Outport: '<Root>/Statnk' */
        NK_ON_Y.Statnk = 0U;
      }
      break;

     case NK_ON_IN_ERROR1:
      /* Outport: '<Root>/Out_vkl_NK' */
      NK_ON_Y.Out_vkl_NK = false;

      /* Outport: '<Root>/Out_vkl_LS' */
      NK_ON_Y.Out_vkl_LS = false;

      /* Outport: '<Root>/Statnk' */
      NK_ON_Y.Statnk = 11U;
      if (NK_ON_DW.temporalCounter_i1 >= 200U) {
        NK_ON_DW.is_c3_NK_ON = NK_ON_IN_Vhod;

        /* Outport: '<Root>/ERROR' */
        NK_ON_Y.ERROR = 0U;

        /* Outport: '<Root>/Ign_KEY5' */
        NK_ON_Y.Ign_KEY5 = false;

        /* Outport: '<Root>/Out_midle' */
        NK_ON_Y.Out_midle = false;

        /* Outport: '<Root>/Horn' */
        NK_ON_Y.Horn = false;

        /* Outport: '<Root>/Out_vkl_NK' */
        NK_ON_Y.Out_vkl_NK = false;

        /* Outport: '<Root>/Out_vkl_LS' */
        NK_ON_Y.Out_vkl_LS = false;

        /* Outport: '<Root>/Out_MOTO_ON' */
        NK_ON_Y.Out_MOTO_ON = false;

        /* Outport: '<Root>/Out_vikl_NK' */
        NK_ON_Y.Out_vikl_NK = false;

        /* Outport: '<Root>/Statnk' */
        NK_ON_Y.Statnk = 0U;
      }
      break;

     case NK_ON_IN_ERROR2:
      /* Outport: '<Root>/Out_vikl_NK' */
      NK_ON_Y.Out_vikl_NK = false;

      /* Outport: '<Root>/Out_vkl_LS' */
      NK_ON_Y.Out_vkl_LS = false;

      /* Outport: '<Root>/Statnk' */
      NK_ON_Y.Statnk = 13U;
      if (NK_ON_DW.temporalCounter_i1 >= 200U) {
        NK_ON_DW.is_c3_NK_ON = NK_ON_IN_Vhod;

        /* Outport: '<Root>/ERROR' */
        NK_ON_Y.ERROR = 0U;

        /* Outport: '<Root>/Ign_KEY5' */
        NK_ON_Y.Ign_KEY5 = false;

        /* Outport: '<Root>/Out_midle' */
        NK_ON_Y.Out_midle = false;

        /* Outport: '<Root>/Horn' */
        NK_ON_Y.Horn = false;

        /* Outport: '<Root>/Out_vkl_NK' */
        NK_ON_Y.Out_vkl_NK = false;

        /* Outport: '<Root>/Out_vkl_LS' */
        NK_ON_Y.Out_vkl_LS = false;

        /* Outport: '<Root>/Out_MOTO_ON' */
        NK_ON_Y.Out_MOTO_ON = false;

        /* Outport: '<Root>/Out_vikl_NK' */
        NK_ON_Y.Out_vikl_NK = false;

        /* Outport: '<Root>/Statnk' */
        NK_ON_Y.Statnk = 0U;
      }
      break;

     case NK_ON_IN_OTKL_NK:
      /* Outport: '<Root>/Out_vikl_NK' */
      NK_ON_Y.Out_vikl_NK = true;

      /* Outport: '<Root>/Out_vkl_LS' */
      NK_ON_Y.Out_vkl_LS = true;

      /* Outport: '<Root>/Out_vkl_NK' */
      NK_ON_Y.Out_vkl_NK = false;

      /* Outport: '<Root>/Out_MOTO_ON' */
      NK_ON_Y.Out_MOTO_ON = false;

      /* Outport: '<Root>/Ign_KEY5' */
      NK_ON_Y.Ign_KEY5 = false;

      /* Outport: '<Root>/Statnk' */
      NK_ON_Y.Statnk = 12U;
      if (In_NK_OFF && (NK_ON_DW.temporalCounter_i1 >= 300U)) {
        NK_ON_DW.is_c3_NK_ON = NK_ON_IN_OTKL_NK2;
        NK_ON_DW.temporalCounter_i1 = 0U;

        /* Outport: '<Root>/Statnk' */
        NK_ON_Y.Statnk = 14U;
      } else if ((NK_ON_U.In_NK_ON || (!In_NK_OFF)) &&
                 (NK_ON_DW.temporalCounter_i1 >= 600U)) {
        NK_ON_DW.is_c3_NK_ON = NK_ON_IN_ERROR2;
        NK_ON_DW.temporalCounter_i1 = 0U;

        /* Outport: '<Root>/ERROR' */
        NK_ON_Y.ERROR = (uint16_T)(NK_ON_Y.ERROR & 0x08);

        /* Outport: '<Root>/Out_vikl_NK' */
        NK_ON_Y.Out_vikl_NK = false;

        /* Outport: '<Root>/Out_vkl_LS' */
        NK_ON_Y.Out_vkl_LS = false;

        /* Outport: '<Root>/Statnk' */
        NK_ON_Y.Statnk = 13U;
      }
      break;

     case NK_ON_IN_OTKL_NK2:
      /* Outport: '<Root>/Statnk' */
      NK_ON_Y.Statnk = 14U;
      if (NK_ON_DW.temporalCounter_i1 >= 300U) {
        NK_ON_DW.is_c3_NK_ON = NK_ON_IN_Vhod;

        /* Outport: '<Root>/ERROR' */
        NK_ON_Y.ERROR = 0U;

        /* Outport: '<Root>/Ign_KEY5' */
        NK_ON_Y.Ign_KEY5 = false;

        /* Outport: '<Root>/Out_midle' */
        NK_ON_Y.Out_midle = false;

        /* Outport: '<Root>/Horn' */
        NK_ON_Y.Horn = false;

        /* Outport: '<Root>/Out_vkl_NK' */
        NK_ON_Y.Out_vkl_NK = false;

        /* Outport: '<Root>/Out_vkl_LS' */
        NK_ON_Y.Out_vkl_LS = false;

        /* Outport: '<Root>/Out_MOTO_ON' */
        NK_ON_Y.Out_MOTO_ON = false;

        /* Outport: '<Root>/Out_vikl_NK' */
        NK_ON_Y.Out_vikl_NK = false;

        /* Outport: '<Root>/Statnk' */
        NK_ON_Y.Statnk = 0U;
      }
      break;

     case NK_ON_IN_Vhod:
      /* Outport: '<Root>/Ign_KEY5' */
      NK_ON_Y.Ign_KEY5 = false;

      /* Outport: '<Root>/Out_midle' */
      NK_ON_Y.Out_midle = false;

      /* Outport: '<Root>/Horn' */
      NK_ON_Y.Horn = false;

      /* Outport: '<Root>/Out_vkl_NK' */
      NK_ON_Y.Out_vkl_NK = false;

      /* Outport: '<Root>/Out_vkl_LS' */
      NK_ON_Y.Out_vkl_LS = false;

      /* Outport: '<Root>/Out_MOTO_ON' */
      NK_ON_Y.Out_MOTO_ON = false;

      /* Outport: '<Root>/Out_vikl_NK' */
      NK_ON_Y.Out_vikl_NK = false;

      /* Outport: '<Root>/Statnk' */
      NK_ON_Y.Statnk = 0U;
      if ((!In_Road) && (!In_VKL_NK) && In_chair && (NK_ON_U.In_W > 500) &&
          (!NK_ON_U.RED_STOP)) {
        NK_ON_DW.is_c3_NK_ON = NK_ON_IN_inicializacia;

        /* Outport: '<Root>/Statnk' */
        NK_ON_Y.Statnk = 3U;
      } else if (In_Road) {
        NK_ON_DW.is_c3_NK_ON = NK_ON_IN_Block1;

        /* Outport: '<Root>/ERROR' */
        NK_ON_Y.ERROR &= 0x01;

        /* Outport: '<Root>/Statnk' */
        NK_ON_Y.Statnk = 1U;
      } else if (!In_chair) {
        NK_ON_DW.is_c3_NK_ON = NK_ON_IN_Block2;

        /* Outport: '<Root>/ERROR' */
        NK_ON_Y.ERROR = (uint16_T)(NK_ON_Y.ERROR & 0x10);

        /* Outport: '<Root>/Statnk' */
        NK_ON_Y.Statnk = 2U;
      }
      break;

     default:
      /* Outport: '<Root>/Statnk' */
      /* case IN_inicializacia: */
      NK_ON_Y.Statnk = 3U;
      if (In_VKL_NK) {
        NK_ON_DW.is_c3_NK_ON = NK_ON_IN_Algorytmuse;
        NK_ON_DW.is_Algorytmuse = NK_ON_IN_Vkl;

        /* Outport: '<Root>/Statnk' */
        NK_ON_Y.Statnk = 4U;
      }
      break;
    }
  }

  /* End of Chart: '<Root>/Chart' */
}

/* Model initialize function */
void NK_ON_initialize(void)
{
  /* (no initialization code required) */
}

/* Model terminate function */
void NK_ON_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
