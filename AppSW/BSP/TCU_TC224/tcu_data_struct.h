/*
 * tcu_data_struct.h
 *
 *  Created on: 14 июн. 2022 г.
 *      Author: 038070
 */

#ifndef APPSW_BSP_TCU_TC224_TCU_DATA_STRUCT_H_
#define APPSW_BSP_TCU_TC224_TCU_DATA_STRUCT_H_

#include <stdint.h>

#define PU_AI_NUMBER   AI_TOTAL
#define PU_NI_NUMBER   0
#define PU_DI_NUMBER   DI_VADC_TOTAL
#define PU_PWM_NUMBER  PWM_TOTAL
#define PU_DO_NUMBER   (CTRL_2_34_5V_FUSE1+1)
typedef struct
{
    struct
    {
        struct                              /* Current inputs */
        {
            uint16_t    val;                /* Value in mA */
            int16_t     offset;             /* Offset in mA */
            uint16_t    gain;               /* Value = value*gain/1000 */
            uint8_t     status;
        }ai[PU_AI_NUMBER];
        struct                              /* Counting inputs */
        {
            uint16_t    vadc;
            uint16_t    freq;
            uint16_t    dtc;
            uint8_t     cntr;
            uint8_t     status;
        }ni[PU_NI_NUMBER];
        struct                              /* Discrete inputs */
        {
            uint8_t     val;                /* Value 00-off, 01-on, 10, 11 - not valid  */
            uint8_t     status;
        }di[PU_DI_NUMBER];
#if DI_MUX_TOTAL <= 16
        uint16_t di_mux;
#elif DI_MUX_TOTAL <= 32
        uint32_t di_mux;
#elif DI_MUX_TOTAL <= 64
        uint64_t di_mux;
#else
#error: Too mutch di mux inputs
#endif
    }inputs;
    struct
    {
        struct                              /* PWM outputs */
        {
            uint16_t    setpoint;
            uint16_t    feedback;
            uint8_t     mode;
            uint8_t     status;
        }pwm[PU_PWM_NUMBER];
        struct                              /* Low side driver */
        {
            uint8_t     setpoint;
            uint16_t    feedback;
            uint8_t     mode;
            uint8_t     status;
        }dout[PU_DO_NUMBER];
    }outputs;
}tcu_data_t;
#define CALIBRATION__PADD   3
typedef struct
{
    uint16_t    d_max;
    uint16_t    r_min;
    uint16_t    d_zero;
    uint16_t    r_zero;
    uint16_t    pwm_curr_min;
    uint16_t    pwm_curr_max;
    uint16_t    pwm_freq;
    uint16_t    accel_rate;
    uint16_t    deaccel_rate;
    uint8_t     pwm_mode;
    uint8_t     status;
}tcu_calibration_t;
typedef struct
{
    union
    {
        tcu_calibration_t data;
        uint8_t buffer[sizeof(tcu_calibration_t)];
    };
}tcu_calibration_table_t;
typedef struct
{
  bool      cmd_connect;
  // ручник
  uint8_t 	parking;
  // старт стоп калибровки
  uint8_t 	startstop;
  uint8_t 	complect;
  uint8_t 	complectGst;
  uint8_t 	speed;
  uint16_t	diesel;
  struct
  {
      uint16_t  rpm;
      bool      connect;
  }j1939_diesel;
}tcu_command_t;

typedef struct
{
	uint8_t       clbr_on;
	uint8_t       clbr_cmd;
	uint8_t       neutral;
	uint8_t       direction;
	uint16_t      joystick;
	tcu_calibration_t*  calibration;
}tcu_control_t;

extern tcu_data_t tcu_data;
extern tcu_calibration_t tcu_calibration;
extern tcu_control_t tcu_control;
extern tcu_command_t tcu_command;
extern const tcu_calibration_t tcu_calibration_default;
#endif /* APPSW_BSP_TCU_TC224_TCU_DATA_STRUCT_H_ */
