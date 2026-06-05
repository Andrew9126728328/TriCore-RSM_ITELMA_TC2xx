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
/***************************************************************************************
 * X macros for creating a list of CAN controls
 *
 *                 	CAN_XX  Module 			Node					Speed		Pin_Rx							Pin_Tx 							rxCallBack
 */

#define CAN_XLIST(can_xmacro) \
		can_xmacro(CAN_1, 	&MODULE_CAN, 	IfxMultican_NodeId_0, 	500000,		&IfxMultican_RXD0A_P02_1_IN,	&IfxMultican_TXD0_P02_0_OUT,   	can1RxISR)\
		can_xmacro(CAN_2, 	&MODULE_CAN, 	IfxMultican_NodeId_2, 	250000,		&IfxMultican_RXD2B_P02_3_IN,	&IfxMultican_TXD2_P02_2_OUT,   	can2RxISR)
/***************************************************************************************
 * X macros for creating a list of DO controls
 *
 *                 	DO_XX  	Port 			Pin 	Inversion
 */
#define DO_XLIST(do_xmacro) \
		do_xmacro(	CTRL_1_30, 		&MODULE_P00,	1,		0) \
		do_xmacro(	CTRL_1_31, 		&MODULE_P00,	2,		0) \
		do_xmacro(	CTRL_1_32, 		&MODULE_P00,	3,		0) \
		do_xmacro(	CTRL_1_33, 		&MODULE_P00,	4,		0) \
		do_xmacro(	CTRL_1_34, 		&MODULE_P00,	5,		0) \
		do_xmacro(	CTRL_2_25, 		&MODULE_P33,	10,		0) \
		do_xmacro(	CTRL_2_26, 		&MODULE_P33,	11,		0) \
		do_xmacro(	CTRL_2_27, 		&MODULE_P33,	12,		0) \
		do_xmacro(	CTRL_3_11, 		&MODULE_P20,	10,		0) \
		do_xmacro(	CTRL_3_12, 		&MODULE_P20,	9,		0) \
		do_xmacro(	CTRL_3_25, 		&MODULE_P20,	3,		0) \
		do_xmacro(	CTRL_3_26, 		&MODULE_P20,	0,		0) \
		do_xmacro(	CTRL_3_28, 		&MODULE_P20,	6,		0) \
		do_xmacro(	CTRL_3_29, 		&MODULE_P20,	7,		0) \
		do_xmacro(	CTRL_3_31, 		&MODULE_P20,	11,		0) \
		do_xmacro(	CTRL_3_32, 		&MODULE_P20,	8,		0) \
		do_xmacro(	CTRL_4_01, 		&MODULE_P20,	12,		0) \
		do_xmacro(	CTRL_4_02, 		&MODULE_P20,	13,		0) \
		do_xmacro(	CTRL_4_27, 		&MODULE_P20,	14,		0) \
		do_xmacro(	CTRL_4_28, 		&MODULE_P15,	0,		0) \
		do_xmacro(	CTRL_4_30, 		&MODULE_P02,	4,		0) \
		do_xmacro(	CTRL_4_31, 		&MODULE_P02,	5,		0) \
		do_xmacro(	CTRL_4_33, 		&MODULE_P22,	0,		0) \
		do_xmacro(	CTRL_4_34, 		&MODULE_P21,	5,		0) \
\
		do_xmacro(	MUX_CTRLA_DO, 	&MODULE_P00,	6,		0) \
		do_xmacro(	MUX_CTRLB_DO, 	&MODULE_P00,	7,		0) \
		do_xmacro(	MUX_CTRLC_DO, 	&MODULE_P00,	8,		0)
/***************************************************************************************
 * X macros for creating a list of PWM controls
 *
 *                  PWM             Pin                                 Frequency
 */
#define PWM_XLIST(pwm_xmacro) \
        pwm_xmacro( PWM_3_1_2,         &IfxGtm_TOM0_0_TOUT18_P00_9_OUT,   200,    IPWM_3_1_2) \
        pwm_xmacro( PWM_3_3_4,         &IfxGtm_TOM0_1_TOUT103_P10_1_OUT,  200,    IPWM_3_3_4) \
        pwm_xmacro( PWM_3_5_6,         &IfxGtm_TOM0_2_TOUT28_P33_6_OUT,   200,    IPWM_3_5_6) \
        pwm_xmacro( PWM_3_9_10,        &IfxGtm_TOM0_3_TOUT21_P00_12_OUT,  200,    IPWM_3_9_10) \
        pwm_xmacro( PWM_4_3_4,         &IfxGtm_TOM0_4_TOUT110_P11_8_OUT,  200,    IPWM_4_3_4) \
        pwm_xmacro( PWM_4_7_8,         &IfxGtm_TOM0_5_TOUT91_P13_0_OUT,   200,    IPWM_4_7_8) \
        pwm_xmacro( PWM_4_9_10,        &IfxGtm_TOM0_7_TOUT93_P13_2_OUT,   200,    IPWM_4_9_10) \
        pwm_xmacro( PWM_4_11_12,       &IfxGtm_TOM0_6_TOUT92_P13_1_OUT,   200,    IPWM_4_11_12)
/***************************************************************************************
 * X macros for creating a list of DI controls
 *
 *                 		NI_XX  		    Pin NI								Pin Ctrl NI			NI Type
 */
#define NI_XLIST(ni_xmacro) \
			 ni_xmacro(	NI_2_4, 		&IfxGtm_TIM0_4_TIN22_P33_0_IN,		&IfxPort_P15_6,	    NI_INDUCTOR) \
			 ni_xmacro(	NI_2_5,		    &IfxGtm_TIM0_1_TIN54_P21_3_IN,		&IfxPort_P15_7,     NI_INDUCTOR) \
			 ni_xmacro(	NI_2_7, 		&IfxGtm_TIM0_5_TIN23_P33_1_IN,		&IfxPort_P11_11,    NI_INDUCTOR) \
			 ni_xmacro(	NI_2_15, 		&IfxGtm_TIM0_0_TIN53_P21_2_IN,		&IfxPort_P14_4,     NI_INDUCTOR) \
			 ni_xmacro(	NI_2_16, 		&IfxGtm_TIM0_6_TIN24_P33_2_IN,		&IfxPort_P14_5,     NI_INDUCTOR) \
			 ni_xmacro(	NI_2_17, 		&IfxGtm_TIM0_7_TIN25_P33_3_IN,		&IfxPort_P14_6,     NI_INDUCTOR) \
             ni_xmacro( NI_2_18,        &IfxGtm_TIM0_2_TIN104_P10_2_IN,     &IfxPort_P14_7,     NI_INDUCTOR) \
             ni_xmacro( NI_2_19,        &IfxGtm_TIM0_3_TIN105_P10_3_IN,     &IfxPort_P13_3,     NI_INDUCTOR)

/*
 * NI_2_6 and NI_2_8 should to be added
 */
#define NI_AUX_XLIST(ni_aux_xmacro) \
             ni_aux_xmacro( NI_2_6,         &IfxScu_REQ1_P15_8_IN,      &IfxPort_P22_1,     NI_INDUCTOR) \
             ni_aux_xmacro( NI_2_8,         &IfxScu_REQ0_P15_4_IN,      &IfxPort_P11_12,    NI_INDUCTOR) \

/***************************************************************************************
 * X macros for creating a list of AI controls
 *
 *                 	AI  			ADC				Function
 */
#define AI_XLIST(ai_xmacro) \
		ai_xmacro(CTRL_OL_ADC_NONE1,		&mux_vadc_samples[0][0][0], 	AI_DI,               250) \
		ai_xmacro(CTRL_OL_ADC_NONE2,		&mux_vadc_samples[0][0][1], 	AI_DI,               250) \
		ai_xmacro(V5V_ADC,				    &mux_vadc_samples[0][0][2], 	AI_U5V,              250) \
		ai_xmacro(TEMPER_ADC,				&mux_vadc_samples[0][0][3], 	AI_TEMPER,           250) \
		ai_xmacro(CTRL_1_31_OL,				&mux_vadc_samples[0][0][4], 	AI_CTRL_MINUS_OL,    100) \
		ai_xmacro(CTRL_3_11_ST,		        &mux_vadc_samples[0][0][5], 	AI_BTS723W_ST,       250) \
		ai_xmacro(CTRL_1_32_OL,	            &mux_vadc_samples[0][0][6], 	AI_CTRL_MINUS_OL,    100) \
		ai_xmacro(CTRL_3_12_ST,	            &mux_vadc_samples[0][0][7], 	AI_BTS723W_ST,       250) \
\
		ai_xmacro(CTRL_1_32_G,		        &mux_vadc_samples[0][1][0], 	AI_CTRL_MINUS_G,     100) \
		ai_xmacro(CTRL_1_33_G,              &mux_vadc_samples[0][1][1],     AI_CTRL_MINUS_G,     100) \
		ai_xmacro(CTRL_1_34_G,              &mux_vadc_samples[0][1][2],     AI_CTRL_MINUS_G,     100) \
		ai_xmacro(CTRL_1_31_G,              &mux_vadc_samples[0][1][3],     AI_CTRL_MINUS_G,     100) \
		ai_xmacro(CTRL_1_30_G,              &mux_vadc_samples[0][1][4],     AI_CTRL_MINUS_G,     100) \
		ai_xmacro(CTRL_1_30_OL,		        &mux_vadc_samples[0][1][5], 	AI_CTRL_MINUS_OL,    100) \
		ai_xmacro(CTRL_1_34_OL,             &mux_vadc_samples[0][1][6],     AI_CTRL_MINUS_OL,    100) \
		ai_xmacro(CTRL_1_33_OL,             &mux_vadc_samples[0][1][7],     AI_CTRL_MINUS_OL,    100) \
\
		ai_xmacro(ADI_1_22,		            &mux_vadc_samples[0][2][0], 	AI_DI,               100) \
		ai_xmacro(ADI_1_35,                 &mux_vadc_samples[0][2][1],     AI_DI,               100) \
		ai_xmacro(ADI_1_20,                 &mux_vadc_samples[0][2][2],     AI_DI,               100) \
		ai_xmacro(ADI_1_21,                 &mux_vadc_samples[0][2][3],     AI_DI,               100) \
		ai_xmacro(ADI_1_23,                 &mux_vadc_samples[0][2][4],     AI_DI,               100) \
		ai_xmacro(ADI_1_10,                 &mux_vadc_samples[0][2][5],     AI_DI,               100) \
		ai_xmacro(ADI_1_12,                 &mux_vadc_samples[0][2][6],     AI_DI,               100) \
		ai_xmacro(ADI_1_11,                 &mux_vadc_samples[0][2][7],     AI_DI,               100) \
\
        ai_xmacro(V2_5V_ADC,                &vadc_samples[0][3],            AI_UREF_2V5,         250) \
\
        ai_xmacro(ADI_1_29,                 &mux_vadc_samples[0][4][0],     AI_DI,               100) \
        ai_xmacro(ADI_1_19,                 &mux_vadc_samples[0][4][1],     AI_DI,               100) \
        ai_xmacro(ADI_1_17,                 &mux_vadc_samples[0][4][2],     AI_DI,               100) \
        ai_xmacro(ADI_1_28,                 &mux_vadc_samples[0][4][3],     AI_DI,               100) \
        ai_xmacro(ADI_1_09,                 &mux_vadc_samples[0][4][4],     AI_DI,               100) \
        ai_xmacro(ADI_1_18,                 &mux_vadc_samples[0][4][5],     AI_DI,               100) \
        ai_xmacro(ADI_1_08,                 &mux_vadc_samples[0][4][6],     AI_DI,               100) \
        ai_xmacro(ADI_1_07,                 &mux_vadc_samples[0][4][7],     AI_DI,               100) \
\
        ai_xmacro(ADI_1_15,                 &mux_vadc_samples[0][5][0],     AI_DI,               100) \
        ai_xmacro(ADI_1_16,                 &mux_vadc_samples[0][5][1],     AI_DI,               100) \
        ai_xmacro(ADI_1_13,                 &mux_vadc_samples[0][5][2],     AI_DI,               100) \
        ai_xmacro(ADI_1_14,                 &mux_vadc_samples[0][5][3],     AI_DI,               100) \
        ai_xmacro(ADI_1_06,                 &mux_vadc_samples[0][5][4],     AI_DI,               100) \
        ai_xmacro(ADI_1_03,                 &mux_vadc_samples[0][5][5],     AI_DI,               100) \
        ai_xmacro(ADI_1_05,                 &mux_vadc_samples[0][5][6],     AI_DI,               100) \
        ai_xmacro(ADI_1_04,                 &mux_vadc_samples[0][5][7],     AI_DI,               100) \
\
        ai_xmacro(ADI_2_03,                 &mux_vadc_samples[0][6][0],     AI_DI,               100) \
        ai_xmacro(ADI_2_01,                 &mux_vadc_samples[0][6][1],     AI_DI,               100) \
        ai_xmacro(ADI_2_02,                 &mux_vadc_samples[0][6][2],     AI_DI,               100) \
        ai_xmacro(ADI_2_14,                 &mux_vadc_samples[0][6][3],     AI_DI,               100) \
        ai_xmacro(ADI_1_02,                 &mux_vadc_samples[0][6][4],     AI_DI,               100) \
        ai_xmacro(ADI_2_13,                 &mux_vadc_samples[0][6][5],     AI_DI,               100) \
        ai_xmacro(ADI_1_01,                 &mux_vadc_samples[0][6][6],     AI_DI,               100) \
        ai_xmacro(ADI_2_24,                 &mux_vadc_samples[0][6][7],     AI_DI,               100) \
\
        ai_xmacro(IPWM_3_1_2,               &vadc_samples[0][7],            AI_I_PWM,            10) \
        ai_xmacro(IPWM_3_3_4,               &vadc_samples[0][8],            AI_I_PWM,            10) \
        ai_xmacro(IPWM_3_5_6,               &vadc_samples[0][9],            AI_I_PWM,            10) \
        ai_xmacro(IPWM_3_9_10,              &vadc_samples[0][10],           AI_I_PWM,            10) \
        ai_xmacro(IPWM_4_11_12,             &vadc_samples[0][11],           AI_I_PWM,            10) \
        ai_xmacro(IPWM_4_9_10,              &vadc_samples[1][0],            AI_I_PWM,            10) \
        ai_xmacro(IPWM_4_7_8,               &vadc_samples[1][1],            AI_I_PWM,            10) \
        ai_xmacro(IPWM_4_3_4,               &vadc_samples[1][2],            AI_I_PWM,            10) \
\
        ai_xmacro(CTRL_2_26_G,              &mux_vadc_samples[1][3][0],     AI_CTRL_MINUS_G,     100) \
        ai_xmacro(CTRL_2_25_G,              &mux_vadc_samples[1][3][1],     AI_CTRL_MINUS_G,     100) \
        ai_xmacro(CTRL_2_26_OL,             &mux_vadc_samples[1][3][2],     AI_CTRL_MINUS_OL,    100) \
        ai_xmacro(CTRL_2_27_G,              &mux_vadc_samples[1][3][3],     AI_CTRL_MINUS_G,     100) \
        ai_xmacro(CTRL_2_25_OL,             &mux_vadc_samples[1][3][4],     AI_CTRL_MINUS_OL,    100) \
        ai_xmacro(N_2_4,                    &mux_vadc_samples[1][3][5],     AI_NI,               250) \
        ai_xmacro(CTRL_2_27_OL,             &mux_vadc_samples[1][3][6],     AI_CTRL_MINUS_OL,    100) \
        ai_xmacro(N_2_15,                   &mux_vadc_samples[1][3][7],     AI_NI,               250) \
\
        ai_xmacro(N_2_17,                   &mux_vadc_samples[1][4][0],     AI_NI,               250) \
        ai_xmacro(N_2_5,                    &mux_vadc_samples[1][4][1],     AI_NI,               250) \
        ai_xmacro(N_2_16,                   &mux_vadc_samples[1][4][2],     AI_NI,               250) \
        ai_xmacro(N_2_6,                    &mux_vadc_samples[1][4][3],     AI_NI,               250) \
        ai_xmacro(R_2_20,                   &mux_vadc_samples[1][4][4],     AI_R,                100) \
        ai_xmacro(R_2_10,                   &mux_vadc_samples[1][4][5],     AI_R,                100) \
        ai_xmacro(R_2_9,                    &mux_vadc_samples[1][4][6],     AI_R,                100) \
        ai_xmacro(R_2_21,                   &mux_vadc_samples[1][4][7],     AI_R,                100) \
\
        ai_xmacro(UPWR_24V,                 &vadc_samples[1][5],            AI_U24V,             250) \
\
        ai_xmacro(CTRL_3_25_ST,             &mux_vadc_samples[1][6][0],     AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_3_9_10_ST,            &mux_vadc_samples[1][6][1],     AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_3_5_6_ST,             &mux_vadc_samples[1][6][2],     AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_3_26_ST,             &mux_vadc_samples[1][6][3],     AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_3_28_ST,             &mux_vadc_samples[1][6][4],     AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_3_32_ST,             &mux_vadc_samples[1][6][5],     AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_3_29_ST,             &mux_vadc_samples[1][6][6],     AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_3_31_ST,             &mux_vadc_samples[1][6][7],     AI_BTS723W_ST,       250) \
\
        ai_xmacro(I_MON_12V,                &mux_vadc_samples[1][7][0],     AI_IMON_12V,         100) \
        ai_xmacro(U6_4_20,                  &mux_vadc_samples[1][7][1],     AI_U6V,              100) \
        ai_xmacro(U6_4_19,                  &mux_vadc_samples[1][7][2],     AI_U6V,              100) \
        ai_xmacro(PWR_12V,                  &mux_vadc_samples[1][7][3],     AI_U12V,             250) \
        ai_xmacro(U6_3_15,                  &mux_vadc_samples[1][7][4],     AI_U6V,              100) \
        ai_xmacro(I_MON_5V,                 &mux_vadc_samples[1][7][5],     AI_IMON_5V,          100) \
        ai_xmacro(U6_3_16,                  &mux_vadc_samples[1][7][6],     AI_U6V,              100) \
        ai_xmacro(U6_3_14,                  &mux_vadc_samples[1][7][7],     AI_U6V,              100) \
\
        ai_xmacro(N_2_19,                   &mux_vadc_samples[1][8][0],     AI_NI,               250) \
        ai_xmacro(N_2_7,                    &mux_vadc_samples[1][8][1],     AI_NI,               250) \
        ai_xmacro(N_2_18,                   &mux_vadc_samples[1][8][2],     AI_NI,               250) \
        ai_xmacro(N_2_8,                    &mux_vadc_samples[1][8][3],     AI_NI,               250) \
        ai_xmacro(U6_2_11,                  &mux_vadc_samples[1][8][4],     AI_U6V,              100) \
        ai_xmacro(U6_2_22,                  &mux_vadc_samples[1][8][5],     AI_U6V,              100) \
        ai_xmacro(U6_2_23,                  &mux_vadc_samples[1][8][6],     AI_U6V,              100) \
        ai_xmacro(U6_2_12,                  &mux_vadc_samples[1][8][7],     AI_U6V,              100) \
\
        ai_xmacro(PWM_3_1_2_ST,             &mux_vadc_samples[1][10][0],    AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_4_34_ST,             &mux_vadc_samples[1][10][1],    AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_4_33_ST,             &mux_vadc_samples[1][10][2],    AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_3_3_4_ST,             &mux_vadc_samples[1][10][3],    AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_4_30_ST,             &mux_vadc_samples[1][10][4],    AI_BTS723W_ST,       250) \
        ai_xmacro(U6_3_17,                  &mux_vadc_samples[1][10][5],    AI_U6V,              100) \
        ai_xmacro(CTRL_4_31_ST,             &mux_vadc_samples[1][10][6],    AI_BTS723W_ST,       250) \
\
        ai_xmacro(CTRL_4_27_ST,             &mux_vadc_samples[1][11][0],    AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_4_1_ST,              &mux_vadc_samples[1][11][1],    AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_4_2_ST,              &mux_vadc_samples[1][11][2],    AI_BTS723W_ST,       250) \
        ai_xmacro(CTRL_4_28_ST,             &mux_vadc_samples[1][11][3],    AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_4_3_4_ST,             &mux_vadc_samples[1][11][4],    AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_4_11_12_ST,           &mux_vadc_samples[1][11][5],    AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_4_7_8_ST,             &mux_vadc_samples[1][11][6],    AI_BTS723W_ST,       250) \
        ai_xmacro(PWM_4_9_10_ST,            &mux_vadc_samples[1][11][7],    AI_BTS723W_ST,       250)

#define DI_VADC_XLIST(di_vadc_xmacro) \
        di_vadc_xmacro(DI_1_01,        ADI_1_01,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_02,        ADI_1_02,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_03,        ADI_1_03,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_04,        ADI_1_04,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_05,        ADI_1_05,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_06,        ADI_1_06,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_07,        ADI_1_07,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_08,        ADI_1_08,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_09,        ADI_1_09,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_10,        ADI_1_10,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_11,        ADI_1_11,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_12,        ADI_1_12,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_13,        ADI_1_13,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_14,        ADI_1_14,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_15,        ADI_1_15,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_16,        ADI_1_16,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_17,        ADI_1_17,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_18,        ADI_1_18,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_19,        ADI_1_19,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_20,        ADI_1_20,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_21,        ADI_1_21,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_22,        ADI_1_22,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_23,        ADI_1_23,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_28,        ADI_1_28,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_29,        ADI_1_29,       2.5,       25.0) \
        di_vadc_xmacro(DI_1_35,        ADI_1_35,       2.5,       25.0) \
        di_vadc_xmacro(DI_2_01,        ADI_2_01,       2.5,       25.0) \
        di_vadc_xmacro(DI_2_02,        ADI_2_02,       2.5,       25.0) \
        di_vadc_xmacro(DI_2_03,        ADI_2_03,       2.5,       25.0) \
        di_vadc_xmacro(DI_2_13,        ADI_2_13,       2.5,       25.0) \
        di_vadc_xmacro(DI_2_14,        ADI_2_14,       2.5,       25.0) \
        di_vadc_xmacro(DI_2_24,        ADI_2_24,       2.5,       25.0)

#define CHANNEL_CONFIG \
		{{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN}},\
		{{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN},{CH_SCAN}},

#endif /* APPSW_CONFIG_DRIVERS_HW_CONFIG_H_ */
