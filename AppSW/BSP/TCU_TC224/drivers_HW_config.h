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
#define ADC_2V5_REF         (2.5f)      /* Ref 2.5 Volt */
#define VADC_RESOLUTION     (4095)
#define VADC_REF_VOLTAGE    (5.0)
#define MUX_CN              (8)
#define PWM_RESOL           (1000)
#define GTM_PWM_CLK         IFXGTM_CMU_CLKEN_FXCLK
#define JSTCK_KEY_NUMBER    (15)
#define NI_AUX_TIMEOUT      (1.0)
#define DFLASH_BEGIN        (0xAF000000)
#define DFLASH_SECT_SIZE    (8*1024)
#define DFLASH_SECT_NUMB    (16)
#define CRC8_SEED           (0x55)
/***************************************************************************************
 * X macros for creating a list of CAN controls
 *
 *                 	CAN_XX  Module 			Node					Speed		Pin_Rx							Pin_Tx 							rxCallBack
 */

#define CAN_XLIST(can_xmacro) \
		can_xmacro(CAN_1, 	&MODULE_CAN, 	IfxMultican_NodeId_0, 	250000,		&IfxMultican_RXD0A_P02_1_IN,	&IfxMultican_TXD0_P02_0_OUT,   	can1RxISR)\
		can_xmacro(CAN_2, 	&MODULE_CAN, 	IfxMultican_NodeId_2, 	250000,		&IfxMultican_RXD2B_P02_3_IN,	&IfxMultican_TXD2_P02_2_OUT,   	can2RxISR)
/***************************************************************************************
 * X macros for creating a list of DO controls
 *
 *                 	DO_XX  	Port 			Pin 	Inversion
 */
#define DO_XLIST(do_xmacro) \
		do_xmacro(	CTRL_2_01, 		        &MODULE_P20,	3,		0) \
		do_xmacro(	CTRL_2_02, 		        &MODULE_P20,	0,		0) \
		do_xmacro(	CTRL_2_13, 		        &MODULE_P20,	14,		0) \
		do_xmacro(	CTRL_2_14, 		        &MODULE_P20,	13,		0) \
		do_xmacro(	CTRL_2_34_5V_FUSE1, 	&MODULE_P33,	7,		0) \
\
        do_xmacro(  MUX_CTRLA_DO,           &MODULE_P00,    6,      0) \
        do_xmacro(  MUX_CTRLB_DO,           &MODULE_P00,    7,      0) \
        do_xmacro(  MUX_CTRLC_DO,           &MODULE_P00,    8,      0)
/***************************************************************************************
 * X macros for creating a list of PWM controls
 *
 *                  PWM             Pin                                 Frequency
 */
#define PWM_XLIST(pwm_xmacro) \
        pwm_xmacro( PWM_1_1,                &IfxGtm_TOM0_0_TOUT18_P00_9_OUT,   100,    IPWM_1_1) \
        pwm_xmacro( PWM_1_2,                &IfxGtm_TOM0_3_TOUT21_P00_12_OUT,  100,    IPWM_1_2)
/***************************************************************************************
 * X macros for creating a list of AI controls
 *
 *                 	AI  			ADC				Function
 */
#define AI_XLIST(ai_xmacro) \
        ai_xmacro(V2_5V_ADC,                &vadc_samples[0][0],            AI_UREF_2V5,         250) \
\
        ai_xmacro(UPWR_24V,                 &vadc_samples[0][4],            AI_U24V,             250) \
\
        ai_xmacro(IPWM_1_1,                 &vadc_samples[1][3],            AI_I_PWM,            10) \
        ai_xmacro(IPWM_1_2,                 &vadc_samples[1][2],            AI_I_PWM,            10) \
        ai_xmacro(IPWM_1_3,                 &vadc_samples[1][1],            AI_I_PWM,            10) \
        ai_xmacro(IPWM_1_4,                 &vadc_samples[1][0],            AI_I_PWM,            10) \
        ai_xmacro(IPWM_1_5,                 &vadc_samples[0][9],            AI_I_PWM,            10) \
        ai_xmacro(IPWM_1_6,                 &vadc_samples[0][8],            AI_I_PWM,            10) \
        ai_xmacro(IPWM_1_7,                 &vadc_samples[0][3],            AI_I_PWM,            10) \
        ai_xmacro(IPWM_1_8,                 &vadc_samples[0][2],            AI_I_PWM,            10) \
\
        ai_xmacro(PWM_1_1_ST,               &mux_vadc_samples[0][10][0],    AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_1_2_ST,               &mux_vadc_samples[0][10][1],    AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_1_3_ST,               &mux_vadc_samples[0][10][2],    AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_1_4_ST,               &mux_vadc_samples[0][10][3],    AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_1_5_ST,               &mux_vadc_samples[0][10][4],    AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_1_6_ST,               &mux_vadc_samples[0][10][5],    AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_1_7_ST,               &mux_vadc_samples[0][10][6],    AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_1_8_ST,               &mux_vadc_samples[0][10][7],    AI_BTS723W_ST,       250) \
\
        ai_xmacro(U6_2_16,                  &mux_vadc_samples[0][6][0],     AI_U6V,              100) \
        ai_xmacro(U6_2_28,                  &mux_vadc_samples[0][6][1],     AI_U6V,              100) \
        ai_xmacro(U6_2_17,                  &mux_vadc_samples[0][6][2],     AI_U6V,              100) \
        ai_xmacro(U6_2_27,                  &mux_vadc_samples[0][6][3],     AI_U6V,              100) \
        ai_xmacro(U6_2_19,                  &mux_vadc_samples[0][6][4],     AI_U6V,              100) \
        ai_xmacro(U6_2_29,                  &mux_vadc_samples[0][6][5],     AI_U6V,              100) \
        ai_xmacro(U6_2_30,                  &mux_vadc_samples[0][6][6],     AI_U6V,              100) \
        ai_xmacro(U6_2_18,                  &mux_vadc_samples[0][6][7],     AI_U6V,              100) \
\
        ai_xmacro(CTRL_2_2_ST,              &mux_vadc_samples[1][8][0],     AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_2_3_ST,              &mux_vadc_samples[1][8][1],     AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_2_4_ST,              &mux_vadc_samples[1][8][2],     AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_2_1_ST,              &mux_vadc_samples[1][8][3],     AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_2_6_ST,              &mux_vadc_samples[1][8][4],     AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_2_8_ST,              &mux_vadc_samples[1][8][5],     AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_2_5_ST,              &mux_vadc_samples[1][8][6],     AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_2_7_ST,              &mux_vadc_samples[1][8][7],     AI_BTS723W_ST,       250) \
\
		ai_xmacro(ADI_1_25,		            &mux_vadc_samples[1][9][0], 	AI_DI,               100) \
		ai_xmacro(ADI_1_13,                 &mux_vadc_samples[1][9][1],    AI_DI,               100) \
		ai_xmacro(ADI_1_14,                 &mux_vadc_samples[1][9][2],    AI_DI,               100) \
		ai_xmacro(ADI_1_24,                 &mux_vadc_samples[1][9][3],    AI_DI,               100) \
		ai_xmacro(ADI_1_28,                 &mux_vadc_samples[1][9][4],    AI_DI,               100) \
		ai_xmacro(ADI_1_26,                 &mux_vadc_samples[1][9][5],    AI_DI,               100) \
		ai_xmacro(ADI_1_16,                 &mux_vadc_samples[1][9][6],    AI_DI,               100) \
		ai_xmacro(ADI_1_27,                 &mux_vadc_samples[1][9][7],    AI_DI,               100) \
\
        ai_xmacro(ADI_1_29,                 &mux_vadc_samples[0][11][0],    AI_DI,               100) \
        ai_xmacro(ADI_1_18,                 &mux_vadc_samples[0][11][1],    AI_DI,               100) \
        ai_xmacro(ADI_1_30,                 &mux_vadc_samples[0][11][2],    AI_DI,               100) \
        ai_xmacro(ADI_1_17,                 &mux_vadc_samples[0][11][3],    AI_DI,               100) \
        ai_xmacro(ADI_1_21,                 &mux_vadc_samples[0][11][4],    AI_DI,               100) \
        ai_xmacro(ADI_1_31,                 &mux_vadc_samples[0][11][5],    AI_DI,               100) \
        ai_xmacro(ADI_1_32,                 &mux_vadc_samples[0][11][6],    AI_DI,               100) \
        ai_xmacro(ADI_1_20,                 &mux_vadc_samples[0][11][7],    AI_DI,               100) \
\
        ai_xmacro(ADI_1_22,                 &mux_vadc_samples[0][1][0],     AI_DI,               100) \
        ai_xmacro(ADI_1_34,                 &mux_vadc_samples[0][1][1],     AI_DI,               100) \
        ai_xmacro(ADI_1_23,                 &mux_vadc_samples[0][1][2],     AI_DI,               100) \
        ai_xmacro(ADI_1_33,                 &mux_vadc_samples[0][1][3],     AI_DI,               100) \
        ai_xmacro(ADI_1_35,                 &mux_vadc_samples[0][1][4],     AI_DI,               100)

#define DI_VADC_XLIST(di_vadc_xmacro) \
        di_vadc_xmacro(DI_1_13,             ADI_1_13,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_14,             ADI_1_14,       2.5,       25.0)

#define CHANNEL_CONFIG \
		{{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN}},\
		{{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN}},

#endif /* APPSW_CONFIG_DRIVERS_HW_CONFIG_H_ */
