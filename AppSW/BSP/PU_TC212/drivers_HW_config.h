/*
 * drivers_HW_config.h
 *
 *  Created on: 26 дек. 2019 г.
 *      Author: 038070
 */

#ifndef APPSW_CONFIG_DRIVERS_HW_CONFIG_H_
#define APPSW_CONFIG_DRIVERS_HW_CONFIG_H_

#include "applicationconfig.h"

/***************************************************************************************/
#define CCU60_TIME          (100.0e-6)  /* VADC scan time in uS */
#define VADC_RESOLUTION     (4095)
#define VADC_REF_VOLTAGE    (5.0)
#define MUX_CN              (8)
#define PWM_RESOL           (1000)
#define GTM_PWM_CLK         IFXGTM_CMU_CLKEN_FXCLK
/***************************************************************************************
 * X macros for creating a list of UARTs controls
 *
 *                  UART_X      Module              Baud        RxPin                       TxPin                       RxCallBack          TxCallback
 */

#define UART_XLIST(uart_xmacro) \
        uart_xmacro(UART_0,     &MODULE_ASCLIN0,    115200,     &IfxAsclin0_RXD_P34_2_IN,   &IfxAsclin0_TX_P34_1_OUT,   uart0RxCallback,    uart0TxCallback,    uart0ErrCallBack) \

#define UART_0_RX_BUFFER_SIZE 256       /* Must be 2^n */
#define UART_1_RX_BUFFER_SIZE 256       /* Must be 2^n */
/***************************************************************************************
 * X macros for creating a list of CAN controls
 *
 *                 	CAN_XX  Module 			Node					Speed		Pin_Rx							Pin_Tx 							rxCallBack
 */

#define CAN_XLIST(can_xmacro) \
		can_xmacro(CAN_0, 	&MODULE_CAN, 	IfxMultican_NodeId_0, 	500000,		&IfxMultican_RXD0A_P02_1_IN,	&IfxMultican_TXD0_P02_0_OUT,   	can0RxCallback)\
/***************************************************************************************
 * X macros for creating a list of DO controls
 *
 *                 	DO_XX  	Port 			Pin 	Inversion
 */
#define DO_XLIST(do_xmacro) \
        do_xmacro(  LED_DIM_EN, &MODULE_P14,    6,      0) \
		do_xmacro(	LED_1, 		&MODULE_P33,	10,		0) \
		do_xmacro(	LED_2, 		&MODULE_P33,	9,		0) \
		do_xmacro(	LED_3, 		&MODULE_P33,	8,		0) \
		do_xmacro(	LED_4, 		&MODULE_P33,	7,		0) \
		do_xmacro(	LED_5, 		&MODULE_P33,	6,		0) \
		do_xmacro(	LED_6, 		&MODULE_P33,	5,		0) \
\
        do_xmacro(  CTRL1_01,   &MODULE_P11,    2,      0) \
        do_xmacro(  CTRL1_02,   &MODULE_P11,    3,      0) \
        do_xmacro(  CTRL1_03,   &MODULE_P11,    6,      0) \
        do_xmacro(  CTRL1_04,   &MODULE_P11,    9,      0) \
        do_xmacro(  CTRL1_05,   &MODULE_P11,    10,     0) \
        do_xmacro(  CTRL1_06,   &MODULE_P11,    11,     0) \
        do_xmacro(  CTRL1_07,   &MODULE_P11,    12,     0) \
        do_xmacro(  CTRL1_08,   &MODULE_P15,    0,      0) \
        do_xmacro(  CTRL1_09,   &MODULE_P23,    1,      0) \
        do_xmacro(  CTRL1_15,   &MODULE_P15,    1,      0) \
        do_xmacro(  CTRL1_16,   &MODULE_P02,    3,      0) \
        do_xmacro(  CTRL1_17,   &MODULE_P20,    14,     0) \
        do_xmacro(  CTRL1_18,   &MODULE_P14,    0,      0) \
        do_xmacro(  CTRL1_23,   &MODULE_P14,    1,      0) \
\
		do_xmacro(	MUX_CTRLA_DO, 	&MODULE_P02,	6,		0) \
		do_xmacro(	MUX_CTRLB_DO, 	&MODULE_P02,	7,		0) \
		do_xmacro(	MUX_CTRLC_DO, 	&MODULE_P02,	8,		0)
/***************************************************************************************
 * X macros for creating a list of AI controls
 *
 *                 	AI  			                ADC				Function
 */
#define AI_XLIST(ai_xmacro) \
		ai_xmacro(U6_1_12,                  &vadc_samples[0][6],     AI_U6V,    100) \
		ai_xmacro(ADI_1_10,                 &vadc_samples[0][8],     AI_DI,     100) \
		ai_xmacro(ADI_1_11,                 &vadc_samples[0][9],     AI_DI,     100) \
        ai_xmacro(ADI_1_19,                 &vadc_samples[0][10],    AI_DI,     100)
/***************************************************************************************
 * X macros for creating a list of PWM controls
 *
 *                  PWM             Pin                                 Frequency
 */
#define PWM_XLIST(pwm_xmacro) \
        pwm_xmacro( PWM_00,         &IfxGtm_TOM0_4_TOUT57_P21_6_OUT,   200,    NULL)
/***************************************************************************************
 * X macros for creating a list of DI mux controls
 *
 *                     Name                 Mux  Channel
 */
#define DI_MUX_XLIST(di_mux_xmacro) \
        di_mux_xmacro( STCTRL1_01,         0,   0) \
        di_mux_xmacro( STCTRL1_02,         0,   1) \
        di_mux_xmacro( STCTRL1_03,         0,   2) \
        di_mux_xmacro( STCTRL1_04,         0,   3) \
        di_mux_xmacro( STCTRL1_05,         0,   4) \
        di_mux_xmacro( STCTRL1_06,         0,   5) \
        di_mux_xmacro( STCTRL1_07,         0,   6) \
        di_mux_xmacro( STCTRL1_08,         0,   7) \
        di_mux_xmacro( STCTRL1_09,         1,   0) \
        di_mux_xmacro( STCTRL1_15,         1,   1) \
        di_mux_xmacro( STCTRL1_16,         1,   2) \
        di_mux_xmacro( STCTRL1_17,         1,   3) \
        di_mux_xmacro( STCTRL1_18,         1,   4) \
        di_mux_xmacro( STCTRL1_23,         1,   5)
/***************************************************************************************
 * X macros for creating a list of DI mux controls
 *
 *                     Name             AI_ndx      Theshold    Hysteresis
 */
#define DI_VADC_XLIST(di_vadc_xmacro) \
        di_vadc_xmacro( DI_1_10,         ADI_1_10,   2.5,       25.0) \
        di_vadc_xmacro( DI_1_11,         ADI_1_11,   2.5,       25.0) \
        di_vadc_xmacro( DI_1_19,         ADI_1_19,   2.5,       25.0)
/***************************************************************************************
 * X macros for creating a list of DMUX
 *
 *                     MUX           Port         Pin
 */
#define DMUX_XLIST(dmux_xmacro) \
        dmux_xmacro( DMUX_0,         &MODULE_P40, 11) \
        dmux_xmacro( DMUX_1,         &MODULE_P41, 0)

#define CHANNEL_CONFIG \
		{{CH_OFF},{CH_OFF},{CH_OFF},{CH_OFF},{CH_OFF},{CH_OFF},{CH_SCAN},{CH_OFF},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_OFF}}, \
		{{CH_OFF},{CH_OFF},{CH_OFF},{CH_OFF},{CH_OFF},{CH_OFF},{CH_OFF},{CH_OFF},{CH_OFF},{CH_OFF},{CH_OFF},{CH_OFF}},

/***************************************************************************************
 * KeyBoard
 */
#define KBD_ROW_XLIST(kbd_row_xmacro) \
        kbd_row_xmacro(  KBD_ROW_1,      &MODULE_P41,    1) \
        kbd_row_xmacro(  KBD_ROW_2,      &MODULE_P41,    2) \
        kbd_row_xmacro(  KBD_ROW_3,      &MODULE_P41,    3) \
        kbd_row_xmacro(  KBD_ROW_4,      &MODULE_P41,    4) \
        kbd_row_xmacro(  KBD_ROW_5,      &MODULE_P41,    5) \
        kbd_row_xmacro(  KBD_ROW_6,      &MODULE_P41,    6)

#define KBD_COLUMN_XLIST(kbd_column_xmacro) \
        kbd_column_xmacro(  KBD_COL_1,      &MODULE_P20,    8) \
        kbd_column_xmacro(  KBD_COL_2,      &MODULE_P20,    9) \
        kbd_column_xmacro(  KBD_COL_3,      &MODULE_P20,    11) \
        kbd_column_xmacro(  KBD_COL_4,      &MODULE_P20,    12) \
        kbd_column_xmacro(  KBD_COL_5,      &MODULE_P20,    13)

#endif /* APPSW_CONFIG_DRIVERS_HW_CONFIG_H_ */
