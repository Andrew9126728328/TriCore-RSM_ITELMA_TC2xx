/*
 * bsp.h
 *
 *  Created on: 14 мар. 2022 г.
 *      Author: 038070
 */

#ifndef BSP_H_
#define BSP_H_

#include "applicationconfig.h"
#include "mcal.h"
#include "drivers_HW_config.h"

/***************************************************************************************
 * X macros for creating a enum of AI controls
 *
 *           AI_XX
 */
enum
{
#define ai_xmacro(_name, _raw, _measurement_circuit, _utime) _name,
    AI_XLIST(ai_xmacro)
#undef ai_xmacro
    AI_TOTAL
};
/***************************************************************************************
 * X macros for creating a enum of DI controls
 */
enum
{
#define do_xmacro(name, port , pin, inv) name,
    DO_XLIST(do_xmacro)
#undef do_xmacro
    DO_TOTAL
};
extern const DOconf_t DOconf[];
/***************************************************************************************
 * X macros for creating a list of PWM controls
 */
enum
{
#define pwm_xmacro(name, port, period,ainput) name,
    PWM_XLIST(pwm_xmacro)
#undef pwm_xmacro
    PWM_TOTAL
};
/***************************************************************************************
 * X macros for creating a list of DI mux controls
 */
enum
{
#define di_mux_xmacro(name, mux, channel) name,
    DI_MUX_XLIST(di_mux_xmacro)
#undef di_mux_xmacro
    DI_MUX_TOTAL
};
/***************************************************************************************
 * X macros for creating a list of DI vadc controls
 */
enum
{
#define di_vadc_xmacro(name, ai_ndx, threshold, hystaresis) name,
    DI_VADC_XLIST(di_vadc_xmacro)
#undef di_vadc_xmacro
    DI_VADC_TOTAL
};
/***************************************************************************************
 * X macros for creating a list of DMUX controls
 */
enum
{
#define dmux_xmacro(name, port, pin) name,
    DMUX_XLIST(dmux_xmacro)
#undef dmux_xmacro
    DMUX_TOTAL
};
/***************************************************************************************
 * X macros for creating a list of KeyBoard controls
 */
enum
{
#define kbd_column_xmacro(name, port, pin) name,
    KBD_COLUMN_XLIST(kbd_column_xmacro)
#undef kbd_column_xmacro
    KBD_COL_TOTAL
};
enum
{
#define kbd_row_xmacro(name, port, pin) name,
    KBD_ROW_XLIST(kbd_row_xmacro)
#undef kbd_row_xmacro
    KBD_ROW_TOTAL
};
/***************************************************************************************
 * X macros for creating a list of CAN controls
 */
enum
{
#define can_xmacro(_name, _mod, _node, _baudrate, _rx_pin, _tx_pin, _rxCallback) _name,
    CAN_XLIST(can_xmacro)
#undef can_xmacro
    CAN_TOTAL
};
extern const DI_mux_conf_t DI_mux_conf[];
extern const DMUXconf_t DMUXconf[];
extern const DI_vadc_conf_t DI_vadc_conf[];
extern const KBD_COLconf_t KBD_COLconf[];
extern const KBD_COLconf_t KBD_ROWconf[];
extern const char *pwm_name[PWM_TOTAL];
/********************* VADC MUX **************************************/
void bsp_set_vadc_mux(int);
#define DMA_VADS_START_REG_READY IfxVadc_ChannelResult_6
#include "ainputs.h"

#include "do.h"
#include "di_mux.h"
#include "di_vadc.h"
#include "pwm.h"
#include "keyboard.h"
#include "can.h"

int ll_can_init(int can_ndx);
int ll_can_send(can_message_t *can_message);
/*---------------------------------------------------------------------------------------------------------------------------------------*/
#include "pu_data_struct.h"

#endif /* BSP_H_ */
