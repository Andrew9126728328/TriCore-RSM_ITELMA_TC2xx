/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: GST.c
 *
 * Code generated for Simulink model 'GST'.
 *
 * Model version                  : 1.855
 * Simulink Coder version         : 9.6 (R2021b) 14-May-2021
 * C/C++ source code generated on : Tue Aug  9 17:54:23 2022
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "GST.h"
#include "GST_private.h"

/* Named constants for Chart: '<Root>/CalibrationGstMcm' */
#define GST_IN_ACdown                  ((uint8_T)1U)
#define GST_IN_A_C                     ((uint8_T)2U)
#define GST_IN_B_C                     ((uint8_T)3U)
#define GST_IN_CCdown                  ((uint8_T)4U)
#define GST_IN_C_C                     ((uint8_T)5U)
#define GST_IN_DCdown                  ((uint8_T)6U)
#define GST_IN_DWS                     ((uint8_T)1U)
#define GST_IN_DWS1                    ((uint8_T)2U)
#define GST_IN_D_C                     ((uint8_T)7U)
#define GST_IN_Filtr_OLD               ((uint8_T)8U)
#define GST_IN_Filtr_OLD1              ((uint8_T)9U)
#define GST_IN_Filtr_OLD2              ((uint8_T)10U)
#define GST_IN_Filtr_OLD3              ((uint8_T)11U)
#define GST_IN_Filtr_OLD4              ((uint8_T)12U)
#define GST_IN_Filtr_OLD5              ((uint8_T)13U)
#define GST_IN_Filtr_OLD6              ((uint8_T)14U)
#define GST_IN_NO_ACTIVE_CHILD         ((uint8_T)0U)
#define GST_IN_Napr1                   ((uint8_T)15U)
#define GST_IN_Napr4                   ((uint8_T)16U)
#define GST_IN_Napr5                   ((uint8_T)17U)
#define GST_IN_Napr6                   ((uint8_T)18U)
#define GST_IN_Napr7                   ((uint8_T)19U)
#define GST_IN_Napr8                   ((uint8_T)20U)
#define GST_IN_Napr9                   ((uint8_T)21U)
#define GST_IN_SAVEAdown               ((uint8_T)22U)
#define GST_IN_SAVECdown               ((uint8_T)23U)
#define GST_IN_SAVEDdown               ((uint8_T)24U)
#define GST_IN_SAVE_A                  ((uint8_T)25U)
#define GST_IN_SAVE_B                  ((uint8_T)26U)
#define GST_IN_SAVE_D                  ((uint8_T)27U)
#define GST_IN_SAVE_D1                 ((uint8_T)28U)
#define GST_IN_SAVE_D2                 ((uint8_T)3U)
#define GST_IN_SAVE_D3                 ((uint8_T)4U)
#define GST_IN_SAVE_D4                 ((uint8_T)5U)
#define GST_IN_SAVE_D5                 ((uint8_T)6U)
#define GST_IN_START_C                 ((uint8_T)29U)
#define GST_IN_Vhod                    ((uint8_T)7U)
#define GST_IN_cikl                    ((uint8_T)8U)

/* Named constants for Chart: '<Root>/Check_C_N' */
#define GST_IN_ERROR                   ((uint8_T)1U)
#define GST_IN_ERROR1                  ((uint8_T)2U)
#define GST_IN_ERROR2                  ((uint8_T)3U)
#define GST_IN_ERROR3                  ((uint8_T)4U)
#define GST_IN_STOYANKA                ((uint8_T)5U)
#define GST_IN_Time                    ((uint8_T)6U)
#define GST_IN_VHOD                    ((uint8_T)7U)
#define GST_IN_a2661                   ((uint8_T)8U)
#define GST_IN_a3359                   ((uint8_T)9U)
#define GST_IN_a4216                   ((uint8_T)10U)
#define GST_IN_a741                    ((uint8_T)11U)
#define GST_IN_a880                    ((uint8_T)12U)
#define GST_IN_inBspPWMDriveShort      ((uint8_T)13U)
#define GST_IN_inBspPWMRearShort       ((uint8_T)14U)
#define GST_IN_inBspStopLEDShort       ((uint8_T)15U)
#define GST_IN_inCalibrBad             ((uint8_T)16U)
#define GST_IN_time                    ((uint8_T)17U)
#define GST_IN_time1                   ((uint8_T)18U)
#define GST_IN_time2                   ((uint8_T)19U)

/* Named constants for Chart: '<Root>/Control_GST' */
#define GST_IN_BACK                    ((uint8_T)1U)
#define GST_IN_FRONT                   ((uint8_T)2U)
#define GST_IN_Filtr_OLD_a             ((uint8_T)1U)
#define GST_IN_NO                      ((uint8_T)1U)
#define GST_IN_Napr                    ((uint8_T)2U)
#define GST_IN_Napr1_b                 ((uint8_T)3U)
#define GST_IN_Vhod_g                  ((uint8_T)3U)
#define GST_IN_Vhod_gw                 ((uint8_T)1U)
#define GST_IN_Vihod                   ((uint8_T)2U)
#define GST_IN_Vihod1                  ((uint8_T)3U)
#define GST_IN_Vihod2                  ((uint8_T)4U)
#define GST_IN_Vihod3                  ((uint8_T)5U)
#define GST_IN_YES                     ((uint8_T)2U)

/* Named constants for Chart: '<Root>/Time' */
#define GST_IN_Time_2                  ((uint8_T)1U)
#define GST_IN_Vhod_k                  ((uint8_T)2U)
#define GST_IN_Vihod_n                 ((uint8_T)3U)

/* Block signals and states (default storage) */
DW_GST_T GST_DW;

/* External inputs (root inport signals with default storage) */
ExtU_GST_T GST_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_GST_T GST_Y;

/* Forward declaration for local functions */
static void GST_Filtr_OLD(void);
static void GST_Filtr_OLD2(void);
static void GST_Filtr_OLD3(void);
static void GST_Filtr_OLD6(void);
static void GST_SAVECdown(void);
static void GST_SAVE_B(void);
static void GST_SAVE_D1(void);
static void GST_exit_internal_cikl(void);
static void GST_cikl(void);
static void GST_Znachenie_zadania(const int32_T *DataTypeConversion3, const
  int32_T *DataTypeConversion4, const int32_T *DataTypeConversion6, const
  int32_T *DataTypeConversion5, const boolean_T *LogicalOperator, const
  boolean_T *Compare_a);
static void GST_Zadanie(const int32_T *DataTypeConversion3, const int32_T
  *DataTypeConversion4, const int32_T *DataTypeConversion6, const int32_T
  *DataTypeConversion5, const boolean_T *LogicalOperator, const boolean_T
  *Compare_a);
void mul_wide_s64(int64_T in0, int64_T in1, uint64_T *ptrOutBitsHi, uint64_T
                  *ptrOutBitsLo)
{
  uint64_T absIn0;
  uint64_T absIn1;
  uint64_T in0Hi;
  uint64_T in0Lo;
  uint64_T in1Hi;
  uint64_T productHiLo;
  uint64_T productLoHi;
  absIn0 = in0 < 0LL ? ~(uint64_T)in0 + 1ULL : (uint64_T)in0;
  absIn1 = in1 < 0LL ? ~(uint64_T)in1 + 1ULL : (uint64_T)in1;
  in0Hi = absIn0 >> 32ULL;
  in0Lo = absIn0 & 4294967295ULL;
  in1Hi = absIn1 >> 32ULL;
  absIn0 = absIn1 & 4294967295ULL;
  productHiLo = in0Hi * absIn0;
  productLoHi = in0Lo * in1Hi;
  absIn0 *= in0Lo;
  absIn1 = 0ULL;
  in0Lo = (productLoHi << /*MW:OvBitwiseOk*/ 32ULL) + /*MW:OvCarryOk*/ absIn0;
  if (in0Lo < absIn0) {
    absIn1 = 1ULL;
  }

  absIn0 = in0Lo;
  in0Lo += /*MW:OvCarryOk*/ productHiLo << /*MW:OvBitwiseOk*/ 32ULL;
  if (in0Lo < absIn0) {
    absIn1++;
  }

  absIn0 = (((productLoHi >> 32ULL) + (productHiLo >> 32ULL)) + in0Hi * in1Hi) +
    absIn1;
  if ((in0 != 0LL) && ((in1 != 0LL) && ((in0 > 0LL) != (in1 > 0LL)))) {
    absIn0 = ~absIn0;
    in0Lo = ~in0Lo;
    in0Lo++;
    if (in0Lo == 0ULL) {
      absIn0++;
    }
  }

  *ptrOutBitsHi = absIn0;
  *ptrOutBitsLo = in0Lo;
}

int64_T mul_s64_loSR(int64_T a, int64_T b, uint64_T aShift)
{
  uint64_T u64_chi;
  uint64_T u64_clo;
  mul_wide_s64(a, b, &u64_chi, &u64_clo);
  u64_clo = u64_chi << /*MW:OvBitwiseOk*/ (64ULL - aShift) | u64_clo >> aShift;
  return (int64_T)u64_clo;
}

int32_T div_nde_s32_floor(int32_T numerator, int32_T denominator)
{
  return (((numerator < 0) != (denominator < 0)) && (numerator % denominator !=
           0) ? -1 : 0) + numerator / denominator;
}

real_T rt_roundd_snf(real_T u)
{
  real_T y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }

  return y;
}

/* Function for Chart: '<Root>/CalibrationGstMcm' */
static void GST_Filtr_OLD(void)
{
  int64_T tmp;
  int64_T tmp_0;
  int32_T qY;

  /* Outport: '<Root>/outDbdSostCalibr' */
  GST_Y.outDbdSostCalibr = 6U;

  /* Inport: '<Root>/inExtJoystick' */
  /* During 'Filtr_OLD': '<S1>:20' */
  tmp_0 = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) * 10LL;
  tmp = tmp_0;
  if (tmp_0 > 2147483647LL) {
    tmp = 2147483647LL;
  } else if (tmp_0 < -2147483648LL) {
    tmp = -2147483648LL;
  }

  if (((int32_T)tmp >= 0) && (GST_DW.d_f < (int32_T)tmp - MAX_int32_T)) {
    qY = MAX_int32_T;
  } else if (((int32_T)tmp < 0) && (GST_DW.d_f > (int32_T)tmp - MIN_int32_T)) {
    qY = MIN_int32_T;
  } else {
    qY = (int32_T)tmp - GST_DW.d_f;
  }

  if (qY < 0) {
    if (qY <= MIN_int32_T) {
      qY = MAX_int32_T;
    } else {
      qY = -qY;
    }
  }

  if (qY >= 20) {
    /* Transition: '<S1>:13' */
    GST_DW.is_cikl = GST_IN_Napr1;
    GST_DW.temporalCounter_i1 = 0U;

    /* Entry 'Napr1': '<S1>:12' */
    if (tmp_0 > 2147483647LL) {
      tmp_0 = 2147483647LL;
    } else if (tmp_0 < -2147483648LL) {
      tmp_0 = -2147483648LL;
    }

    GST_DW.d_f = (int32_T)tmp_0;

    /* Outport: '<Root>/outDbdSostCalibr' */
    GST_Y.outDbdSostCalibr = 5U;
  } else {
    boolean_T out;
    if (GST_DW.temporalCounter_i1 >= 300U) {
      if (tmp_0 > 2147483647LL) {
        tmp_0 = 2147483647LL;
      } else if (tmp_0 < -2147483648LL) {
        tmp_0 = -2147483648LL;
      }

      if (((int32_T)tmp_0 >= 0) && (GST_DW.d_f < (int32_T)tmp_0 - MAX_int32_T))
      {
        qY = MAX_int32_T;
      } else if (((int32_T)tmp_0 < 0) && (GST_DW.d_f > (int32_T)tmp_0 -
                  MIN_int32_T)) {
        qY = MIN_int32_T;
      } else {
        qY = (int32_T)tmp_0 - GST_DW.d_f;
      }

      if (qY < 0) {
        if (qY <= MIN_int32_T) {
          qY = MAX_int32_T;
        } else {
          qY = -qY;
        }
      }

      /* Outport: '<Root>/outNetNeural' */
      out = ((qY < 20) && (!GST_Y.outNetNeural));
    } else {
      out = false;
    }

    if (out) {
      /* Transition: '<S1>:24' */
      GST_DW.is_cikl = GST_IN_SAVE_B;
      GST_DW.temporalCounter_i1 = 0U;

      /* Inport: '<Root>/inExtJoystick' */
      /* Entry 'SAVE_B': '<S1>:23' */
      GST_DW.B = GST_U.inExtJoystick;

      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 7U;
    }
  }
}

/* Function for Chart: '<Root>/CalibrationGstMcm' */
static void GST_Filtr_OLD2(void)
{
  int64_T tmp;
  int64_T tmp_1;
  int32_T tmp_0;

  /* Outport: '<Root>/outDbdSostCalibr' */
  GST_Y.outDbdSostCalibr = 14U;

  /* Inport: '<Root>/inExtJoystick' */
  /* During 'Filtr_OLD2': '<S1>:45' */
  tmp_1 = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) * 10LL;
  tmp = tmp_1;
  if (tmp_1 > 2147483647LL) {
    tmp = 2147483647LL;
  } else if (tmp_1 < -2147483648LL) {
    tmp = -2147483648LL;
  }

  if ((GST_DW.d_f >= 0) && ((int32_T)tmp < GST_DW.d_f - MAX_int32_T)) {
    tmp_0 = MAX_int32_T;
  } else if ((GST_DW.d_f < 0) && ((int32_T)tmp > GST_DW.d_f - MIN_int32_T)) {
    tmp_0 = MIN_int32_T;
  } else {
    tmp_0 = GST_DW.d_f - (int32_T)tmp;
  }

  if (tmp_0 >= 20) {
    /* Transition: '<S1>:47' */
    GST_DW.is_cikl = GST_IN_Napr5;
    GST_DW.temporalCounter_i1 = 0U;

    /* Entry 'Napr5': '<S1>:43' */
    if (tmp_1 > 2147483647LL) {
      tmp_1 = 2147483647LL;
    } else if (tmp_1 < -2147483648LL) {
      tmp_1 = -2147483648LL;
    }

    GST_DW.d_f = (int32_T)tmp_1;

    /* Outport: '<Root>/outDbdSostCalibr' */
    GST_Y.outDbdSostCalibr = 13U;
  } else {
    boolean_T out;
    if (GST_DW.temporalCounter_i1 >= 300U) {
      if (tmp_1 > 2147483647LL) {
        tmp_1 = 2147483647LL;
      } else if (tmp_1 < -2147483648LL) {
        tmp_1 = -2147483648LL;
      }

      if ((GST_DW.d_f >= 0) && ((int32_T)tmp_1 < GST_DW.d_f - MAX_int32_T)) {
        tmp_0 = MAX_int32_T;
      } else if ((GST_DW.d_f < 0) && ((int32_T)tmp_1 > GST_DW.d_f - MIN_int32_T))
      {
        tmp_0 = MIN_int32_T;
      } else {
        tmp_0 = GST_DW.d_f - (int32_T)tmp_1;
      }

      /* Outport: '<Root>/outNetNeural' */
      out = ((tmp_0 < 20) && (!GST_Y.outNetNeural));
    } else {
      out = false;
    }

    if (out) {
      /* Transition: '<S1>:52' */
      GST_DW.is_cikl = GST_IN_SAVE_D;
      GST_DW.temporalCounter_i1 = 0U;

      /* Inport: '<Root>/inExtJoystick' */
      /* Entry 'SAVE_D': '<S1>:51' */
      GST_DW.D = GST_U.inExtJoystick;

      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 15U;
    }
  }
}

/* Function for Chart: '<Root>/CalibrationGstMcm' */
static void GST_Filtr_OLD3(void)
{
  int64_T tmp;
  int64_T tmp_1;
  int32_T tmp_0;

  /* Outport: '<Root>/outDbdSostCalibr' */
  GST_Y.outDbdSostCalibr = 18U;

  /* Inport: '<Root>/inExtJoystick' */
  /* Outport: '<Root>/outNetNeural' */
  /* During 'Filtr_OLD3': '<S1>:57' */
  tmp_1 = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) * 10LL;
  tmp = tmp_1;
  if (tmp_1 > 2147483647LL) {
    tmp = 2147483647LL;
  } else if (tmp_1 < -2147483648LL) {
    tmp = -2147483648LL;
  }

  if (((int32_T)tmp >= 0) && (GST_DW.d_f < (int32_T)tmp - MAX_int32_T)) {
    tmp_0 = MAX_int32_T;
  } else if (((int32_T)tmp < 0) && (GST_DW.d_f > (int32_T)tmp - MIN_int32_T)) {
    tmp_0 = MIN_int32_T;
  } else {
    tmp_0 = (int32_T)tmp - GST_DW.d_f;
  }

  if (tmp_0 >= 20) {
    /* Transition: '<S1>:59' */
    GST_DW.is_cikl = GST_IN_Napr6;
    GST_DW.temporalCounter_i1 = 0U;

    /* Entry 'Napr6': '<S1>:55' */
    if (tmp_1 > 2147483647LL) {
      tmp_1 = 2147483647LL;
    } else if (tmp_1 < -2147483648LL) {
      tmp_1 = -2147483648LL;
    }

    GST_DW.d_f = (int32_T)tmp_1;

    /* Outport: '<Root>/outDbdSostCalibr' */
    GST_Y.outDbdSostCalibr = 17U;
  } else {
    boolean_T out;
    if (GST_Y.outNetNeural) {
      tmp = tmp_1;
      if (tmp_1 > 2147483647LL) {
        tmp = 2147483647LL;
      } else if (tmp_1 < -2147483648LL) {
        tmp = -2147483648LL;
      }

      out = ((int32_T)tmp < GST_DW.A);
    } else {
      out = false;
    }

    if (out) {
      /* Transition: '<S1>:65' */
      GST_DW.is_cikl = GST_IN_SAVE_D1;

      /* Inport: '<Root>/inExtJoystick' */
      /* Entry 'SAVE_D1': '<S1>:64' */
      GST_DW.C = GST_U.inExtJoystick;

      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 19U;
    } else {
      if (GST_Y.outNetNeural) {
        if (tmp_1 > 2147483647LL) {
          tmp_1 = 2147483647LL;
        } else if (tmp_1 < -2147483648LL) {
          tmp_1 = -2147483648LL;
        }

        out = ((int32_T)tmp_1 >= GST_DW.A);
      }

      if (out) {
        /* Transition: '<S1>:95' */
        GST_DW.is_cikl = GST_IN_NO_ACTIVE_CHILD;
        GST_DW.is_c1_GST = GST_IN_SAVE_D3;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        /* Entry 'SAVE_D3': '<S1>:68' */
        GST_Y.outNetCalibrateCmd = 0U;
        GST_DW.A = 0;
        GST_DW.B = 0;
        GST_DW.C = 0;
        GST_DW.D = 0;
        GST_DW.Q = 0;

        /* Outport: '<Root>/outNetTechError' */
        GST_Y.outNetTechError = 1U;
        GST_DW.CalibrOn = false;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 20U;
      }
    }
  }

  /* End of Outport: '<Root>/outNetNeural' */
}

/* Function for Chart: '<Root>/CalibrationGstMcm' */
static void GST_Filtr_OLD6(void)
{
  int64_T tmp;
  int64_T tmp_1;
  int32_T tmp_0;

  /* Inport: '<Root>/inExtJoystick' */
  /* Outport: '<Root>/outNetNeural' */
  /* During 'Filtr_OLD6': '<S1>:150' */
  tmp_1 = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) * 10LL;
  tmp = tmp_1;
  if (tmp_1 > 2147483647LL) {
    tmp = 2147483647LL;
  } else if (tmp_1 < -2147483648LL) {
    tmp = -2147483648LL;
  }

  if ((GST_DW.d_f >= 0) && ((int32_T)tmp < GST_DW.d_f - MAX_int32_T)) {
    tmp_0 = MAX_int32_T;
  } else if ((GST_DW.d_f < 0) && ((int32_T)tmp > GST_DW.d_f - MIN_int32_T)) {
    tmp_0 = MIN_int32_T;
  } else {
    tmp_0 = GST_DW.d_f - (int32_T)tmp;
  }

  if (tmp_0 >= 20) {
    /* Transition: '<S1>:161' */
    GST_DW.is_cikl = GST_IN_Napr9;
    GST_DW.temporalCounter_i1 = 0U;

    /* Entry 'Napr9': '<S1>:148' */
    if (tmp_1 > 2147483647LL) {
      tmp_1 = 2147483647LL;
    } else if (tmp_1 < -2147483648LL) {
      tmp_1 = -2147483648LL;
    }

    GST_DW.d_f = (int32_T)tmp_1;
  } else {
    boolean_T out;
    if (GST_Y.outNetNeural) {
      tmp = tmp_1;
      if (tmp_1 > 2147483647LL) {
        tmp = 2147483647LL;
      } else if (tmp_1 < -2147483648LL) {
        tmp = -2147483648LL;
      }

      out = ((int32_T)tmp > GST_DW.A);
    } else {
      out = false;
    }

    if (out) {
      /* Transition: '<S1>:151' */
      GST_DW.is_cikl = GST_IN_SAVECdown;

      /* Inport: '<Root>/inExtJoystick' */
      /* Entry 'SAVECdown': '<S1>:149' */
      GST_DW.C = GST_U.inExtJoystick;
    } else {
      if (GST_Y.outNetNeural) {
        if (tmp_1 > 2147483647LL) {
          tmp_1 = 2147483647LL;
        } else if (tmp_1 < -2147483648LL) {
          tmp_1 = -2147483648LL;
        }

        out = ((int32_T)tmp_1 <= GST_DW.A);
      }

      if (out) {
        /* Transition: '<S1>:166' */
        GST_DW.is_cikl = GST_IN_NO_ACTIVE_CHILD;
        GST_DW.is_c1_GST = GST_IN_SAVE_D5;
        GST_DW.temporalCounter_i1 = 0U;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        /* Entry 'SAVE_D5': '<S1>:170' */
        GST_Y.outNetCalibrateCmd = 0U;
        GST_DW.A = 0;
        GST_DW.B = 0;
        GST_DW.C = 0;
        GST_DW.D = 0;
        GST_DW.Q = 0;

        /* Outport: '<Root>/outNetTechError' */
        GST_Y.outNetTechError = 1U;
        GST_DW.CalibrOn = false;
      }
    }
  }

  /* End of Outport: '<Root>/outNetNeural' */
}

/* Function for Chart: '<Root>/CalibrationGstMcm' */
static void GST_SAVECdown(void)
{
  int32_T qY;
  int32_T tmp;

  /* During 'SAVECdown': '<S1>:149' */
  if ((GST_DW.A >= 0) && (GST_DW.B < GST_DW.A - MAX_int32_T)) {
    qY = MAX_int32_T;
  } else if ((GST_DW.A < 0) && (GST_DW.B > GST_DW.A - MIN_int32_T)) {
    qY = MIN_int32_T;
  } else {
    qY = GST_DW.A - GST_DW.B;
  }

  if ((GST_DW.D >= 0) && (GST_DW.C < GST_DW.D - MAX_int32_T)) {
    tmp = MAX_int32_T;
  } else if ((GST_DW.D < 0) && (GST_DW.C > GST_DW.D - MIN_int32_T)) {
    tmp = MIN_int32_T;
  } else {
    tmp = GST_DW.D - GST_DW.C;
  }

  /* Outport: '<Root>/outNetNeural' incorporates:
   *  Outport: '<Root>/outMemdDOWN'
   *  Outport: '<Root>/outMemdUP'
   *  Outport: '<Root>/outNetCalibrateCmd'
   *  Outport: '<Root>/outNetTechError'
   */
  if ((qY <= 800) || (tmp <= 400) || (GST_DW.D >= 4700) || (GST_DW.B <= 300) ||
      (!GST_Y.outNetNeural)) {
    /* Transition: '<S1>:167' */
    GST_DW.is_cikl = GST_IN_NO_ACTIVE_CHILD;
    GST_DW.is_c1_GST = GST_IN_SAVE_D5;
    GST_DW.temporalCounter_i1 = 0U;

    /* Entry 'SAVE_D5': '<S1>:170' */
    GST_Y.outNetCalibrateCmd = 0U;
    GST_DW.A = 0;
    GST_DW.B = 0;
    GST_DW.C = 0;
    GST_DW.D = 0;
    GST_DW.Q = 0;
    GST_Y.outNetTechError = 1U;
    GST_DW.CalibrOn = false;
  } else {
    if ((GST_DW.A >= 0) && (GST_DW.B < GST_DW.A - MAX_int32_T)) {
      qY = MAX_int32_T;
    } else if ((GST_DW.A < 0) && (GST_DW.B > GST_DW.A - MIN_int32_T)) {
      qY = MIN_int32_T;
    } else {
      qY = GST_DW.A - GST_DW.B;
    }

    if ((GST_DW.D >= 0) && (GST_DW.C < GST_DW.D - MAX_int32_T)) {
      tmp = MAX_int32_T;
    } else if ((GST_DW.D < 0) && (GST_DW.C > GST_DW.D - MIN_int32_T)) {
      tmp = MIN_int32_T;
    } else {
      tmp = GST_DW.D - GST_DW.C;
    }

    if ((qY > 800) && (tmp > 400) && GST_Y.outNetNeural) {
      /* Transition: '<S1>:175' */
      GST_DW.is_cikl = GST_IN_NO_ACTIVE_CHILD;
      GST_DW.is_c1_GST = GST_IN_SAVE_D4;
      GST_DW.temporalCounter_i1 = 0U;

      /* Entry 'SAVE_D4': '<S1>:169' */
      GST_Y.outNetCalibrateCmd = 4U;
      if ((GST_DW.A >= 0) && (GST_DW.Dd < GST_DW.A - MAX_int32_T)) {
        qY = MAX_int32_T;
      } else if ((GST_DW.A < 0) && (GST_DW.Dd > GST_DW.A - MIN_int32_T)) {
        qY = MIN_int32_T;
      } else {
        qY = GST_DW.A - GST_DW.Dd;
      }

      if (qY < 0) {
        if (qY <= MIN_int32_T) {
          GST_Y.outMemdUP = MAX_int32_T;
        } else {
          GST_Y.outMemdUP = -qY;
        }
      } else {
        GST_Y.outMemdUP = qY;
      }

      if ((GST_DW.C >= 0) && (GST_DW.Dr < GST_DW.C - MAX_int32_T)) {
        qY = MAX_int32_T;
      } else if ((GST_DW.C < 0) && (GST_DW.Dr > GST_DW.C - MIN_int32_T)) {
        qY = MIN_int32_T;
      } else {
        qY = GST_DW.C - GST_DW.Dr;
      }

      if (qY < 0) {
        if (qY <= MIN_int32_T) {
          GST_Y.outMemdDOWN = MAX_int32_T;
        } else {
          GST_Y.outMemdDOWN = -qY;
        }
      } else {
        GST_Y.outMemdDOWN = qY;
      }

      GST_DW.CalibrOn = false;
    }
  }

  /* End of Outport: '<Root>/outNetNeural' */
}

/* Function for Chart: '<Root>/CalibrationGstMcm' */
static void GST_SAVE_B(void)
{
  int32_T tmp;

  /* Outport: '<Root>/outDbdSostCalibr' */
  GST_Y.outDbdSostCalibr = 7U;

  /* During 'SAVE_B': '<S1>:23' */
  if ((GST_DW.Q >= 0) && (GST_DW.B < GST_DW.Q - MAX_int32_T)) {
    tmp = MAX_int32_T;
  } else if ((GST_DW.Q < 0) && (GST_DW.B > GST_DW.Q - MIN_int32_T)) {
    tmp = MIN_int32_T;
  } else {
    tmp = GST_DW.Q - GST_DW.B;
  }

  if ((GST_DW.temporalCounter_i1 >= 100U) && (tmp > 0)) {
    /* Transition: '<S1>:158' */
    GST_DW.is_cikl = GST_IN_ACdown;

    /* Entry 'ACdown': '<S1>:145' */
    GST_DW.A = 0;
    GST_DW.d_f = 0;

    /* Outport: '<Root>/outNetCalibrateCmd' */
    GST_Y.outNetCalibrateCmd = 2U;
  } else {
    if ((GST_DW.B >= 0) && (GST_DW.Q < GST_DW.B - MAX_int32_T)) {
      tmp = MAX_int32_T;
    } else if ((GST_DW.B < 0) && (GST_DW.Q > GST_DW.B - MIN_int32_T)) {
      tmp = MIN_int32_T;
    } else {
      tmp = GST_DW.B - GST_DW.Q;
    }

    if ((GST_DW.temporalCounter_i1 >= 100U) && (tmp > 0)) {
      /* Transition: '<S1>:26' */
      GST_DW.is_cikl = GST_IN_A_C;

      /* Entry 'A_C': '<S1>:25' */
      GST_DW.A = 0;
      GST_DW.d_f = 0;

      /* Outport: '<Root>/outNetCalibrateCmd' */
      GST_Y.outNetCalibrateCmd = 2U;

      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 8U;
    }
  }
}

/* Function for Chart: '<Root>/CalibrationGstMcm' */
static void GST_SAVE_D1(void)
{
  int32_T qY;
  int32_T tmp;

  /* Outport: '<Root>/outDbdSostCalibr' */
  GST_Y.outDbdSostCalibr = 19U;

  /* During 'SAVE_D1': '<S1>:64' */
  if ((GST_DW.B >= 0) && (GST_DW.A < GST_DW.B - MAX_int32_T)) {
    qY = MAX_int32_T;
  } else if ((GST_DW.B < 0) && (GST_DW.A > GST_DW.B - MIN_int32_T)) {
    qY = MIN_int32_T;
  } else {
    qY = GST_DW.B - GST_DW.A;
  }

  if ((GST_DW.C >= 0) && (GST_DW.D < GST_DW.C - MAX_int32_T)) {
    tmp = MAX_int32_T;
  } else if ((GST_DW.C < 0) && (GST_DW.D > GST_DW.C - MIN_int32_T)) {
    tmp = MIN_int32_T;
  } else {
    tmp = GST_DW.C - GST_DW.D;
  }

  /* Outport: '<Root>/outNetNeural' incorporates:
   *  Outport: '<Root>/outDbdSostCalibr'
   *  Outport: '<Root>/outMemdDOWN'
   *  Outport: '<Root>/outMemdUP'
   *  Outport: '<Root>/outNetCalibrateCmd'
   *  Outport: '<Root>/outNetTechError'
   */
  if ((qY > 800) && (tmp > 400) && GST_Y.outNetNeural) {
    /* Transition: '<S1>:67' */
    GST_DW.is_cikl = GST_IN_NO_ACTIVE_CHILD;
    GST_DW.is_c1_GST = GST_IN_SAVE_D2;
    GST_DW.temporalCounter_i1 = 0U;

    /* Entry 'SAVE_D2': '<S1>:66' */
    GST_Y.outNetCalibrateCmd = 4U;
    GST_DW.CalibrOn = false;
    if ((GST_DW.Dd >= 0) && (GST_DW.A < GST_DW.Dd - MAX_int32_T)) {
      qY = MAX_int32_T;
    } else if ((GST_DW.Dd < 0) && (GST_DW.A > GST_DW.Dd - MIN_int32_T)) {
      qY = MIN_int32_T;
    } else {
      qY = GST_DW.Dd - GST_DW.A;
    }

    if (qY < 0) {
      if (qY <= MIN_int32_T) {
        GST_Y.outMemdUP = MAX_int32_T;
      } else {
        GST_Y.outMemdUP = -qY;
      }
    } else {
      GST_Y.outMemdUP = qY;
    }

    if ((GST_DW.Dr >= 0) && (GST_DW.C < GST_DW.Dr - MAX_int32_T)) {
      qY = MAX_int32_T;
    } else if ((GST_DW.Dr < 0) && (GST_DW.C > GST_DW.Dr - MIN_int32_T)) {
      qY = MIN_int32_T;
    } else {
      qY = GST_DW.Dr - GST_DW.C;
    }

    if (qY < 0) {
      if (qY <= MIN_int32_T) {
        GST_Y.outMemdDOWN = MAX_int32_T;
      } else {
        GST_Y.outMemdDOWN = -qY;
      }
    } else {
      GST_Y.outMemdDOWN = qY;
    }

    GST_Y.outDbdSostCalibr = 21U;
  } else {
    if ((GST_DW.B >= 0) && (GST_DW.A < GST_DW.B - MAX_int32_T)) {
      qY = MAX_int32_T;
    } else if ((GST_DW.B < 0) && (GST_DW.A > GST_DW.B - MIN_int32_T)) {
      qY = MIN_int32_T;
    } else {
      qY = GST_DW.B - GST_DW.A;
    }

    if ((GST_DW.C >= 0) && (GST_DW.D < GST_DW.C - MAX_int32_T)) {
      tmp = MAX_int32_T;
    } else if ((GST_DW.C < 0) && (GST_DW.D > GST_DW.C - MIN_int32_T)) {
      tmp = MIN_int32_T;
    } else {
      tmp = GST_DW.C - GST_DW.D;
    }

    if ((qY <= 800) || (tmp <= 400) || (GST_DW.B >= 4700) || (GST_DW.D <= 300) ||
        (!GST_Y.outNetNeural)) {
      /* Transition: '<S1>:69' */
      GST_DW.is_cikl = GST_IN_NO_ACTIVE_CHILD;
      GST_DW.is_c1_GST = GST_IN_SAVE_D3;

      /* Entry 'SAVE_D3': '<S1>:68' */
      GST_Y.outNetCalibrateCmd = 0U;
      GST_DW.A = 0;
      GST_DW.B = 0;
      GST_DW.C = 0;
      GST_DW.D = 0;
      GST_DW.Q = 0;
      GST_Y.outNetTechError = 1U;
      GST_DW.CalibrOn = false;
      GST_Y.outDbdSostCalibr = 20U;
    }
  }

  /* End of Outport: '<Root>/outNetNeural' */
}

/* Function for Chart: '<Root>/CalibrationGstMcm' */
static void GST_exit_internal_cikl(void)
{
  /* Exit Internal 'cikl': '<S1>:91' */
  GST_DW.is_cikl = GST_IN_NO_ACTIVE_CHILD;
}

/* Function for Chart: '<Root>/CalibrationGstMcm' */
static void GST_cikl(void)
{
  /* Inport: '<Root>/inNetCalibrateStop' */
  /* During 'cikl': '<S1>:91' */
  if (GST_U.inNetCalibrateStop) {
    /* Transition: '<S1>:92' */
    GST_exit_internal_cikl();
    GST_DW.is_c1_GST = GST_IN_Vhod;

    /* Outport: '<Root>/outNetTechError' */
    /* Entry 'Vhod': '<S1>:1' */
    GST_Y.outNetTechError = 0U;
    GST_DW.CalibrOn = false;

    /* Outport: '<Root>/outDbdSostCalibr' */
    GST_Y.outDbdSostCalibr = 0U;

    /* Outport: '<Root>/outNetCalibrateCmd' */
    GST_Y.outNetCalibrateCmd = 5U;
  } else {
    switch (GST_DW.is_cikl) {
     case GST_IN_ACdown:
      {
        int64_T tmp;
        int64_T tmp_1;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 2U;

        /* Inport: '<Root>/inExtJoystick' */
        /* During 'ACdown': '<S1>:145' */
        tmp_1 = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) *
          10LL;
        tmp = tmp_1;
        if (tmp_1 > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp_1 < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if ((int32_T)tmp > GST_DW.B) {
          /* Transition: '<S1>:162' */
          GST_DW.is_cikl = GST_IN_Napr7;
          GST_DW.temporalCounter_i1 = 0U;

          /* Entry 'Napr7': '<S1>:146' */
          if (tmp_1 > 2147483647LL) {
            tmp_1 = 2147483647LL;
          } else if (tmp_1 < -2147483648LL) {
            tmp_1 = -2147483648LL;
          }

          GST_DW.d_f = (int32_T)tmp_1;
        }
      }
      break;

     case GST_IN_A_C:
      {
        int64_T tmp;
        int64_T tmp_1;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 2U;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 8U;

        /* Inport: '<Root>/inExtJoystick' */
        /* During 'A_C': '<S1>:25' */
        tmp = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) * 10LL;
        tmp_1 = tmp;
        if (tmp > 2147483647LL) {
          tmp_1 = 2147483647LL;
        } else if (tmp < -2147483648LL) {
          tmp_1 = -2147483648LL;
        }

        if ((int32_T)tmp_1 < GST_DW.B) {
          /* Transition: '<S1>:29' */
          GST_DW.is_cikl = GST_IN_Napr4;
          GST_DW.temporalCounter_i1 = 0U;

          /* Entry 'Napr4': '<S1>:27' */
          tmp_1 = tmp;
          if (tmp > 2147483647LL) {
            tmp_1 = 2147483647LL;
          } else if (tmp < -2147483648LL) {
            tmp_1 = -2147483648LL;
          }

          GST_DW.d_f = (int32_T)tmp_1;

          /* Outport: '<Root>/outDbdSostCalibr' */
          GST_Y.outDbdSostCalibr = 9U;
        }
      }
      break;

     case GST_IN_B_C:
      {
        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 1U;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 4U;

        /* Inport: '<Root>/inExtJoystick' incorporates:
         *  Outport: '<Root>/outDbdSostCalibr'
         *  Outport: '<Root>/outNetNeural'
         */
        /* During 'B_C': '<S1>:7' */
        if ((GST_U.inExtJoystick > GST_DW.A) && (!GST_Y.outNetNeural)) {
          int64_T tmp_1;

          /* Transition: '<S1>:14' */
          GST_DW.Dd = GST_U.inExtJoystick;
          GST_DW.is_cikl = GST_IN_Napr1;
          GST_DW.temporalCounter_i1 = 0U;

          /* Entry 'Napr1': '<S1>:12' */
          tmp_1 = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) *
            10LL;
          if (tmp_1 > 2147483647LL) {
            tmp_1 = 2147483647LL;
          } else if (tmp_1 < -2147483648LL) {
            tmp_1 = -2147483648LL;
          }

          GST_DW.d_f = (int32_T)tmp_1;
          GST_Y.outDbdSostCalibr = 5U;
        }
      }
      break;

     case GST_IN_CCdown:
      {
        int64_T tmp;
        int64_T tmp_1;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 2U;

        /* Inport: '<Root>/inExtJoystick' */
        /* During 'CCdown': '<S1>:142' */
        tmp_1 = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) *
          10LL;
        tmp = tmp_1;
        if (tmp_1 > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp_1 < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if ((int32_T)tmp < GST_DW.D) {
          /* Transition: '<S1>:152' */
          GST_DW.is_cikl = GST_IN_Napr9;
          GST_DW.temporalCounter_i1 = 0U;

          /* Entry 'Napr9': '<S1>:148' */
          if (tmp_1 > 2147483647LL) {
            tmp_1 = 2147483647LL;
          } else if (tmp_1 < -2147483648LL) {
            tmp_1 = -2147483648LL;
          }

          GST_DW.d_f = (int32_T)tmp_1;
        }
      }
      break;

     case GST_IN_C_C:
      {
        int64_T tmp;
        int64_T tmp_1;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 2U;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 16U;

        /* Inport: '<Root>/inExtJoystick' */
        /* During 'C_C': '<S1>:53' */
        tmp = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) * 10LL;
        tmp_1 = tmp;
        if (tmp > 2147483647LL) {
          tmp_1 = 2147483647LL;
        } else if (tmp < -2147483648LL) {
          tmp_1 = -2147483648LL;
        }

        if ((int32_T)tmp_1 > GST_DW.D) {
          /* Transition: '<S1>:56' */
          GST_DW.is_cikl = GST_IN_Napr6;
          GST_DW.temporalCounter_i1 = 0U;

          /* Entry 'Napr6': '<S1>:55' */
          tmp_1 = tmp;
          if (tmp > 2147483647LL) {
            tmp_1 = 2147483647LL;
          } else if (tmp < -2147483648LL) {
            tmp_1 = -2147483648LL;
          }

          GST_DW.d_f = (int32_T)tmp_1;

          /* Outport: '<Root>/outDbdSostCalibr' */
          GST_Y.outDbdSostCalibr = 17U;
        }
      }
      break;

     case GST_IN_DCdown:
      {
        int64_T tmp;
        int64_T tmp_1;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 3U;

        /* Inport: '<Root>/inExtJoystick' */
        /* During 'DCdown': '<S1>:141' */
        tmp_1 = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) *
          10LL;
        tmp = tmp_1;
        if (tmp_1 > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp_1 < -2147483648LL) {
          tmp = -2147483648LL;
        }

        /* Outport: '<Root>/outNetNeural' incorporates:
         *  Inport: '<Root>/inExtJoystick'
         */
        if (((int32_T)tmp > GST_DW.A) && (!GST_Y.outNetNeural)) {
          /* Transition: '<S1>:164' */
          GST_DW.Dr = GST_U.inExtJoystick;
          GST_DW.is_cikl = GST_IN_Napr8;
          GST_DW.temporalCounter_i1 = 0U;

          /* Entry 'Napr8': '<S1>:139' */
          if (tmp_1 > 2147483647LL) {
            tmp_1 = 2147483647LL;
          } else if (tmp_1 < -2147483648LL) {
            tmp_1 = -2147483648LL;
          }

          GST_DW.d_f = (int32_T)tmp_1;
        }
      }
      break;

     case GST_IN_D_C:
      {
        int64_T tmp;
        int64_T tmp_1;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 3U;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 12U;

        /* Inport: '<Root>/inExtJoystick' */
        /* During 'D_C': '<S1>:41' */
        tmp = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) * 10LL;
        tmp_1 = tmp;
        if (tmp > 2147483647LL) {
          tmp_1 = 2147483647LL;
        } else if (tmp < -2147483648LL) {
          tmp_1 = -2147483648LL;
        }

        /* Outport: '<Root>/outNetNeural' incorporates:
         *  Inport: '<Root>/inExtJoystick'
         *  Outport: '<Root>/outDbdSostCalibr'
         */
        if (((int32_T)tmp_1 < GST_DW.A) && (!GST_Y.outNetNeural)) {
          /* Transition: '<S1>:44' */
          GST_DW.Dr = GST_U.inExtJoystick;
          GST_DW.is_cikl = GST_IN_Napr5;
          GST_DW.temporalCounter_i1 = 0U;

          /* Entry 'Napr5': '<S1>:43' */
          tmp_1 = tmp;
          if (tmp > 2147483647LL) {
            tmp_1 = 2147483647LL;
          } else if (tmp < -2147483648LL) {
            tmp_1 = -2147483648LL;
          }

          GST_DW.d_f = (int32_T)tmp_1;
          GST_Y.outDbdSostCalibr = 13U;
        }
      }
      break;

     case GST_IN_Filtr_OLD:
      GST_Filtr_OLD();
      break;

     case GST_IN_Filtr_OLD1:
      {
        int64_T tmp;
        int64_T tmp_1;
        int32_T tmp_0;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 10U;

        /* Inport: '<Root>/inExtJoystick' */
        /* Outport: '<Root>/outNetNeural' */
        /* During 'Filtr_OLD1': '<S1>:31' */
        tmp_1 = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) *
          10LL;
        tmp = tmp_1;
        if (tmp_1 > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp_1 < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if ((GST_DW.d_f >= 0) && ((int32_T)tmp < GST_DW.d_f - MAX_int32_T)) {
          tmp_0 = MAX_int32_T;
        } else if ((GST_DW.d_f < 0) && ((int32_T)tmp > GST_DW.d_f - MIN_int32_T))
        {
          tmp_0 = MIN_int32_T;
        } else {
          tmp_0 = GST_DW.d_f - (int32_T)tmp;
        }

        if (tmp_0 >= 20) {
          /* Transition: '<S1>:33' */
          GST_DW.is_cikl = GST_IN_Napr4;
          GST_DW.temporalCounter_i1 = 0U;

          /* Entry 'Napr4': '<S1>:27' */
          if (tmp_1 > 2147483647LL) {
            tmp_1 = 2147483647LL;
          } else if (tmp_1 < -2147483648LL) {
            tmp_1 = -2147483648LL;
          }

          GST_DW.d_f = (int32_T)tmp_1;

          /* Outport: '<Root>/outDbdSostCalibr' */
          GST_Y.outDbdSostCalibr = 9U;
        } else if (GST_Y.outNetNeural) {
          /* Transition: '<S1>:40' */
          GST_DW.is_cikl = GST_IN_SAVE_A;
          GST_DW.temporalCounter_i1 = 0U;

          /* Inport: '<Root>/inExtJoystick' */
          /* Entry 'SAVE_A': '<S1>:38' */
          GST_DW.A = GST_U.inExtJoystick;

          /* Outport: '<Root>/outDbdSostCalibr' */
          GST_Y.outDbdSostCalibr = 11U;
        }
      }
      break;

     case GST_IN_Filtr_OLD2:
      GST_Filtr_OLD2();
      break;

     case GST_IN_Filtr_OLD3:
      GST_Filtr_OLD3();
      break;

     case GST_IN_Filtr_OLD4:
      {
        int64_T tmp;
        int64_T tmp_1;
        int32_T tmp_0;

        /* Inport: '<Root>/inExtJoystick' */
        /* Outport: '<Root>/outNetNeural' */
        /* During 'Filtr_OLD4': '<S1>:144' */
        tmp_1 = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) *
          10LL;
        tmp = tmp_1;
        if (tmp_1 > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp_1 < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if (((int32_T)tmp >= 0) && (GST_DW.d_f < (int32_T)tmp - MAX_int32_T)) {
          tmp_0 = MAX_int32_T;
        } else if (((int32_T)tmp < 0) && (GST_DW.d_f > (int32_T)tmp -
                    MIN_int32_T)) {
          tmp_0 = MIN_int32_T;
        } else {
          tmp_0 = (int32_T)tmp - GST_DW.d_f;
        }

        if (tmp_0 >= 20) {
          /* Transition: '<S1>:160' */
          GST_DW.is_cikl = GST_IN_Napr7;
          GST_DW.temporalCounter_i1 = 0U;

          /* Entry 'Napr7': '<S1>:146' */
          if (tmp_1 > 2147483647LL) {
            tmp_1 = 2147483647LL;
          } else if (tmp_1 < -2147483648LL) {
            tmp_1 = -2147483648LL;
          }

          GST_DW.d_f = (int32_T)tmp_1;
        } else if (GST_Y.outNetNeural) {
          /* Transition: '<S1>:154' */
          GST_DW.is_cikl = GST_IN_SAVEAdown;
          GST_DW.temporalCounter_i1 = 0U;

          /* Inport: '<Root>/inExtJoystick' */
          /* Entry 'SAVEAdown': '<S1>:143' */
          GST_DW.A = GST_U.inExtJoystick;
        }
      }
      break;

     case GST_IN_Filtr_OLD5:
      {
        int64_T tmp;
        int64_T tmp_1;
        int32_T tmp_0;

        /* Inport: '<Root>/inExtJoystick' */
        /* During 'Filtr_OLD5': '<S1>:140' */
        tmp_1 = (int32_T)rt_roundd_snf((real_T)GST_U.inExtJoystick / 10.0) *
          10LL;
        tmp = tmp_1;
        if (tmp_1 > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp_1 < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if (((int32_T)tmp >= 0) && (GST_DW.d_f < (int32_T)tmp - MAX_int32_T)) {
          tmp_0 = MAX_int32_T;
        } else if (((int32_T)tmp < 0) && (GST_DW.d_f > (int32_T)tmp -
                    MIN_int32_T)) {
          tmp_0 = MIN_int32_T;
        } else {
          tmp_0 = (int32_T)tmp - GST_DW.d_f;
        }

        if (tmp_0 >= 20) {
          /* Transition: '<S1>:163' */
          GST_DW.is_cikl = GST_IN_Napr8;
          GST_DW.temporalCounter_i1 = 0U;

          /* Entry 'Napr8': '<S1>:139' */
          if (tmp_1 > 2147483647LL) {
            tmp_1 = 2147483647LL;
          } else if (tmp_1 < -2147483648LL) {
            tmp_1 = -2147483648LL;
          }

          GST_DW.d_f = (int32_T)tmp_1;
        } else {
          boolean_T d_out;
          if (GST_DW.temporalCounter_i1 >= 300U) {
            if (tmp_1 > 2147483647LL) {
              tmp_1 = 2147483647LL;
            } else if (tmp_1 < -2147483648LL) {
              tmp_1 = -2147483648LL;
            }

            if (((int32_T)tmp_1 >= 0) && (GST_DW.d_f < (int32_T)tmp_1 -
                 MAX_int32_T)) {
              tmp_0 = MAX_int32_T;
            } else if (((int32_T)tmp_1 < 0) && (GST_DW.d_f > (int32_T)tmp_1 -
                        MIN_int32_T)) {
              tmp_0 = MIN_int32_T;
            } else {
              tmp_0 = (int32_T)tmp_1 - GST_DW.d_f;
            }

            /* Outport: '<Root>/outNetNeural' */
            d_out = ((tmp_0 < 20) && (!GST_Y.outNetNeural));
          } else {
            d_out = false;
          }

          if (d_out) {
            /* Transition: '<S1>:156' */
            GST_DW.is_cikl = GST_IN_SAVEDdown;
            GST_DW.temporalCounter_i1 = 0U;

            /* Inport: '<Root>/inExtJoystick' */
            /* Entry 'SAVEDdown': '<S1>:147' */
            GST_DW.D = GST_U.inExtJoystick;
          }
        }
      }
      break;

     case GST_IN_Filtr_OLD6:
      GST_Filtr_OLD6();
      break;

     case GST_IN_Napr1:
      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 5U;

      /* During 'Napr1': '<S1>:12' */
      if (GST_DW.temporalCounter_i1 >= 3U) {
        /* Transition: '<S1>:19' */
        GST_DW.is_cikl = GST_IN_Filtr_OLD;
        GST_DW.temporalCounter_i1 = 0U;

        /* Outport: '<Root>/outDbdSostCalibr' */
        /* Entry 'Filtr_OLD': '<S1>:20' */
        GST_Y.outDbdSostCalibr = 6U;
      }
      break;

     case GST_IN_Napr4:
      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 9U;

      /* During 'Napr4': '<S1>:27' */
      if (GST_DW.temporalCounter_i1 >= 3U) {
        /* Transition: '<S1>:32' */
        GST_DW.is_cikl = GST_IN_Filtr_OLD1;

        /* Outport: '<Root>/outDbdSostCalibr' */
        /* Entry 'Filtr_OLD1': '<S1>:31' */
        GST_Y.outDbdSostCalibr = 10U;
      }
      break;

     case GST_IN_Napr5:
      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 13U;

      /* During 'Napr5': '<S1>:43' */
      if (GST_DW.temporalCounter_i1 >= 3U) {
        /* Transition: '<S1>:46' */
        GST_DW.is_cikl = GST_IN_Filtr_OLD2;
        GST_DW.temporalCounter_i1 = 0U;

        /* Outport: '<Root>/outDbdSostCalibr' */
        /* Entry 'Filtr_OLD2': '<S1>:45' */
        GST_Y.outDbdSostCalibr = 14U;
      }
      break;

     case GST_IN_Napr6:
      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 17U;

      /* During 'Napr6': '<S1>:55' */
      if (GST_DW.temporalCounter_i1 >= 3U) {
        /* Transition: '<S1>:58' */
        GST_DW.is_cikl = GST_IN_Filtr_OLD3;

        /* Outport: '<Root>/outDbdSostCalibr' */
        /* Entry 'Filtr_OLD3': '<S1>:57' */
        GST_Y.outDbdSostCalibr = 18U;
      }
      break;

     case GST_IN_Napr7:
      /* During 'Napr7': '<S1>:146' */
      if (GST_DW.temporalCounter_i1 >= 3U) {
        /* Transition: '<S1>:155' */
        GST_DW.is_cikl = GST_IN_Filtr_OLD4;

        /* Entry 'Filtr_OLD4': '<S1>:144' */
      }
      break;

     case GST_IN_Napr8:
      /* During 'Napr8': '<S1>:139' */
      if (GST_DW.temporalCounter_i1 >= 3U) {
        /* Transition: '<S1>:157' */
        GST_DW.is_cikl = GST_IN_Filtr_OLD5;
        GST_DW.temporalCounter_i1 = 0U;

        /* Entry 'Filtr_OLD5': '<S1>:140' */
      }
      break;

     case GST_IN_Napr9:
      /* During 'Napr9': '<S1>:148' */
      if (GST_DW.temporalCounter_i1 >= 3U) {
        /* Transition: '<S1>:165' */
        GST_DW.is_cikl = GST_IN_Filtr_OLD6;

        /* Entry 'Filtr_OLD6': '<S1>:150' */
      }
      break;

     case GST_IN_SAVEAdown:
      /* During 'SAVEAdown': '<S1>:143' */
      if (GST_DW.temporalCounter_i1 >= 100U) {
        /* Transition: '<S1>:153' */
        GST_DW.is_cikl = GST_IN_DCdown;

        /* Entry 'DCdown': '<S1>:141' */
        GST_DW.D = 0;
        GST_DW.d_f = 0;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 3U;
      }
      break;

     case GST_IN_SAVECdown:
      GST_SAVECdown();
      break;

     case GST_IN_SAVEDdown:
      /* During 'SAVEDdown': '<S1>:147' */
      if (GST_DW.temporalCounter_i1 >= 100U) {
        /* Transition: '<S1>:159' */
        GST_DW.is_cikl = GST_IN_CCdown;

        /* Entry 'CCdown': '<S1>:142' */
        GST_DW.C = 0;
        GST_DW.d_f = 0;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 2U;
      }
      break;

     case GST_IN_SAVE_A:
      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 11U;

      /* During 'SAVE_A': '<S1>:38' */
      if (GST_DW.temporalCounter_i1 >= 100U) {
        /* Transition: '<S1>:42' */
        GST_DW.is_cikl = GST_IN_D_C;

        /* Entry 'D_C': '<S1>:41' */
        GST_DW.D = 0;
        GST_DW.d_f = 0;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 3U;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 12U;
      }
      break;

     case GST_IN_SAVE_B:
      GST_SAVE_B();
      break;

     case GST_IN_SAVE_D:
      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 15U;

      /* During 'SAVE_D': '<S1>:51' */
      if (GST_DW.temporalCounter_i1 >= 100U) {
        /* Transition: '<S1>:54' */
        GST_DW.is_cikl = GST_IN_C_C;

        /* Entry 'C_C': '<S1>:53' */
        GST_DW.C = 0;
        GST_DW.d_f = 0;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 2U;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 16U;
      }
      break;

     case GST_IN_SAVE_D1:
      GST_SAVE_D1();
      break;

     default:
      GST_DW.CalibrOn = true;

      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 3U;

      /* Outport: '<Root>/outNetCalibrateCmd' */
      GST_Y.outNetCalibrateCmd = 1U;

      /* Outport: '<Root>/outNetNeural' incorporates:
       *  Inport: '<Root>/inExtJoystick'
       *  Outport: '<Root>/outDbdSostCalibr'
       *  Outport: '<Root>/outNetCalibrateCmd'
       */
      /* During 'START_C': '<S1>:5' */
      if (GST_Y.outNetNeural) {
        /* Transition: '<S1>:8' */
        GST_DW.is_cikl = GST_IN_B_C;

        /* Entry 'B_C': '<S1>:7' */
        GST_DW.B = 0;
        GST_DW.A = 0;
        GST_DW.C = 0;
        GST_DW.D = 0;
        GST_DW.d_f = 0;
        GST_DW.Dd = 0;
        GST_DW.Dr = 0;
        GST_DW.Q = GST_U.inExtJoystick;
        GST_Y.outNetCalibrateCmd = 1U;
        GST_Y.outDbdSostCalibr = 4U;
      }
      break;
    }
  }

  /* End of Inport: '<Root>/inNetCalibrateStop' */
}

/* Function for Chart: '<Root>/Control_GST' */
static void GST_Znachenie_zadania(const int32_T *DataTypeConversion3, const
  int32_T *DataTypeConversion4, const int32_T *DataTypeConversion6, const
  int32_T *DataTypeConversion5, const boolean_T *LogicalOperator, const
  boolean_T *Compare_a)
{
  /* During 'Znachenie_zadania': '<S17>:247' */
  switch (GST_DW.is_Znachenie_zadania) {
   case GST_IN_Vhod_gw:
    {
      int32_T DataTypeConversion6_0;
      int32_T DataTypeConversion6_1;
      boolean_T out;
      boolean_T tmp_0;

      /* Inport: '<Root>/inMemdDOWN' */
      /* During 'Vhod': '<S17>:257' */
      if ((*DataTypeConversion6 < 0) && (GST_U.inMemdDOWN < MIN_int32_T
           - *DataTypeConversion6)) {
        DataTypeConversion6_0 = MIN_int32_T;
      } else if ((*DataTypeConversion6 > 0) && (GST_U.inMemdDOWN > MAX_int32_T -
                  *DataTypeConversion6)) {
        DataTypeConversion6_0 = MAX_int32_T;
      } else {
        DataTypeConversion6_0 = *DataTypeConversion6 + GST_U.inMemdDOWN;
      }

      if ((*DataTypeConversion6 >= 0) && (GST_U.inMemdDOWN <
           *DataTypeConversion6 - MAX_int32_T)) {
        DataTypeConversion6_1 = MAX_int32_T;
      } else if ((*DataTypeConversion6 < 0) && (GST_U.inMemdDOWN >
                  *DataTypeConversion6 - MIN_int32_T)) {
        DataTypeConversion6_1 = MIN_int32_T;
      } else {
        DataTypeConversion6_1 = *DataTypeConversion6 - GST_U.inMemdDOWN;
      }

      /* End of Inport: '<Root>/inMemdDOWN' */

      /* Outport: '<Root>/outNetNeural' */
      tmp_0 = !GST_Y.outNetNeural;

      /* Inport: '<Root>/inExtJoystick' */
      /* Inport: '<Root>/IinMemdUP' */
      if ((((GST_U.inExtJoystick > DataTypeConversion6_0) &&
            (*DataTypeConversion5 > *DataTypeConversion6)) ||
           ((GST_U.inExtJoystick < DataTypeConversion6_1) &&
            (*DataTypeConversion5 < *DataTypeConversion6))) && tmp_0 &&
          (*LogicalOperator)) {
        out = (GST_DW.DataTypeConversion10 < (int32_T)rt_roundd_snf((real_T)
                GST_DW.DataTypeConversion12 / 2.0));
      } else {
        out = false;
      }

      if (out) {
        /* Transition: '<S17>:230' */
        GST_DW.is_Znachenie_zadania = GST_IN_Vihod1;

        /* Entry 'Vihod1': '<S17>:259' */
      } else {
        if ((*DataTypeConversion3 >= 0) && (GST_U.IinMemdUP <
             *DataTypeConversion3 - MAX_int32_T)) {
          DataTypeConversion6_0 = MAX_int32_T;
        } else if ((*DataTypeConversion3 < 0) && (GST_U.IinMemdUP >
                    *DataTypeConversion3 - MIN_int32_T)) {
          DataTypeConversion6_0 = MIN_int32_T;
        } else {
          /* Inport: '<Root>/IinMemdUP' */
          DataTypeConversion6_0 = *DataTypeConversion3 - GST_U.IinMemdUP;
        }

        /* Inport: '<Root>/IinMemdUP' */
        if ((*DataTypeConversion3 < 0) && (GST_U.IinMemdUP < MIN_int32_T
             - *DataTypeConversion3)) {
          DataTypeConversion6_1 = MIN_int32_T;
        } else if ((*DataTypeConversion3 > 0) && (GST_U.IinMemdUP > MAX_int32_T
                    - *DataTypeConversion3)) {
          DataTypeConversion6_1 = MAX_int32_T;
        } else {
          DataTypeConversion6_1 = *DataTypeConversion3 + GST_U.IinMemdUP;
        }

        /* Inport: '<Root>/inExtJoystick' */
        if ((((GST_U.inExtJoystick < DataTypeConversion6_0) &&
              (*DataTypeConversion5 > *DataTypeConversion6)) ||
             ((GST_U.inExtJoystick > DataTypeConversion6_1) &&
              (*DataTypeConversion5 < *DataTypeConversion6))) && tmp_0 &&
            (*LogicalOperator)) {
          out = (GST_DW.DataTypeConversion9 < (int32_T)rt_roundd_snf((real_T)
                  GST_DW.DataTypeConversion7 / 2.0));
        }

        if (out) {
          /* Transition: '<S17>:262' */
          GST_DW.is_Znachenie_zadania = GST_IN_Vihod;

          /* Entry 'Vihod': '<S17>:258' */
        }
      }
    }
    break;

   case GST_IN_Vihod:
    {
      /* Inport: '<Root>/inNetLimitSpeed' incorporates:
       *  Inport: '<Root>/inExtJoystick'
       *  Outport: '<Root>/outNetNeural'
       */
      /* During 'Vihod': '<S17>:258' */
      if (GST_U.inNetLimitSpeed) {
        /* Transition: '<S17>:268' */
        GST_DW.is_Znachenie_zadania = GST_IN_Vihod2;
        GST_DW.temporalCounter_i2 = 0U;

        /* Entry 'Vihod2': '<S17>:256' */
        if (GST_DW.Lock_PrF < -2147483598) {
          GST_DW.Lock_PrF = MIN_int32_T;
        } else {
          GST_DW.Lock_PrF -= 50;
        }
      } else if (GST_Y.outNetNeural || (!*Compare_a) || (!*LogicalOperator)) {
        /* Transition: '<S17>:264' */
        GST_DW.is_Znachenie_zadania = GST_IN_Vhod_gw;

        /* Entry 'Vhod': '<S17>:257' */
        GST_DW.Lock_PrF = 0;
        GST_DW.Lock_PrB = 0;
      } else {
        int64_T tmp;
        int32_T DataTypeConversion6_0;
        if ((GST_U.inExtJoystick >= 0) && (*DataTypeConversion3 <
             GST_U.inExtJoystick - MAX_int32_T)) {
          DataTypeConversion6_0 = MAX_int32_T;
        } else if ((GST_U.inExtJoystick < 0) && (*DataTypeConversion3 >
                    GST_U.inExtJoystick - MIN_int32_T)) {
          DataTypeConversion6_0 = MIN_int32_T;
        } else {
          /* Inport: '<Root>/inExtJoystick' */
          DataTypeConversion6_0 = GST_U.inExtJoystick - *DataTypeConversion3;
        }

        tmp = DataTypeConversion6_0 * 1000LL;
        if (tmp > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if ((*DataTypeConversion4 >= 0) && (*DataTypeConversion3 <
             *DataTypeConversion4 - MAX_int32_T)) {
          DataTypeConversion6_0 = MAX_int32_T;
        } else if ((*DataTypeConversion4 < 0) && (*DataTypeConversion3 >
                    *DataTypeConversion4 - MIN_int32_T)) {
          DataTypeConversion6_0 = MIN_int32_T;
        } else {
          DataTypeConversion6_0 = *DataTypeConversion4 - *DataTypeConversion3;
        }

        switch (DataTypeConversion6_0) {
         case 0:
          if ((int32_T)tmp == 0) {
            GST_DW.Lock_PrF = 0;
          } else if ((int32_T)tmp < 0) {
            GST_DW.Lock_PrF = MIN_int32_T;
          } else {
            GST_DW.Lock_PrF = MAX_int32_T;
          }
          break;

         case 1:
          GST_DW.Lock_PrF = (int32_T)tmp;
          break;

         case -1:
          if ((int32_T)tmp <= MIN_int32_T) {
            GST_DW.Lock_PrF = MAX_int32_T;
          } else {
            GST_DW.Lock_PrF = -(int32_T)tmp;
          }
          break;

         default:
          {
            uint32_T b_x;
            uint32_T b_y;
            uint32_T q;
            if ((int32_T)tmp >= 0) {
              b_x = (uint32_T)tmp;
            } else if ((int32_T)tmp == MIN_int32_T) {
              b_x = 2147483648U;
            } else {
              b_x = (uint32_T)-(int32_T)tmp;
            }

            if (DataTypeConversion6_0 >= 0) {
              b_y = (uint32_T)DataTypeConversion6_0;
            } else if (DataTypeConversion6_0 == MIN_int32_T) {
              b_y = 2147483648U;
            } else {
              b_y = (uint32_T)-DataTypeConversion6_0;
            }

            q = b_x / b_y;
            b_x -= q * b_y;
            if ((b_x > 0U) && (b_x >= (b_y >> 1U) + (b_y & 1U))) {
              q++;
            }

            GST_DW.Lock_PrF = (int32_T)q;
            if (((int32_T)tmp < 0) != (DataTypeConversion6_0 < 0)) {
              GST_DW.Lock_PrF = -(int32_T)q;
            }
          }
          break;
        }
      }
    }
    break;

   case GST_IN_Vihod1:
    {
      /* Outport: '<Root>/outNetNeural' incorporates:
       *  Inport: '<Root>/inExtJoystick'
       *  Inport: '<Root>/inNetLimitSpeed'
       */
      /* During 'Vihod1': '<S17>:259' */
      if (GST_Y.outNetNeural || (!*Compare_a) || (!*LogicalOperator)) {
        /* Transition: '<S17>:226' */
        GST_DW.is_Znachenie_zadania = GST_IN_Vhod_gw;

        /* Entry 'Vhod': '<S17>:257' */
        GST_DW.Lock_PrF = 0;
        GST_DW.Lock_PrB = 0;
      } else if (GST_U.inNetLimitSpeed) {
        /* Transition: '<S17>:227' */
        GST_DW.is_Znachenie_zadania = GST_IN_Vihod3;
        GST_DW.temporalCounter_i2 = 0U;

        /* Entry 'Vihod3': '<S17>:260' */
        if (GST_DW.Lock_PrB < -2147483598) {
          GST_DW.Lock_PrB = MIN_int32_T;
        } else {
          GST_DW.Lock_PrB -= 50;
        }
      } else {
        int64_T tmp;
        int32_T DataTypeConversion6_0;
        if ((GST_U.inExtJoystick >= 0) && (*DataTypeConversion6 <
             GST_U.inExtJoystick - MAX_int32_T)) {
          DataTypeConversion6_0 = MAX_int32_T;
        } else if ((GST_U.inExtJoystick < 0) && (*DataTypeConversion6 >
                    GST_U.inExtJoystick - MIN_int32_T)) {
          DataTypeConversion6_0 = MIN_int32_T;
        } else {
          DataTypeConversion6_0 = GST_U.inExtJoystick - *DataTypeConversion6;
        }

        tmp = DataTypeConversion6_0 * 1000LL;
        if (tmp > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if ((*DataTypeConversion5 >= 0) && (*DataTypeConversion6 <
             *DataTypeConversion5 - MAX_int32_T)) {
          DataTypeConversion6_0 = MAX_int32_T;
        } else if ((*DataTypeConversion5 < 0) && (*DataTypeConversion6 >
                    *DataTypeConversion5 - MIN_int32_T)) {
          DataTypeConversion6_0 = MIN_int32_T;
        } else {
          DataTypeConversion6_0 = *DataTypeConversion5 - *DataTypeConversion6;
        }

        switch (DataTypeConversion6_0) {
         case 0:
          if ((int32_T)tmp == 0) {
            GST_DW.Lock_PrB = 0;
          } else if ((int32_T)tmp < 0) {
            GST_DW.Lock_PrB = MIN_int32_T;
          } else {
            GST_DW.Lock_PrB = MAX_int32_T;
          }
          break;

         case 1:
          GST_DW.Lock_PrB = (int32_T)tmp;
          break;

         case -1:
          if ((int32_T)tmp <= MIN_int32_T) {
            GST_DW.Lock_PrB = MAX_int32_T;
          } else {
            GST_DW.Lock_PrB = -(int32_T)tmp;
          }
          break;

         default:
          {
            uint32_T b_x;
            uint32_T b_y;
            uint32_T q;
            if ((int32_T)tmp >= 0) {
              b_x = (uint32_T)tmp;
            } else if ((int32_T)tmp == MIN_int32_T) {
              b_x = 2147483648U;
            } else {
              b_x = (uint32_T)-(int32_T)tmp;
            }

            if (DataTypeConversion6_0 >= 0) {
              b_y = (uint32_T)DataTypeConversion6_0;
            } else if (DataTypeConversion6_0 == MIN_int32_T) {
              b_y = 2147483648U;
            } else {
              b_y = (uint32_T)-DataTypeConversion6_0;
            }

            q = b_x / b_y;
            b_x -= q * b_y;
            if ((b_x > 0U) && (b_x >= (b_y >> 1U) + (b_y & 1U))) {
              q++;
            }

            GST_DW.Lock_PrB = (int32_T)q;
            if (((int32_T)tmp < 0) != (DataTypeConversion6_0 < 0)) {
              GST_DW.Lock_PrB = -(int32_T)q;
            }
          }
          break;
        }
      }
    }
    break;

   case GST_IN_Vihod2:
    /* Inport: '<Root>/inNetLimitSpeed' incorporates:
     *  Outport: '<Root>/outNetNeural'
     */
    /* During 'Vihod2': '<S17>:256' */
    if ((!GST_U.inNetLimitSpeed) || GST_Y.outNetNeural) {
      /* Transition: '<S17>:269' */
      GST_DW.is_Znachenie_zadania = GST_IN_Vihod;

      /* Entry 'Vihod': '<S17>:258' */
    } else if (GST_DW.temporalCounter_i2 >= 10U) {
      /* Transition: '<S17>:265' */
      GST_DW.is_Znachenie_zadania = GST_IN_Vihod2;
      GST_DW.temporalCounter_i2 = 0U;

      /* Entry 'Vihod2': '<S17>:256' */
      if (GST_DW.Lock_PrF < -2147483598) {
        GST_DW.Lock_PrF = MIN_int32_T;
      } else {
        GST_DW.Lock_PrF -= 50;
      }
    }
    break;

   default:
    /* Inport: '<Root>/inNetLimitSpeed' incorporates:
     *  Outport: '<Root>/outNetNeural'
     */
    /* During 'Vihod3': '<S17>:260' */
    if ((!GST_U.inNetLimitSpeed) || GST_Y.outNetNeural) {
      /* Transition: '<S17>:231' */
      GST_DW.is_Znachenie_zadania = GST_IN_Vihod1;

      /* Entry 'Vihod1': '<S17>:259' */
    } else if (GST_DW.temporalCounter_i2 >= 10U) {
      /* Transition: '<S17>:228' */
      GST_DW.is_Znachenie_zadania = GST_IN_Vihod3;
      GST_DW.temporalCounter_i2 = 0U;

      /* Entry 'Vihod3': '<S17>:260' */
      if (GST_DW.Lock_PrB < -2147483598) {
        GST_DW.Lock_PrB = MIN_int32_T;
      } else {
        GST_DW.Lock_PrB -= 50;
      }
    }
    break;
  }
}

/* Function for Chart: '<Root>/Control_GST' */
static void GST_Zadanie(const int32_T *DataTypeConversion3, const int32_T
  *DataTypeConversion4, const int32_T *DataTypeConversion6, const int32_T
  *DataTypeConversion5, const boolean_T *LogicalOperator, const boolean_T
  *Compare_a)
{
  int32_T DataTypeConversion3_0;
  int32_T DataTypeConversion6_0;
  int32_T DataTypeConversion6_1;
  int32_T qY;
  boolean_T guard1 = false;
  boolean_T tmp_0;

  /* During 'Zadanie': '<S17>:240' */
  GST_Znachenie_zadania(DataTypeConversion3, DataTypeConversion4,
                        DataTypeConversion6, DataTypeConversion5,
                        LogicalOperator, Compare_a);

  /* During 'Napravlenie_peremeshenia': '<S17>:236' */
  guard1 = false;
  switch (GST_DW.is_Napravlenie_peremeshenia) {
   case GST_IN_Filtr_OLD_a:
    /* During 'Filtr_OLD': '<S17>:242' */
    if ((GST_DW.Lock_Pr >= 0) && (GST_DW.d < GST_DW.Lock_Pr - MAX_int32_T)) {
      qY = MAX_int32_T;
    } else if ((GST_DW.Lock_Pr < 0) && (GST_DW.d > GST_DW.Lock_Pr - MIN_int32_T))
    {
      qY = MIN_int32_T;
    } else {
      qY = GST_DW.Lock_Pr - GST_DW.d;
    }

    if (qY > GST_U.inDbgFiltr) {
      /* Transition: '<S17>:243' */
      guard1 = true;
    } else {
      if ((GST_DW.d >= 0) && (GST_DW.Lock_Pr < GST_DW.d - MAX_int32_T)) {
        qY = MAX_int32_T;
      } else if ((GST_DW.d < 0) && (GST_DW.Lock_Pr > GST_DW.d - MIN_int32_T)) {
        qY = MIN_int32_T;
      } else {
        qY = GST_DW.d - GST_DW.Lock_Pr;
      }

      if (qY > GST_U.inDbgFiltr) {
        /* Transition: '<S17>:263' */
        GST_DW.BACK_GST = true;
        guard1 = true;
      } else {
        if ((GST_DW.Lock_Pr >= 0) && (GST_DW.d < GST_DW.Lock_Pr - MAX_int32_T))
        {
          qY = MAX_int32_T;
        } else if ((GST_DW.Lock_Pr < 0) && (GST_DW.d > GST_DW.Lock_Pr -
                    MIN_int32_T)) {
          qY = MIN_int32_T;
        } else {
          qY = GST_DW.Lock_Pr - GST_DW.d;
        }

        if (qY < 0) {
          if (qY <= MIN_int32_T) {
            qY = MAX_int32_T;
          } else {
            qY = -qY;
          }
        }

        if (qY <= GST_U.inDbgFiltr) {
          /* Transition: '<S17>:245' */
          guard1 = true;
        }
      }
    }
    break;

   case GST_IN_Napr:
    /* Outport: '<Root>/outNetNeural' */
    /* During 'Napr': '<S17>:237' */
    tmp_0 = !GST_Y.outNetNeural;
    if (((((GST_U.inExtJoystick < *DataTypeConversion3) && (*DataTypeConversion5
            > *DataTypeConversion6)) || ((GST_U.inExtJoystick >
            *DataTypeConversion3) && (*DataTypeConversion5 <
            *DataTypeConversion6))) && tmp_0 && (*Compare_a)) ||
        ((((GST_U.inExtJoystick > *DataTypeConversion6) && (*DataTypeConversion5
            > *DataTypeConversion6)) || ((GST_U.inExtJoystick <
            *DataTypeConversion6) && (*DataTypeConversion5 <
            *DataTypeConversion6))) && tmp_0 && (*Compare_a))) {
      /* Transition: '<S17>:249' */
      /* Transition: '<S17>:246' */
      GST_DW.is_Napravlenie_peremeshenia = GST_IN_Napr1_b;
      GST_DW.temporalCounter_i1_i = 0U;

      /* Entry 'Napr1': '<S17>:241' */
      GST_DW.d = GST_DW.Lock_Pr;
    }
    break;

   default:
    /* During 'Napr1': '<S17>:241' */
    if (GST_DW.temporalCounter_i1_i >= 3U) {
      /* Transition: '<S17>:238' */
      GST_DW.is_Napravlenie_peremeshenia = GST_IN_Filtr_OLD_a;

      /* Entry 'Filtr_OLD': '<S17>:242' */
      GST_DW.BACK_GST = false;
    } else if (GST_Y.outNetNeural || (!*Compare_a)) {
      /* Transition: '<S17>:244' */
      GST_DW.is_Napravlenie_peremeshenia = GST_IN_Napr;

      /* Entry 'Napr': '<S17>:237' */
      GST_DW.d = 0;
      GST_DW.BACK_GST = false;
    }
    break;
  }

  if (guard1) {
    GST_DW.is_Napravlenie_peremeshenia = GST_IN_Napr1_b;
    GST_DW.temporalCounter_i1_i = 0U;

    /* Entry 'Napr1': '<S17>:241' */
    GST_DW.d = GST_DW.Lock_Pr;
  }

  /* During 'Procenty': '<S17>:239' */
  switch (GST_DW.is_Procenty) {
   case GST_IN_BACK:
    {
      /* Outport: '<Root>/outNetNeural' incorporates:
       *  Inport: '<Root>/inExtJoystick'
       *  Outport: '<Root>/outNetMode'
       */
      /* During 'BACK': '<S17>:250' */
      if (GST_Y.outNetNeural) {
        /* Transition: '<S17>:267' */
        GST_DW.is_Procenty = GST_IN_Vhod_g;

        /* Entry 'Vhod': '<S17>:252' */
        GST_DW.Lock_Pr = 0;
        GST_Y.outNetMode = 3U;
      } else {
        int64_T tmp;
        if ((GST_U.inExtJoystick >= 0) && (*DataTypeConversion6 <
             GST_U.inExtJoystick - MAX_int32_T)) {
          qY = MAX_int32_T;
        } else if ((GST_U.inExtJoystick < 0) && (*DataTypeConversion6 >
                    GST_U.inExtJoystick - MIN_int32_T)) {
          qY = MIN_int32_T;
        } else {
          qY = GST_U.inExtJoystick - *DataTypeConversion6;
        }

        tmp = qY * 1000LL;
        if (tmp > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if ((*DataTypeConversion5 >= 0) && (*DataTypeConversion6 <
             *DataTypeConversion5 - MAX_int32_T)) {
          qY = MAX_int32_T;
        } else if ((*DataTypeConversion5 < 0) && (*DataTypeConversion6 >
                    *DataTypeConversion5 - MIN_int32_T)) {
          qY = MIN_int32_T;
        } else {
          qY = *DataTypeConversion5 - *DataTypeConversion6;
        }

        switch (qY) {
         case 0:
          if ((int32_T)tmp == 0) {
            GST_DW.Lock_Pr = 0;
          } else if ((int32_T)tmp < 0) {
            GST_DW.Lock_Pr = MIN_int32_T;
          } else {
            GST_DW.Lock_Pr = MAX_int32_T;
          }
          break;

         case 1:
          GST_DW.Lock_Pr = (int32_T)tmp;
          break;

         case -1:
          if ((int32_T)tmp <= MIN_int32_T) {
            GST_DW.Lock_Pr = MAX_int32_T;
          } else {
            GST_DW.Lock_Pr = -(int32_T)tmp;
          }
          break;

         default:
          {
            uint32_T b_x;
            uint32_T b_y;
            uint32_T q;
            if ((int32_T)tmp >= 0) {
              b_x = (uint32_T)tmp;
            } else if ((int32_T)tmp == MIN_int32_T) {
              b_x = 2147483648U;
            } else {
              b_x = (uint32_T)-(int32_T)tmp;
            }

            if (qY >= 0) {
              b_y = (uint32_T)qY;
            } else if (qY == MIN_int32_T) {
              b_y = 2147483648U;
            } else {
              b_y = (uint32_T)-qY;
            }

            q = b_x / b_y;
            b_x -= q * b_y;
            if ((b_x > 0U) && (b_x >= (b_y >> 1U) + (b_y & 1U))) {
              q++;
            }

            GST_DW.Lock_Pr = (int32_T)q;
            if (((int32_T)tmp < 0) != (qY < 0)) {
              GST_DW.Lock_Pr = -(int32_T)q;
            }
          }
          break;
        }

        GST_Y.outNetMode = 2U;
      }
    }
    break;

   case GST_IN_FRONT:
    {
      /* Outport: '<Root>/outNetNeural' incorporates:
       *  Inport: '<Root>/inExtJoystick'
       *  Outport: '<Root>/outNetMode'
       */
      /* During 'FRONT': '<S17>:251' */
      if (GST_Y.outNetNeural) {
        /* Transition: '<S17>:270' */
        GST_DW.is_Procenty = GST_IN_Vhod_g;

        /* Entry 'Vhod': '<S17>:252' */
        GST_DW.Lock_Pr = 0;
        GST_Y.outNetMode = 3U;
      } else {
        int64_T tmp;
        if ((GST_U.inExtJoystick >= 0) && (*DataTypeConversion3 <
             GST_U.inExtJoystick - MAX_int32_T)) {
          qY = MAX_int32_T;
        } else if ((GST_U.inExtJoystick < 0) && (*DataTypeConversion3 >
                    GST_U.inExtJoystick - MIN_int32_T)) {
          qY = MIN_int32_T;
        } else {
          qY = GST_U.inExtJoystick - *DataTypeConversion3;
        }

        tmp = qY * 1000LL;
        if (tmp > 2147483647LL) {
          tmp = 2147483647LL;
        } else if (tmp < -2147483648LL) {
          tmp = -2147483648LL;
        }

        if ((*DataTypeConversion4 >= 0) && (*DataTypeConversion3 <
             *DataTypeConversion4 - MAX_int32_T)) {
          qY = MAX_int32_T;
        } else if ((*DataTypeConversion4 < 0) && (*DataTypeConversion3 >
                    *DataTypeConversion4 - MIN_int32_T)) {
          qY = MIN_int32_T;
        } else {
          qY = *DataTypeConversion4 - *DataTypeConversion3;
        }

        switch (qY) {
         case 0:
          if ((int32_T)tmp == 0) {
            GST_DW.Lock_Pr = 0;
          } else if ((int32_T)tmp < 0) {
            GST_DW.Lock_Pr = MIN_int32_T;
          } else {
            GST_DW.Lock_Pr = MAX_int32_T;
          }
          break;

         case 1:
          GST_DW.Lock_Pr = (int32_T)tmp;
          break;

         case -1:
          if ((int32_T)tmp <= MIN_int32_T) {
            GST_DW.Lock_Pr = MAX_int32_T;
          } else {
            GST_DW.Lock_Pr = -(int32_T)tmp;
          }
          break;

         default:
          {
            uint32_T b_x;
            uint32_T b_y;
            uint32_T q;
            if ((int32_T)tmp >= 0) {
              b_x = (uint32_T)tmp;
            } else if ((int32_T)tmp == MIN_int32_T) {
              b_x = 2147483648U;
            } else {
              b_x = (uint32_T)-(int32_T)tmp;
            }

            if (qY >= 0) {
              b_y = (uint32_T)qY;
            } else if (qY == MIN_int32_T) {
              b_y = 2147483648U;
            } else {
              b_y = (uint32_T)-qY;
            }

            q = b_x / b_y;
            b_x -= q * b_y;
            if ((b_x > 0U) && (b_x >= (b_y >> 1U) + (b_y & 1U))) {
              q++;
            }

            GST_DW.Lock_Pr = (int32_T)q;
            if (((int32_T)tmp < 0) != (qY < 0)) {
              GST_DW.Lock_Pr = -(int32_T)q;
            }
          }
          break;
        }

        GST_Y.outNetMode = 1U;
      }
    }
    break;

   default:
    /* Inport: '<Root>/IinMemdUP' */
    /* During 'Vhod': '<S17>:252' */
    if ((*DataTypeConversion3 >= 0) && (GST_U.IinMemdUP < *DataTypeConversion3 -
         MAX_int32_T)) {
      qY = MAX_int32_T;
    } else if ((*DataTypeConversion3 < 0) && (GST_U.IinMemdUP >
                *DataTypeConversion3 - MIN_int32_T)) {
      qY = MIN_int32_T;
    } else {
      qY = *DataTypeConversion3 - GST_U.IinMemdUP;
    }

    if ((*DataTypeConversion3 < 0) && (GST_U.IinMemdUP < MIN_int32_T
         - *DataTypeConversion3)) {
      DataTypeConversion3_0 = MIN_int32_T;
    } else if ((*DataTypeConversion3 > 0) && (GST_U.IinMemdUP > MAX_int32_T
                - *DataTypeConversion3)) {
      DataTypeConversion3_0 = MAX_int32_T;
    } else {
      DataTypeConversion3_0 = *DataTypeConversion3 + GST_U.IinMemdUP;
    }

    /* Outport: '<Root>/outNetNeural' */
    tmp_0 = !GST_Y.outNetNeural;

    /* Inport: '<Root>/inExtJoystick' incorporates:
     *  Inport: '<Root>/inMemdDOWN'
     */
    if ((((GST_U.inExtJoystick < qY) && (*DataTypeConversion5 >
           *DataTypeConversion6)) || ((GST_U.inExtJoystick >
           DataTypeConversion3_0) && (*DataTypeConversion5 <
           *DataTypeConversion6))) && tmp_0) {
      /* Transition: '<S17>:253' */
      GST_DW.is_Procenty = GST_IN_FRONT;

      /* Entry 'FRONT': '<S17>:251' */
    } else {
      if ((*DataTypeConversion6 < 0) && (GST_U.inMemdDOWN < MIN_int32_T
           - *DataTypeConversion6)) {
        DataTypeConversion6_0 = MIN_int32_T;
      } else if ((*DataTypeConversion6 > 0) && (GST_U.inMemdDOWN > MAX_int32_T -
                  *DataTypeConversion6)) {
        DataTypeConversion6_0 = MAX_int32_T;
      } else {
        /* Inport: '<Root>/inMemdDOWN' */
        DataTypeConversion6_0 = *DataTypeConversion6 + GST_U.inMemdDOWN;
      }

      /* Inport: '<Root>/inMemdDOWN' */
      if ((*DataTypeConversion6 >= 0) && (GST_U.inMemdDOWN <
           *DataTypeConversion6 - MAX_int32_T)) {
        DataTypeConversion6_1 = MAX_int32_T;
      } else if ((*DataTypeConversion6 < 0) && (GST_U.inMemdDOWN >
                  *DataTypeConversion6 - MIN_int32_T)) {
        DataTypeConversion6_1 = MIN_int32_T;
      } else {
        DataTypeConversion6_1 = *DataTypeConversion6 - GST_U.inMemdDOWN;
      }

      if ((((GST_U.inExtJoystick > DataTypeConversion6_0) &&
            (*DataTypeConversion5 > *DataTypeConversion6)) ||
           ((GST_U.inExtJoystick < DataTypeConversion6_1) &&
            (*DataTypeConversion5 < *DataTypeConversion6))) && tmp_0) {
        /* Transition: '<S17>:255' */
        GST_DW.is_Procenty = GST_IN_BACK;

        /* Entry 'BACK': '<S17>:250' */
      }
    }
    break;
  }

  /* During 'Neytral': '<S17>:254' */
  if (GST_DW.is_Neytral == GST_IN_NO) {
    /* Inport: '<Root>/IinMemdUP' */
    /* During 'NO': '<S17>:232' */
    if ((*DataTypeConversion3 < 0) && (GST_U.IinMemdUP < MIN_int32_T
         - *DataTypeConversion3)) {
      qY = MIN_int32_T;
    } else if ((*DataTypeConversion3 > 0) && (GST_U.IinMemdUP > MAX_int32_T
                - *DataTypeConversion3)) {
      qY = MAX_int32_T;
    } else {
      qY = *DataTypeConversion3 + GST_U.IinMemdUP;
    }

    /* Inport: '<Root>/inMemdDOWN' */
    if ((*DataTypeConversion6 >= 0) && (GST_U.inMemdDOWN < *DataTypeConversion6
         - MAX_int32_T)) {
      DataTypeConversion6_0 = MAX_int32_T;
    } else if ((*DataTypeConversion6 < 0) && (GST_U.inMemdDOWN >
                *DataTypeConversion6 - MIN_int32_T)) {
      DataTypeConversion6_0 = MIN_int32_T;
    } else {
      DataTypeConversion6_0 = *DataTypeConversion6 - GST_U.inMemdDOWN;
    }

    /* Inport: '<Root>/IinMemdUP' */
    if ((*DataTypeConversion3 >= 0) && (GST_U.IinMemdUP < *DataTypeConversion3 -
         MAX_int32_T)) {
      DataTypeConversion3_0 = MAX_int32_T;
    } else if ((*DataTypeConversion3 < 0) && (GST_U.IinMemdUP >
                *DataTypeConversion3 - MIN_int32_T)) {
      DataTypeConversion3_0 = MIN_int32_T;
    } else {
      DataTypeConversion3_0 = *DataTypeConversion3 - GST_U.IinMemdUP;
    }

    /* Inport: '<Root>/inMemdDOWN' */
    if ((*DataTypeConversion6 < 0) && (GST_U.inMemdDOWN < MIN_int32_T
         - *DataTypeConversion6)) {
      DataTypeConversion6_1 = MIN_int32_T;
    } else if ((*DataTypeConversion6 > 0) && (GST_U.inMemdDOWN > MAX_int32_T
                - *DataTypeConversion6)) {
      DataTypeConversion6_1 = MAX_int32_T;
    } else {
      DataTypeConversion6_1 = *DataTypeConversion6 + GST_U.inMemdDOWN;
    }

    /* Inport: '<Root>/inExtJoystick' */
    if (((GST_U.inExtJoystick > qY) && (GST_U.inExtJoystick <
          DataTypeConversion6_0) && (*DataTypeConversion5 > *DataTypeConversion6))
        || ((GST_U.inExtJoystick < DataTypeConversion3_0) &&
            (GST_U.inExtJoystick > DataTypeConversion6_1) &&
            (*DataTypeConversion5 < *DataTypeConversion6))) {
      /* Transition: '<S17>:229' */
      GST_DW.is_Neytral = GST_IN_YES;

      /* Entry 'YES': '<S17>:235' */
    }
  } else {
    /* Inport: '<Root>/IinMemdUP' */
    /* During 'YES': '<S17>:235' */
    if ((*DataTypeConversion3 >= 0) && (GST_U.IinMemdUP < *DataTypeConversion3 -
         MAX_int32_T)) {
      qY = MAX_int32_T;
    } else if ((*DataTypeConversion3 < 0) && (GST_U.IinMemdUP >
                *DataTypeConversion3 - MIN_int32_T)) {
      qY = MIN_int32_T;
    } else {
      qY = *DataTypeConversion3 - GST_U.IinMemdUP;
    }

    /* Inport: '<Root>/inMemdDOWN' */
    if ((*DataTypeConversion6 < 0) && (GST_U.inMemdDOWN < MIN_int32_T
         - *DataTypeConversion6)) {
      DataTypeConversion6_0 = MIN_int32_T;
      DataTypeConversion6_1 = MIN_int32_T;
    } else {
      if ((*DataTypeConversion6 > 0) && (GST_U.inMemdDOWN > MAX_int32_T
           - *DataTypeConversion6)) {
        DataTypeConversion6_0 = MAX_int32_T;
      } else {
        DataTypeConversion6_0 = *DataTypeConversion6 + GST_U.inMemdDOWN;
      }

      if ((*DataTypeConversion6 > 0) && (GST_U.inMemdDOWN > MAX_int32_T
           - *DataTypeConversion6)) {
        DataTypeConversion6_1 = MAX_int32_T;
      } else {
        DataTypeConversion6_1 = *DataTypeConversion6 + GST_U.inMemdDOWN;
      }
    }

    /* Inport: '<Root>/IinMemdUP' */
    if ((*DataTypeConversion3 < 0) && (GST_U.IinMemdUP < MIN_int32_T
         - *DataTypeConversion3)) {
      DataTypeConversion3_0 = MIN_int32_T;
    } else if ((*DataTypeConversion3 > 0) && (GST_U.IinMemdUP > MAX_int32_T
                - *DataTypeConversion3)) {
      DataTypeConversion3_0 = MAX_int32_T;
    } else {
      DataTypeConversion3_0 = *DataTypeConversion3 + GST_U.IinMemdUP;
    }

    /* Inport: '<Root>/inExtJoystick' */
    if ((((GST_U.inExtJoystick < qY) || (GST_U.inExtJoystick >
           DataTypeConversion6_0)) && (*DataTypeConversion5 >
          *DataTypeConversion6)) || (((GST_U.inExtJoystick >
           DataTypeConversion3_0) || (GST_U.inExtJoystick <
           DataTypeConversion6_1)) && (*DataTypeConversion5 <
          *DataTypeConversion6))) {
      /* Transition: '<S17>:234' */
      GST_DW.is_Neytral = GST_IN_NO;

      /* Entry 'NO': '<S17>:232' */
    }
  }
}

/* Model step function */
void GST_step(void)
{
  int64_T rtb_A5;
  int32_T DataTypeConversion3;
  int32_T DataTypeConversion4;
  int32_T DataTypeConversion5;
  int32_T DataTypeConversion6;
  boolean_T Compare_a;
  boolean_T LogicalOperator;
  boolean_T LogicalOperator3;
  boolean_T rtb_Compare_e;

  /* Outport: '<Root>/outNetJoystick' incorporates:
   *  DataTypeConversion: '<Root>/Data Type Conversion2'
   *  Inport: '<Root>/inExtJoystick'
   */
  GST_Y.outNetJoystick = (int16_T)GST_U.inExtJoystick;

  /* RelationalOperator: '<S3>/Compare' incorporates:
   *  Constant: '<S3>/Constant'
   *  Inport: '<Root>/inDieselRate'
   */
  rtb_Compare_e = (GST_U.inDieselRate <= 500);

  /* Logic: '<Root>/Logical Operator3' incorporates:
   *  Inport: '<Root>/inNetCalibrateStart'
   */
  LogicalOperator3 = (rtb_Compare_e && GST_U.inNetCalibrateStart);

  /* Outport: '<Root>/outNetNeural' incorporates:
   *  Inport: '<Root>/inExtNeutral'
   *  RelationalOperator: '<S4>/Compare'
   */
  GST_Y.outNetNeural = GST_U.inExtNeutral;

  /* Chart: '<Root>/CalibrationGstMcm' incorporates:
   *  Inport: '<Root>/inNetCalibrateStop'
   *  Outport: '<Root>/outNetNeural'
   */
  if (GST_DW.temporalCounter_i1 < 511U) {
    GST_DW.temporalCounter_i1++;
  }

  /* Gateway: CalibrationGstMcm */
  /* During: CalibrationGstMcm */
  if (GST_DW.is_active_c1_GST == 0U) {
    /* Entry: CalibrationGstMcm */
    GST_DW.is_active_c1_GST = 1U;

    /* Entry Internal: CalibrationGstMcm */
    /* Transition: '<S1>:2' */
    GST_DW.is_c1_GST = GST_IN_Vhod;

    /* Outport: '<Root>/outNetTechError' */
    /* Entry 'Vhod': '<S1>:1' */
    GST_Y.outNetTechError = 0U;
    GST_DW.CalibrOn = false;

    /* Outport: '<Root>/outDbdSostCalibr' */
    GST_Y.outDbdSostCalibr = 0U;

    /* Outport: '<Root>/outNetCalibrateCmd' */
    GST_Y.outNetCalibrateCmd = 5U;
  } else {
    switch (GST_DW.is_c1_GST) {
     case GST_IN_DWS:
      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 1U;

      /* During 'DWS': '<S1>:3' */
      if (!LogicalOperator3) {
        /* Transition: '<S1>:6' */
        GST_DW.is_c1_GST = GST_IN_DWS1;

        /* Outport: '<Root>/outDbdSostCalibr' */
        /* Entry 'DWS1': '<S1>:105' */
        GST_Y.outDbdSostCalibr = 2U;
      }
      break;

     case GST_IN_DWS1:
      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 2U;

      /* During 'DWS1': '<S1>:105' */
      if (LogicalOperator3) {
        /* Transition: '<S1>:106' */
        GST_DW.is_c1_GST = GST_IN_cikl;
        GST_DW.is_cikl = GST_IN_START_C;

        /* Entry 'START_C': '<S1>:5' */
        GST_DW.A = 0;
        GST_DW.B = 0;
        GST_DW.C = 0;
        GST_DW.D = 0;
        GST_DW.Q = 0;
        GST_DW.CalibrOn = true;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 3U;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 1U;
      } else if (!GST_Y.outNetNeural) {
        /* Transition: '<S1>:108' */
        GST_DW.is_c1_GST = GST_IN_Vhod;

        /* Outport: '<Root>/outNetTechError' */
        /* Entry 'Vhod': '<S1>:1' */
        GST_Y.outNetTechError = 0U;
        GST_DW.CalibrOn = false;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 0U;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 5U;
      }
      break;

     case GST_IN_SAVE_D2:
      /* Outport: '<Root>/outNetCalibrateCmd' */
      GST_Y.outNetCalibrateCmd = 4U;
      GST_DW.CalibrOn = false;

      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 21U;

      /* During 'SAVE_D2': '<S1>:66' */
      if (GST_DW.temporalCounter_i1 >= 10U) {
        /* Transition: '<S1>:74' */
        GST_DW.is_c1_GST = GST_IN_Vhod;

        /* Outport: '<Root>/outNetTechError' */
        /* Entry 'Vhod': '<S1>:1' */
        GST_Y.outNetTechError = 0U;
        GST_DW.CalibrOn = false;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 0U;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 5U;
      }
      break;

     case GST_IN_SAVE_D3:
      /* Outport: '<Root>/outNetCalibrateCmd' */
      GST_Y.outNetCalibrateCmd = 0U;

      /* Outport: '<Root>/outNetTechError' */
      GST_Y.outNetTechError = 1U;
      GST_DW.CalibrOn = false;

      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 20U;

      /* During 'SAVE_D3': '<S1>:68' */
      if (GST_U.inNetCalibrateStop) {
        /* Transition: '<S1>:70' */
        GST_DW.is_c1_GST = GST_IN_Vhod;

        /* Outport: '<Root>/outNetTechError' */
        /* Entry 'Vhod': '<S1>:1' */
        GST_Y.outNetTechError = 0U;
        GST_DW.CalibrOn = false;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 0U;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 5U;
      }
      break;

     case GST_IN_SAVE_D4:
      /* Outport: '<Root>/outNetCalibrateCmd' */
      GST_Y.outNetCalibrateCmd = 4U;
      GST_DW.CalibrOn = false;

      /* During 'SAVE_D4': '<S1>:169' */
      if (GST_DW.temporalCounter_i1 >= 10U) {
        /* Transition: '<S1>:172' */
        GST_DW.is_c1_GST = GST_IN_Vhod;

        /* Outport: '<Root>/outNetTechError' */
        /* Entry 'Vhod': '<S1>:1' */
        GST_Y.outNetTechError = 0U;
        GST_DW.CalibrOn = false;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 0U;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 5U;
      }
      break;

     case GST_IN_SAVE_D5:
      /* Outport: '<Root>/outNetCalibrateCmd' */
      GST_Y.outNetCalibrateCmd = 0U;

      /* Outport: '<Root>/outNetTechError' */
      GST_Y.outNetTechError = 1U;
      GST_DW.CalibrOn = false;

      /* During 'SAVE_D5': '<S1>:170' */
      if (GST_DW.temporalCounter_i1 >= 10U) {
        /* Transition: '<S1>:173' */
        GST_DW.is_c1_GST = GST_IN_Vhod;

        /* Outport: '<Root>/outNetTechError' */
        /* Entry 'Vhod': '<S1>:1' */
        GST_Y.outNetTechError = 0U;
        GST_DW.CalibrOn = false;

        /* Outport: '<Root>/outDbdSostCalibr' */
        GST_Y.outDbdSostCalibr = 0U;

        /* Outport: '<Root>/outNetCalibrateCmd' */
        GST_Y.outNetCalibrateCmd = 5U;
      }
      break;

     case GST_IN_Vhod:
      /* Outport: '<Root>/outNetTechError' */
      GST_Y.outNetTechError = 0U;
      GST_DW.CalibrOn = false;

      /* Outport: '<Root>/outDbdSostCalibr' */
      GST_Y.outDbdSostCalibr = 0U;

      /* Outport: '<Root>/outNetCalibrateCmd' */
      GST_Y.outNetCalibrateCmd = 5U;

      /* During 'Vhod': '<S1>:1' */
      if (GST_Y.outNetNeural) {
        /* Transition: '<S1>:4' */
        GST_DW.is_c1_GST = GST_IN_DWS;

        /* Outport: '<Root>/outDbdSostCalibr' */
        /* Entry 'DWS': '<S1>:3' */
        GST_Y.outDbdSostCalibr = 1U;
      }
      break;

     default:
      GST_cikl();
      break;
    }
  }

  /* End of Chart: '<Root>/CalibrationGstMcm' */

  /* DataTypeConversion: '<Root>/Data Type Conversion3' incorporates:
   *  Inport: '<Root>/inMemDriveMin'
   */
  DataTypeConversion3 = GST_U.inMemDriveMin;

  /* DataTypeConversion: '<Root>/Data Type Conversion4' incorporates:
   *  Inport: '<Root>/inMemDriveMax'
   */
  DataTypeConversion4 = GST_U.inMemDriveMax;

  /* DataTypeConversion: '<Root>/Data Type Conversion6' incorporates:
   *  Inport: '<Root>/inMemRearMin'
   */
  DataTypeConversion6 = GST_U.inMemRearMin;

  /* DataTypeConversion: '<Root>/Data Type Conversion5' incorporates:
   *  Inport: '<Root>/inMemRearMax'
   */
  DataTypeConversion5 = GST_U.inMemRearMax;

  /* Chart: '<Root>/Check_C_N' incorporates:
   *  Inport: '<Root>/IinMemdUP'
   *  Inport: '<Root>/inBspNeutralU'
   *  Inport: '<Root>/inBspPWMDriveBreak'
   *  Inport: '<Root>/inBspPWMDriveShort'
   *  Inport: '<Root>/inBspPWMRearBreak'
   *  Inport: '<Root>/inBspPWMRearShort'
   *  Inport: '<Root>/inBspStopLEDBreak'
   *  Inport: '<Root>/inBspStopLEDShort'
   *  Inport: '<Root>/inExtFilterClogged'
   *  Inport: '<Root>/inExtJoystick'
   *  Inport: '<Root>/inMemDriveMax'
   *  Inport: '<Root>/inMemDriveMin'
   *  Inport: '<Root>/inMemRearMax'
   *  Inport: '<Root>/inMemRearMin'
   *  Inport: '<Root>/inMemdDOWN'
   *  Inport: '<Root>/inNetParking'
   *  Outport: '<Root>/outNetNeural'
   */
  if (GST_DW.temporalCounter_i1_c < 255U) {
    GST_DW.temporalCounter_i1_c++;
  }

  /* Gateway: Check_C_N */
  /* During: Check_C_N */
  if (GST_DW.is_active_c2_GST == 0U) {
    /* Entry: Check_C_N */
    GST_DW.is_active_c2_GST = 1U;

    /* Entry Internal: Check_C_N */
    /* Transition: '<S2>:539' */
    GST_DW.is_c2_GST = GST_IN_VHOD;

    /* Outport: '<Root>/outNetCtrlError' */
    /* Entry 'VHOD': '<S2>:524' */
    GST_Y.outNetCtrlError = 0U;
    GST_DW.bloking = false;
  } else {
    switch (GST_DW.is_c2_GST) {
     case GST_IN_ERROR:
      /* During 'ERROR': '<S2>:517' */
      if (GST_Y.outNetNeural) {
        /* Transition: '<S2>:536' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_ERROR1:
      /* During 'ERROR1': '<S2>:521' */
      if (GST_Y.outNetNeural || ((GST_U.inMemRearMax < GST_U.inMemRearMin) &&
           ((GST_U.inExtJoystick < GST_U.inMemRearMin) || (GST_U.inExtJoystick >
             GST_U.inMemDriveMin))) || ((GST_U.inMemRearMax > GST_U.inMemRearMin)
           && ((GST_U.inExtJoystick > GST_U.inMemRearMin) ||
               (GST_U.inExtJoystick < GST_U.inMemDriveMin)))) {
        /* Transition: '<S2>:533' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_ERROR2:
      /* During 'ERROR2': '<S2>:520' */
      if ((!GST_Y.outNetNeural) || (((GST_U.inExtJoystick <= GST_U.inMemDriveMin)
            && (GST_U.inMemRearMax < GST_U.inMemRearMin)) ||
           ((GST_U.inExtJoystick >= GST_U.inMemDriveMin) && (GST_U.inMemRearMax >
             GST_U.inMemRearMin)))) {
        /* Transition: '<S2>:567' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_ERROR3:
      /* During 'ERROR3': '<S2>:538' */
      if ((!GST_Y.outNetNeural) || (((GST_U.inExtJoystick >= GST_U.inMemRearMin)
            && (GST_U.inMemRearMax < GST_U.inMemRearMin)) ||
           ((GST_U.inExtJoystick <= GST_U.inMemRearMin) && (GST_U.inMemRearMax >
             GST_U.inMemRearMin)))) {
        /* Transition: '<S2>:564' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_STOYANKA:
      /* During 'STOYANKA': '<S2>:514' */
      if (GST_Y.outNetNeural || (!GST_U.inNetParking)) {
        /* Transition: '<S2>:561' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_Time:
      /* During 'Time': '<S2>:522' */
      if (GST_DW.temporalCounter_i1_c >= 10U) {
        /* Transition: '<S2>:537' */
        GST_DW.is_c2_GST = GST_IN_ERROR;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'ERROR': '<S2>:517' */
        GST_Y.outNetCtrlError |= 0x40;
        GST_DW.bloking = true;
      } else if ((GST_U.inMemRearMax < GST_U.inMemRearMin) &&
                 (GST_U.inExtJoystick >= GST_U.inMemRearMax)) {
        /* Transition: '<S2>:558' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_VHOD:
      {
        int32_T tmp;
        int32_T tmp_0;

        /* During 'VHOD': '<S2>:524' */
        tmp = GST_U.inMemDriveMin - GST_U.IinMemdUP;
        tmp_0 = GST_U.inMemDriveMin + GST_U.IinMemdUP;
        LogicalOperator3 = !GST_DW.CalibrOn;
        if ((((GST_U.inExtJoystick > tmp_0) && (GST_U.inMemRearMax <
               GST_U.inMemRearMin)) || ((GST_U.inExtJoystick < tmp) &&
              (GST_U.inMemRearMax > GST_U.inMemRearMin))) && LogicalOperator3 &&
            GST_Y.outNetNeural) {
          /* Transition: '<S2>:569' */
          GST_DW.is_c2_GST = GST_IN_time1;
          GST_DW.temporalCounter_i1_c = 0U;
        } else {
          int32_T tmp_1;
          int32_T tmp_2;
          tmp_1 = GST_U.inMemRearMin - GST_U.inMemdDOWN;
          tmp_2 = GST_U.inMemRearMin + GST_U.inMemdDOWN;
          if ((((GST_U.inMemRearMax < GST_U.inMemRearMin) &&
                (GST_U.inExtJoystick > tmp_2) && (GST_U.inExtJoystick < tmp)) ||
               ((GST_U.inMemRearMax > GST_U.inMemRearMin) &&
                (GST_U.inExtJoystick < tmp_1) && (GST_U.inExtJoystick > tmp_0)))
              && (!GST_Y.outNetNeural) && LogicalOperator3) {
            /* Transition: '<S2>:531' */
            GST_DW.is_c2_GST = GST_IN_time;
            GST_DW.temporalCounter_i1_c = 0U;
          } else if ((((GST_U.inMemRearMax < GST_U.inMemRearMin) &&
                       (GST_U.inExtJoystick < GST_U.inMemRearMax - 200)) ||
                      ((GST_U.inMemRearMax > GST_U.inMemRearMin) &&
                       (GST_U.inExtJoystick < GST_U.inMemDriveMax - 200))) &&
                     LogicalOperator3) {
            /* Transition: '<S2>:547' */
            GST_DW.is_c2_GST = GST_IN_Time;
            GST_DW.temporalCounter_i1_c = 0U;
          } else if (GST_Y.outNetNeural && (((GST_U.inExtJoystick < tmp_1) &&
                       (GST_U.inMemRearMax < GST_U.inMemRearMin)) ||
                      ((GST_U.inExtJoystick > tmp_2) && (GST_U.inMemRearMax >
                        GST_U.inMemRearMin))) && LogicalOperator3) {
            /* Transition: '<S2>:566' */
            GST_DW.is_c2_GST = GST_IN_time2;
            GST_DW.temporalCounter_i1_c = 0U;
          } else if (GST_U.inBspNeutralU) {
            /* Transition: '<S2>:549' */
            GST_DW.is_c2_GST = GST_IN_a2661;

            /* Outport: '<Root>/outNetCtrlError' */
            /* Entry 'a2661': '<S2>:545' */
            GST_Y.outNetCtrlError |= 0x01;
            GST_DW.bloking = true;
          } else if (GST_U.inBspPWMDriveBreak) {
            /* Transition: '<S2>:551' */
            GST_DW.is_c2_GST = GST_IN_a741;

            /* Outport: '<Root>/outNetCtrlError' */
            /* Entry 'a741': '<S2>:535' */
            GST_Y.outNetCtrlError |= 0x02;
            GST_DW.bloking = true;
          } else if (GST_U.inBspPWMRearBreak) {
            /* Transition: '<S2>:565' */
            GST_DW.is_c2_GST = GST_IN_a4216;

            /* Outport: '<Root>/outNetCtrlError' */
            /* Entry 'a4216': '<S2>:529' */
            GST_Y.outNetCtrlError |= 0x04;
            GST_DW.bloking = true;
          } else if (GST_U.inBspStopLEDBreak) {
            /* Transition: '<S2>:550' */
            GST_DW.is_c2_GST = GST_IN_a880;

            /* Outport: '<Root>/outNetCtrlError' */
            /* Entry 'a880': '<S2>:526' */
            GST_Y.outNetCtrlError |= 0x08;
          } else if (GST_U.inExtFilterClogged) {
            /* Transition: '<S2>:560' */
            GST_DW.is_c2_GST = GST_IN_a3359;

            /* Outport: '<Root>/outNetCtrlError' */
            /* Entry 'a3359': '<S2>:552' */
            GST_Y.outNetCtrlError |= 0x10;
          } else if (GST_U.inBspPWMDriveShort) {
            /* Transition: '<S2>:534' */
            GST_DW.is_c2_GST = GST_IN_inBspPWMDriveShort;

            /* Outport: '<Root>/outNetCtrlError' */
            /* Entry 'inBspPWMDriveShort': '<S2>:525' */
            GST_Y.outNetCtrlError |= 0x0400;
            GST_DW.bloking = true;
          } else if (GST_U.inBspPWMRearShort) {
            /* Transition: '<S2>:530' */
            GST_DW.is_c2_GST = GST_IN_inBspPWMRearShort;

            /* Outport: '<Root>/outNetCtrlError' */
            /* Entry 'inBspPWMRearShort': '<S2>:523' */
            GST_Y.outNetCtrlError |= 0x0800;
            GST_DW.bloking = true;
          } else if (GST_U.inBspStopLEDShort) {
            /* Transition: '<S2>:555' */
            GST_DW.is_c2_GST = GST_IN_inBspStopLEDShort;

            /* Outport: '<Root>/outNetCtrlError' */
            /* Entry 'inBspStopLEDShort': '<S2>:516' */
            GST_Y.outNetCtrlError |= 0x010000;
          } else if (((GST_U.inMemDriveMax == 0) || (GST_U.inMemDriveMin == 0) ||
                      (GST_U.inMemRearMin == 0) || (GST_U.inMemRearMax == 0)) &&
                     LogicalOperator3) {
            /* Transition: '<S2>:527' */
            GST_DW.is_c2_GST = GST_IN_inCalibrBad;

            /* Outport: '<Root>/outNetCtrlError' */
            /* Entry 'inCalibrBad': '<S2>:515' */
            GST_Y.outNetCtrlError |= 0x020000;
            GST_DW.bloking = true;
          } else if (((((GST_U.inExtJoystick < GST_U.inMemRearMin) ||
                        (GST_U.inExtJoystick > GST_U.inMemDriveMin)) &&
                       (GST_U.inMemRearMax < GST_U.inMemRearMin)) ||
                      (((GST_U.inExtJoystick > GST_U.inMemRearMin) ||
                        (GST_U.inExtJoystick < GST_U.inMemDriveMin)) &&
                       (GST_U.inMemRearMax > GST_U.inMemRearMin))) &&
                     GST_U.inNetParking && LogicalOperator3) {
            /* Transition: '<S2>:556' */
            GST_DW.is_c2_GST = GST_IN_STOYANKA;

            /* Outport: '<Root>/outNetCtrlError' */
            /* Entry 'STOYANKA': '<S2>:514' */
            GST_Y.outNetCtrlError |= 0x040000;
            GST_DW.bloking = true;
          }
        }
      }
      break;

     case GST_IN_a2661:
      /* During 'a2661': '<S2>:545' */
      if (!GST_U.inBspNeutralU) {
        /* Transition: '<S2>:548' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_a3359:
      /* During 'a3359': '<S2>:552' */
      if (!GST_U.inExtFilterClogged) {
        /* Transition: '<S2>:553' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_a4216:
      /* During 'a4216': '<S2>:529' */
      if (!GST_U.inBspPWMRearBreak) {
        /* Transition: '<S2>:559' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_a741:
      /* During 'a741': '<S2>:535' */
      if (!GST_U.inBspPWMDriveBreak) {
        /* Transition: '<S2>:546' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_a880:
      /* During 'a880': '<S2>:526' */
      if (!GST_U.inBspStopLEDBreak) {
        /* Transition: '<S2>:544' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_inBspPWMDriveShort:
      /* During 'inBspPWMDriveShort': '<S2>:525' */
      if (!GST_U.inBspPWMDriveShort) {
        /* Transition: '<S2>:541' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_inBspPWMRearShort:
      /* During 'inBspPWMRearShort': '<S2>:523' */
      if (!GST_U.inBspPWMRearShort) {
        /* Transition: '<S2>:554' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_inBspStopLEDShort:
      /* During 'inBspStopLEDShort': '<S2>:516' */
      if (!GST_U.inBspStopLEDShort) {
        /* Transition: '<S2>:528' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_inCalibrBad:
      /* During 'inCalibrBad': '<S2>:515' */
      if ((GST_U.inMemDriveMax > 0) && (GST_U.inMemDriveMin > 0) &&
          (GST_U.inMemRearMin > 0) && (GST_U.inMemRearMax > 0) &&
          GST_DW.CalibrOn) {
        /* Transition: '<S2>:543' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_time:
      /* During 'time': '<S2>:518' */
      if (GST_DW.temporalCounter_i1_c >= 200U) {
        /* Transition: '<S2>:532' */
        GST_DW.is_c2_GST = GST_IN_ERROR1;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'ERROR1': '<S2>:521' */
        GST_Y.outNetCtrlError |= 0x80;
        GST_DW.bloking = true;
      } else if (GST_Y.outNetNeural || ((GST_U.inMemRearMax < GST_U.inMemRearMin)
                  && ((GST_U.inExtJoystick < GST_U.inMemRearMin) ||
                      (GST_U.inExtJoystick > GST_U.inMemDriveMin))) ||
                 ((GST_U.inMemRearMax > GST_U.inMemRearMin) &&
                  ((GST_U.inExtJoystick > GST_U.inMemRearMin) ||
                   (GST_U.inExtJoystick < GST_U.inMemDriveMin)))) {
        /* Transition: '<S2>:540' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     case GST_IN_time1:
      /* During 'time1': '<S2>:519' */
      if (GST_DW.temporalCounter_i1_c >= 200U) {
        /* Transition: '<S2>:563' */
        GST_DW.is_c2_GST = GST_IN_ERROR2;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'ERROR2': '<S2>:520' */
        GST_Y.outNetCtrlError |= 0x0100;
        GST_DW.bloking = true;
      } else if ((!GST_Y.outNetNeural) || (((GST_U.inExtJoystick <=
                    GST_U.inMemDriveMin) && (GST_U.inMemRearMax <
                    GST_U.inMemRearMin)) || ((GST_U.inExtJoystick >=
                    GST_U.inMemDriveMin) && (GST_U.inMemRearMax >
                    GST_U.inMemRearMin)))) {
        /* Transition: '<S2>:542' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;

     default:
      /* During 'time2': '<S2>:557' */
      if (GST_DW.temporalCounter_i1_c >= 200U) {
        /* Transition: '<S2>:568' */
        GST_DW.is_c2_GST = GST_IN_ERROR3;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'ERROR3': '<S2>:538' */
        GST_Y.outNetCtrlError |= 0x0200;
        GST_DW.bloking = true;
      } else if ((!GST_Y.outNetNeural) || (((GST_U.inExtJoystick >=
                    GST_U.inMemRearMin) && (GST_U.inMemRearMax <
                    GST_U.inMemRearMin)) || ((GST_U.inExtJoystick <=
                    GST_U.inMemRearMin) && (GST_U.inMemRearMax >
                    GST_U.inMemRearMin)))) {
        /* Transition: '<S2>:562' */
        GST_DW.is_c2_GST = GST_IN_VHOD;

        /* Outport: '<Root>/outNetCtrlError' */
        /* Entry 'VHOD': '<S2>:524' */
        GST_Y.outNetCtrlError = 0U;
        GST_DW.bloking = false;
      }
      break;
    }
  }

  /* End of Chart: '<Root>/Check_C_N' */

  /* Chart: '<Root>/Time1' */
  if (GST_DW.temporalCounter_i1_g < 127U) {
    GST_DW.temporalCounter_i1_g++;
  }

  /* Gateway: Time1 */
  /* During: Time1 */
  if (GST_DW.is_active_c7_GST == 0U) {
    /* Entry: Time1 */
    GST_DW.is_active_c7_GST = 1U;

    /* Entry Internal: Time1 */
    /* Transition: '<S21>:2' */
    GST_DW.is_c7_GST = GST_IN_Vhod_k;

    /* Entry 'Vhod': '<S21>:1' */
    GST_DW.Sign = false;
  } else {
    switch (GST_DW.is_c7_GST) {
     case GST_IN_Time_2:
      /* During 'Time_2': '<S21>:8' */
      if (GST_DW.temporalCounter_i1_g >= 100U) {
        /* Transition: '<S21>:10' */
        GST_DW.is_c7_GST = GST_IN_Vhod_k;

        /* Entry 'Vhod': '<S21>:1' */
        GST_DW.Sign = false;
      }
      break;

     case GST_IN_Vhod_k:
      GST_DW.Sign = false;

      /* During 'Vhod': '<S21>:1' */
      if (GST_DW.bloking) {
        /* Transition: '<S21>:4' */
        GST_DW.is_c7_GST = GST_IN_Vihod_n;

        /* Entry 'Vihod': '<S21>:3' */
        GST_DW.Sign = true;
      }
      break;

     default:
      GST_DW.Sign = true;

      /* During 'Vihod': '<S21>:3' */
      if (!GST_DW.bloking) {
        /* Transition: '<S21>:9' */
        GST_DW.is_c7_GST = GST_IN_Time_2;
        GST_DW.temporalCounter_i1_g = 0U;
      }
      break;
    }
  }

  /* End of Chart: '<Root>/Time1' */

  /* Logic: '<Root>/Logical Operator1' */
  LogicalOperator3 = !GST_DW.Sign;

  /* Logic: '<Root>/Logical Operator' incorporates:
   *  Inport: '<Root>/inMemCalibrateOk'
   *  RelationalOperator: '<S15>/Compare'
   */
  LogicalOperator = (LogicalOperator3 && (!GST_DW.CalibrOn) &&
                     GST_U.inMemCalibrateOk);

  /* RelationalOperator: '<S5>/Compare' incorporates:
   *  Constant: '<S5>/Constant'
   *  Inport: '<Root>/inDieselRate'
   */
  Compare_a = (GST_U.inDieselRate > 500);

  /* DataTypeConversion: '<Root>/Data Type Conversion9' incorporates:
   *  Inport: '<Root>/inExtRearI'
   */
  GST_DW.DataTypeConversion9 = GST_U.inExtRearI;

  /* DataTypeConversion: '<Root>/Data Type Conversion10' incorporates:
   *  Inport: '<Root>/inExtDriveI'
   */
  GST_DW.DataTypeConversion10 = GST_U.inExtDriveI;

  /* DataTypeConversion: '<Root>/Data Type Conversion12' incorporates:
   *  Inport: '<Root>/inComplectDriveIMin'
   */
  GST_DW.DataTypeConversion12 = (uint16_T)GST_U.inComplectDriveIMin;

  /* DataTypeConversion: '<Root>/Data Type Conversion7' incorporates:
   *  Inport: '<Root>/inComplectRearIMin'
   */
  GST_DW.DataTypeConversion7 = (uint16_T)GST_U.inComplectRearIMin;

  /* Chart: '<Root>/Control_GST' */
  if (GST_DW.temporalCounter_i1_i < 3U) {
    GST_DW.temporalCounter_i1_i++;
  }

  if (GST_DW.temporalCounter_i2 < 15U) {
    GST_DW.temporalCounter_i2++;
  }

  /* Gateway: Control_GST */
  /* During: Control_GST */
  if (GST_DW.is_active_c3_GST == 0U) {
    /* Entry: Control_GST */
    GST_DW.is_active_c3_GST = 1U;

    /* Entry Internal: Control_GST */
    /* Entry Internal 'Zadanie': '<S17>:240' */
    /* Entry Internal 'Znachenie_zadania': '<S17>:247' */
    /* Transition: '<S17>:261' */
    GST_DW.is_Znachenie_zadania = GST_IN_Vhod_gw;

    /* Entry 'Vhod': '<S17>:257' */
    GST_DW.Lock_PrF = 0;
    GST_DW.Lock_PrB = 0;

    /* Entry Internal 'Napravlenie_peremeshenia': '<S17>:236' */
    /* Transition: '<S17>:248' */
    GST_DW.is_Napravlenie_peremeshenia = GST_IN_Napr;

    /* Entry 'Napr': '<S17>:237' */
    GST_DW.d = 0;
    GST_DW.BACK_GST = false;

    /* Entry Internal 'Procenty': '<S17>:239' */
    /* Transition: '<S17>:266' */
    GST_DW.is_Procenty = GST_IN_Vhod_g;

    /* Entry 'Vhod': '<S17>:252' */
    GST_DW.Lock_Pr = 0;

    /* Outport: '<Root>/outNetMode' */
    GST_Y.outNetMode = 3U;

    /* Entry Internal 'Neytral': '<S17>:254' */
    /* Transition: '<S17>:233' */
    GST_DW.is_Neytral = GST_IN_NO;

    /* Entry 'NO': '<S17>:232' */
  } else {
    GST_Zadanie(&DataTypeConversion3, &DataTypeConversion4, &DataTypeConversion6,
                &DataTypeConversion5, &LogicalOperator, &Compare_a);
  }

  /* End of Chart: '<Root>/Control_GST' */

  /* Chart: '<Root>/Time' */
  if (GST_DW.temporalCounter_i1_m < 255U) {
    GST_DW.temporalCounter_i1_m++;
  }

  /* Gateway: Time */
  /* During: Time */
  if (GST_DW.is_active_c4_GST == 0U) {
    /* Entry: Time */
    GST_DW.is_active_c4_GST = 1U;

    /* Entry Internal: Time */
    /* Transition: '<S20>:2' */
    GST_DW.is_c4_GST = GST_IN_Vhod_k;

    /* Outport: '<Root>/outExtStopLED' */
    /* Entry 'Vhod': '<S20>:1' */
    GST_Y.outExtStopLED = false;
  } else {
    switch (GST_DW.is_c4_GST) {
     case GST_IN_Time_2:
      /* During 'Time_2': '<S20>:8' */
      if (GST_DW.temporalCounter_i1_m >= 200U) {
        /* Transition: '<S20>:10' */
        GST_DW.is_c4_GST = GST_IN_Vhod_k;

        /* Outport: '<Root>/outExtStopLED' */
        /* Entry 'Vhod': '<S20>:1' */
        GST_Y.outExtStopLED = false;
      } else if (GST_DW.BACK_GST) {
        /* Transition: '<S20>:13' */
        GST_DW.is_c4_GST = GST_IN_Vihod_n;

        /* Outport: '<Root>/outExtStopLED' */
        /* Entry 'Vihod': '<S20>:3' */
        GST_Y.outExtStopLED = true;
      }
      break;

     case GST_IN_Vhod_k:
      /* Outport: '<Root>/outExtStopLED' */
      GST_Y.outExtStopLED = false;

      /* During 'Vhod': '<S20>:1' */
      if (GST_DW.BACK_GST) {
        /* Transition: '<S20>:4' */
        GST_DW.is_c4_GST = GST_IN_Vihod_n;

        /* Outport: '<Root>/outExtStopLED' */
        /* Entry 'Vihod': '<S20>:3' */
        GST_Y.outExtStopLED = true;
      }
      break;

     default:
      /* Outport: '<Root>/outExtStopLED' */
      GST_Y.outExtStopLED = true;

      /* During 'Vihod': '<S20>:3' */
      if (!GST_DW.BACK_GST) {
        /* Transition: '<S20>:9' */
        GST_DW.is_c4_GST = GST_IN_Time_2;
        GST_DW.temporalCounter_i1_m = 0U;
      }
      break;
    }
  }

  /* End of Chart: '<Root>/Time' */

  /* Gain: '<S19>/Gain' incorporates:
   *  RateLimiter: '<S18>/A5'
   */
  rtb_A5 = 1717986918LL * GST_DW.Lock_PrF;

  /* RateLimiter: '<S19>/A5' incorporates:
   *  RateLimiter: '<S18>/A5'
   */
  if ((rtb_A5 >= 0LL) && (GST_DW.PrevY <= 0LL)) {
    if (rtb_A5 > GST_DW.PrevY + 8589934592LL) {
      rtb_A5 = GST_DW.PrevY + 8589934592LL;
    }
  } else if ((rtb_A5 < 0LL) && (GST_DW.PrevY > 0LL)) {
    if (rtb_A5 < GST_DW.PrevY + -17179869184000LL) {
      rtb_A5 = GST_DW.PrevY + -17179869184000LL;
    }
  } else if (rtb_A5 - GST_DW.PrevY < -17179869184000LL) {
    rtb_A5 = GST_DW.PrevY + -17179869184000LL;
  } else if (rtb_A5 - GST_DW.PrevY > 8589934592LL) {
    rtb_A5 = GST_DW.PrevY + 8589934592LL;
  }

  GST_DW.PrevY = rtb_A5;

  /* End of RateLimiter: '<S19>/A5' */

  /* DataTypeConversion: '<Root>/Data Type Conversion8' incorporates:
   *  Inport: '<Root>/inComplectDriveIMax'
   */
  DataTypeConversion3 = GST_U.inComplectDriveIMax;

  /* Sum: '<S19>/Sum1' incorporates:
   *  Constant: '<S19>/Constant'
   *  Inport: '<Root>/inComplectDriveIMax'
   *  Product: '<S19>/Divide'
   *  Product: '<S19>/Product5'
   *  RateLimiter: '<S18>/A5'
   *  Sum: '<S19>/Sum'
   */
  DataTypeConversion4 = (int32_T)mul_s64_loSR(div_nde_s32_floor
    (GST_U.inComplectDriveIMax - GST_DW.DataTypeConversion12, 100), rtb_A5,
    34ULL) + GST_DW.DataTypeConversion12;

  /* Switch: '<S24>/Switch2' incorporates:
   *  Inport: '<Root>/inComplectDriveIMax'
   *  RelationalOperator: '<S24>/LowerRelop1'
   */
  if (DataTypeConversion4 <= GST_U.inComplectDriveIMax) {
    /* Switch: '<S24>/Switch' incorporates:
     *  RelationalOperator: '<S24>/UpperRelop'
     */
    if (DataTypeConversion4 < GST_DW.DataTypeConversion12) {
      DataTypeConversion3 = GST_DW.DataTypeConversion12;
    } else {
      DataTypeConversion3 = DataTypeConversion4;
    }

    /* End of Switch: '<S24>/Switch' */
  }

  /* End of Switch: '<S24>/Switch2' */

  /* RelationalOperator: '<S16>/Compare' incorporates:
   *  Outport: '<Root>/outNetNeural'
   */
  LogicalOperator = !GST_Y.outNetNeural;

  /* Outport: '<Root>/outExtPWMDrive' incorporates:
   *  DataTypeConversion: '<Root>/Data Type Conversion'
   *  Product: '<Root>/Product1'
   *  Product: '<Root>/Product3'
   *  Product: '<S19>/Product6'
   *  RateLimiter: '<S18>/A5'
   *  RelationalOperator: '<S23>/Compare'
   */
  GST_Y.outExtPWMDrive = (int16_T)((rtb_A5 != 0LL ? DataTypeConversion3 : 0) *
    (LogicalOperator ? Compare_a ? (int32_T)LogicalOperator3 : 0 : 0));

  /* DataTypeConversion: '<Root>/Data Type Conversion11' incorporates:
   *  Inport: '<Root>/inComplectRearIMax'
   */
  DataTypeConversion3 = GST_U.inComplectRearIMax;

  /* Gain: '<S18>/Gain' incorporates:
   *  RateLimiter: '<S18>/A5'
   */
  rtb_A5 = 1717986918LL * GST_DW.Lock_PrB;

  /* RateLimiter: '<S18>/A5' */
  if ((rtb_A5 >= 0LL) && (GST_DW.PrevY_d <= 0LL)) {
    if (rtb_A5 > GST_DW.PrevY_d + 8589934592LL) {
      rtb_A5 = GST_DW.PrevY_d + 8589934592LL;
    }
  } else if ((rtb_A5 < 0LL) && (GST_DW.PrevY_d > 0LL)) {
    if (rtb_A5 < GST_DW.PrevY_d + -17179869184000LL) {
      rtb_A5 = GST_DW.PrevY_d + -17179869184000LL;
    }
  } else if (rtb_A5 - GST_DW.PrevY_d < -17179869184000LL) {
    rtb_A5 = GST_DW.PrevY_d + -17179869184000LL;
  } else if (rtb_A5 - GST_DW.PrevY_d > 8589934592LL) {
    rtb_A5 = GST_DW.PrevY_d + 8589934592LL;
  }

  GST_DW.PrevY_d = rtb_A5;

  /* End of RateLimiter: '<S18>/A5' */

  /* Sum: '<S18>/Sum1' incorporates:
   *  Constant: '<S18>/Constant'
   *  Inport: '<Root>/inComplectRearIMax'
   *  Product: '<S18>/Divide'
   *  Product: '<S18>/Product5'
   *  RateLimiter: '<S18>/A5'
   *  Sum: '<S18>/Sum'
   */
  DataTypeConversion4 = (int32_T)mul_s64_loSR(div_nde_s32_floor
    (GST_U.inComplectRearIMax - GST_DW.DataTypeConversion7, 100), rtb_A5, 34ULL)
    + GST_DW.DataTypeConversion7;

  /* Switch: '<S22>/Switch2' incorporates:
   *  Inport: '<Root>/inComplectRearIMax'
   *  RelationalOperator: '<S22>/LowerRelop1'
   */
  if (DataTypeConversion4 <= GST_U.inComplectRearIMax) {
    /* Switch: '<S22>/Switch' incorporates:
     *  RelationalOperator: '<S22>/UpperRelop'
     */
    if (DataTypeConversion4 < GST_DW.DataTypeConversion7) {
      DataTypeConversion3 = GST_DW.DataTypeConversion7;
    } else {
      DataTypeConversion3 = DataTypeConversion4;
    }

    /* End of Switch: '<S22>/Switch' */
  }

  /* End of Switch: '<S22>/Switch2' */

  /* Outport: '<Root>/outExtPWMRear' incorporates:
   *  Constant: '<S18>/Constant1'
   *  DataTypeConversion: '<Root>/Data Type Conversion1'
   *  Product: '<Root>/Product2'
   *  Product: '<Root>/Product4'
   *  Product: '<S18>/Product6'
   *  RateLimiter: '<S18>/A5'
   *  RelationalOperator: '<S18>/Less Than'
   */
  GST_Y.outExtPWMRear = (int16_T)((rtb_A5 >> 2 != 0LL ? DataTypeConversion3 : 0)
    * (LogicalOperator ? Compare_a ? (int32_T)LogicalOperator3 : 0 : 0));

  /* Outport: '<Root>/outNetDriveMin' incorporates:
   *  DataTypeConversion: '<Root>/Data Type Conversion13'
   */
  GST_Y.outNetDriveMin = (int16_T)GST_DW.A;

  /* Outport: '<Root>/outNetDriveMax' incorporates:
   *  DataTypeConversion: '<Root>/Data Type Conversion14'
   */
  GST_Y.outNetDriveMax = (int16_T)GST_DW.B;

  /* Outport: '<Root>/outNetRearMin' incorporates:
   *  DataTypeConversion: '<Root>/Data Type Conversion15'
   */
  GST_Y.outNetRearMin = (int16_T)GST_DW.C;

  /* Outport: '<Root>/outNetRearMax' incorporates:
   *  DataTypeConversion: '<Root>/Data Type Conversion16'
   */
  GST_Y.outNetRearMax = (int16_T)GST_DW.D;

  /* Outport: '<Root>/outNetCalibrateAllow' incorporates:
   *  Logic: '<Root>/Logical Operator4'
   *  Outport: '<Root>/outNetNeural'
   */
  GST_Y.outNetCalibrateAllow = (GST_Y.outNetNeural && rtb_Compare_e);
}

/* Model initialize function */
void GST_initialize(void)
{
  /* (no initialization code required) */
}

/* Model terminate function */
void GST_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
