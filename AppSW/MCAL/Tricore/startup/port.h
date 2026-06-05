/*
 * port.h
 *
 *  Created on: 09.04.2015
 *      Author: AllanTengg
 */

#ifndef PORT_H_
#define PORT_H_

//These definitions seem to be missing within the TC2xx include files
//Compile the project with the "-fdollars-in-identifiers" option!!

#include <tc23xa/Ifx_reg.h>

//#include <tc23xa/IfxInt_regdef.h>
/*
#define $FCX 0xFE38
#define $ICR 0xFE2C
#define $PCXI 0xFE00
#define $PSW 0xFE04
#define $SYSCON 0xFE14
*/

//static volatile Ifx_INT_SRB0* SRBs[3] = {(Ifx_INT_SRB0*)&INT_SRB0, (Ifx_INT_SRB0*)&INT_SRB1, (Ifx_INT_SRB0*)&INT_SRB2};
#ifdef HTC_VER_2_2_4
extern Ifx_INT_SRB* const SRBs[];
#else
extern Ifx_INT_SRB0* const SRBs[];
#endif
extern Ifx_STM* const STMs[];

//#define CPU_ID (_mfcr(CPU_CORE_ID) & 0x0f)

typedef enum {CNTXT_LOWER = 0, CNTXT_UPPER = 1} ContextUL_t;

typedef struct
{
	Ifx_CPU_PCXI pcxi;
	Ifx_CPU_PSW psw;
	unsigned int a10sp;
	unsigned int a11ra;
	unsigned int d8;
	unsigned int d9;
	unsigned int d10;
	unsigned int d11;
	unsigned int a12;
	unsigned int a13;
	unsigned int a14;
	unsigned int a15;
	unsigned int d12;
	unsigned int d13;
	unsigned int d14;
	unsigned int d15;

} UpperContext_t;


typedef struct
{
	Ifx_CPU_PCXI pcxi;
	unsigned int a11ra;
	unsigned int a2;
	unsigned int a3;
	unsigned int d0;
	unsigned int d1;
	unsigned int d2;
	unsigned int d3;
	unsigned int a4;
	unsigned int a5;
	unsigned int a6;
	unsigned int a7;
	unsigned int d4;
	unsigned int d5;
	unsigned int d6;
	unsigned int d7;
} LowerContext_t;
#endif /* PORT_H_ */
