/*
 * pid.c
 *
 *  Created on: 14 мая 2020 г.
 *      Author: 038070
 */
/*	Floating point PID control loop for Microcontrollers
	Copyright (C) 2015 Jesus Ruben Santa Anna Zamudio.
	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.
	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.
	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <http://www.gnu.org/licenses/>.
	Author website: http://www.geekfactory.mx
	Author e-mail: ruben at geekfactory dot mx
 */
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "pid.h"

/* TRUE, FALSE symbol for Boolean types*/
#ifndef TRUE
#define TRUE        (1u)
#endif
#ifndef FALSE
#define FALSE       (0u)
#endif

#define TICK_PER_SECOND		1000
#define tick_get()			null_tick_get()
unsigned int null_tick_get(void){ return 1000;}

/**
 * Structure that holds PID all the PID controller data, multiple instances are
 * posible using different structures for each controller
 */
typedef struct {
	// Input, output and setpoint
	float * input; 			//!< Current Process Value
	float * output; 		//!< Corrective Output from PID Controller
	float * setpoint; 		//!< Controller Setpoint
	// Tuning parameters
	float Kp; 				//!< Stores the gain for the Proportional term
	float Ki; 				//!< Stores the gain for the Integral term
	float Kd; 				//!< Stores the gain for the Derivative term
	// Output minimum and maximum values
	float omin; 			//!< Maximum value allowed at the output
	float omax; 			//!< Minimum value allowed at the output
	// Variables for PID algorithm
	float iterm; 			//!< Accumulator for integral term
	float lastin; 			//!< Last input value for differential term
	// Time related
	unsigned int lasttime; 		//!< Stores the time when the control loop ran last time
	unsigned int sampletime; 	//!< Defines the PID sample time
	// Operation mode
	int automode; 				//!< Defines if the PID controller is enabled or disabled
	void (*callback_out)(void);
	void (*callback_in)(void);
	enum pid_control_directions direction;
}pid_instance_t;
static pid_instance_t pid_instance[PID_INSTANCE_TOTAL];
static int pid_init(pid_num_t pid_number, pid_config_t *pid_config);
static int pid_compute(pid_num_t pid_number);
static int pid_enable(pid_num_t pid_number);
static int pid_disable(pid_num_t pid_number);
static int pid_set(pid_num_t pid_number,float from);
static int pid_get(pid_num_t pid_number, float *to);
static void pid_tune(pid_instance_t *pid, float kp, float ki, float kd);
static void pid_limits(pid_instance_t *pid, float min, float max);
static void pid_direction(pid_instance_t *pid, enum pid_control_directions dir);
const pid_t pid =
{
		.init = pid_init, .compute = pid_compute, .enable = pid_enable, .disable = pid_disable, .set = pid_set, .get = pid_get,
};

static int pid_init(pid_num_t pid_number, pid_config_t *pid_config)
{
	int ret = ERR_METHOD;
	pid_instance_t *ptr_pid_instance = &pid_instance[pid_number];
	ptr_pid_instance->input = pid_config->in;						/* Feedback in */
	ptr_pid_instance->output = pid_config->out;						/* PID out */
	ptr_pid_instance->setpoint = pid_config->set;					/* Setpoint in */
	ptr_pid_instance->automode = FALSE;

	pid_limits(ptr_pid_instance, pid_config->min, pid_config->max);						/* Set limits */

	ptr_pid_instance->sampletime = pid_config->sampletime * (TICK_PER_SECOND / 1000);	// Set sample time smp_time_ms ms

	pid_direction(ptr_pid_instance, E_PID_DIRECT);										/* Set direction */
	pid_tune(ptr_pid_instance, pid_config->Kp, pid_config->Ki, pid_config->Kd);			/* Calculate and Set coefficients */

	ptr_pid_instance->lasttime = tick_get() - ptr_pid_instance->sampletime;
	ptr_pid_instance->callback_out = pid_config->callback_out;							/* Set callback on end of PID compute */
	ptr_pid_instance->callback_in = pid_config->callback_in;							/* Set callback on begin of PID compute */
	ret = ERR_SUCCESS;
	return ret;
}
static int pid_compute(pid_num_t pid_number)
{
	int ret = ERR_METHOD;
	pid_instance_t *ptr_pid_instance = &pid_instance[pid_number];
	if (!ptr_pid_instance->automode)	return ret;							// Check if control is enabled

	if(ptr_pid_instance->callback_in != NULLPTR)
	{
		ptr_pid_instance->callback_in();									/* In callback function execute */
	}
	float in = *(ptr_pid_instance->input);
	float error = (*(ptr_pid_instance->setpoint)) - in;						// Compute error
	ptr_pid_instance->iterm += (ptr_pid_instance->Ki * error);				// Compute integral
	if (ptr_pid_instance->iterm > ptr_pid_instance->omax)					/* Limiter to integral */
	{
		ptr_pid_instance->iterm = ptr_pid_instance->omax;
	}
	else if (ptr_pid_instance->iterm < ptr_pid_instance->omin)
	{
		ptr_pid_instance->iterm = ptr_pid_instance->omin;
	}
	float dinput = in - ptr_pid_instance->lastin;							// Compute differential on input
	float out = ptr_pid_instance->Kp * error + ptr_pid_instance->iterm - ptr_pid_instance->Kd * dinput;		// Compute PID output
	if (out > ptr_pid_instance->omax)										// Apply limit to output value
	{
		out = ptr_pid_instance->omax;
	}
	else if (out < ptr_pid_instance->omin)
	{
		out = ptr_pid_instance->omin;
	}
	*(ptr_pid_instance->output) = out;									// Output to pointed variable
	ptr_pid_instance->lastin = in;										// Keep track of some variables for next execution
	ptr_pid_instance->lasttime = tick_get();
	if(ptr_pid_instance->callback_out != NULLPTR)
	{
		ptr_pid_instance->callback_out();
	}
	ret = ERR_SUCCESS;
	return ret;
}
static int pid_enable(pid_num_t pid_number)
{
	int ret = ERR_METHOD;
	pid_instance_t *ptr_pid_instance = &pid_instance[pid_number];
	if (!ptr_pid_instance->automode)								// If going from manual to auto
	{
		ptr_pid_instance->iterm = *(ptr_pid_instance->output);		/* Prepare Integral */
		ptr_pid_instance->lastin = *(ptr_pid_instance->input);		/* Prepare Derivative */
		if (ptr_pid_instance->iterm > ptr_pid_instance->omax)		/* Limiter to integral */
		{
			ptr_pid_instance->iterm = ptr_pid_instance->omax;
		}
		else if (ptr_pid_instance->iterm < ptr_pid_instance->omin)
		{
			ptr_pid_instance->iterm = ptr_pid_instance->omin;
		}
		ptr_pid_instance->automode = TRUE;							/* PID is On */
	}
	ret = ERR_SUCCESS;
	return ret;
}
static int pid_disable(pid_num_t pid_number)
{
	int ret = ERR_NOT_FOUND;
	pid_instance[pid_number].automode = FALSE;						/* PID is Off */
	ret = ERR_SUCCESS;
	return ret;
}
static int pid_set(pid_num_t pid_number,float from)				/* Set PID Setpoint Legally*/
{
	int ret = ERR_NOT_FOUND;
	pid_instance_t *ptr_pid_instance = &pid_instance[pid_number];
	float out = from;
	if (out > ptr_pid_instance->omax)								/* Apply Limits */
	{
		out = ptr_pid_instance->omax;
	}
	else if (out < ptr_pid_instance->omin)
	{
		out = ptr_pid_instance->omin;
	}
	*(ptr_pid_instance->setpoint) = out;							/* Set point */
	ret = ERR_SUCCESS;
	return ret;
}
static int pid_get(pid_num_t pid_number,float *to)					/* Set PID Out Legally*/
{
	int ret = ERR_NOT_FOUND;
	*to = *pid_instance[pid_number].output;
	ret = ERR_SUCCESS;
	return ret;
}
static void pid_tune(pid_instance_t *pid, float kp, float ki, float kd)				/* Compute coefficients */
{
	if (kp < 0 || ki < 0 || kd < 0)	return;											// Check for validity

	float ssec = ((float) pid->sampletime) / ((float) TICK_PER_SECOND);				//Compute sample time in seconds

	pid->Kp = kp;
	pid->Ki = ki * ssec;
	pid->Kd = kd / ssec;

	if (pid->direction == E_PID_REVERSE) {
		pid->Kp = 0 - pid->Kp;
		pid->Ki = 0 - pid->Ki;
		pid->Kd = 0 - pid->Kd;
	}
}
static void pid_limits(pid_instance_t *pid, float min, float max)				/* Set limits in PID object */
{
	if (min >= max) return;
	pid->omin = min;
	pid->omax = max;
	//Adjust output to new limits
	if (pid->automode)
	{
		if (*(pid->output) > pid->omax)
		{
			*(pid->output) = pid->omax;
		}
		else if (*(pid->output) < pid->omin)
		{
			*(pid->output) = pid->omin;
		}
		if (pid->iterm > pid->omax)
		{
			pid->iterm = pid->omax;
		}
		else if (pid->iterm < pid->omin)
		{
			pid->iterm = pid->omin;
		}
	}
}
static void pid_direction(pid_instance_t *pid, enum pid_control_directions dir)			/* Set direction */
{
	if (pid->automode && pid->direction != dir)
	{
		pid->Kp = (0 - pid->Kp);
		pid->Ki = (0 - pid->Ki);
		pid->Kd = (0 - pid->Kd);
	}
	pid->direction = dir;
}

