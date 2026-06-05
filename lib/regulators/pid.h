/*
 * pid.h
 *
 *  Created on: 14 мая 2020 г.
 *      Author: 038070
 */

#ifndef LIB_REGULATORS_PID_H_
#define LIB_REGULATORS_PID_H_
/*-------------------------------------------------------------*/
/*		Includes and dependencies			*/
/*-------------------------------------------------------------*/
#include "applicationconfig.h"
#include "bsp.h"
#include "device_common.h"
/*-------------------------------------------------------------*/
/*		Macros and definitions				*/
/*-------------------------------------------------------------*/
#define PID_INSTANCE_TOTAL PWM_TOTAL
#define PID_RESOL	1000

/*-------------------------------------------------------------*/
/*		Typedefs enums & structs			*/
/*-------------------------------------------------------------*/
/* Define PIDs Names */
typedef uint32_t pid_num_t;


/****************************************************************************************
* Defines if the controler is direct or reverse  */
enum pid_control_directions {
	E_PID_DIRECT,
	E_PID_REVERSE,
};
typedef struct					/* Structure to PID configure */
{
	float* in;					/* Pointer to feedback */
	float* out;					/* Pointer to out */
	float* set;					/* Pointer to setpoint */
	float Kp; 					// Proportional term
	float Ki; 					// Integral term
	float Kd; 					// Derivative term
	float min;					/* MIN Limit */
	float max;					/* MAX Limit */
	unsigned int sampletime; 	// Sample time in ms
	void (*callback_out)(void);	/* Callback function on out */
	void (*callback_in)(void);	/* Callback function on in */
}pid_config_t;

typedef struct					/* Base PID Structute */
{
	int (*init)(pid_num_t pid_number, pid_config_t *pid_config);	/* Initialization of PID */
	int (*compute)(pid_num_t pid_number);							/* Step to compute new PID out */
	int (*enable)(pid_num_t pid_number);							/* PID On */
	int (*disable)(pid_num_t pid_number);							/* PID Off */
	int (*set)(pid_num_t pid_number,float from);					/* Set PID Setpoint */
	int (*get)(pid_num_t pid_number,float *to);						/* Get PID out */
}pid_t;
extern const pid_t pid;


#endif /* LIB_REGULATORS_PID_H_ */
