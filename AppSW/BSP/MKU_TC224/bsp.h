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
 * X macros for creating a enum of NI controls
 *
 *          NI_XX
 */
enum
{
#define ni_xmacro(name, pin_in, pin_ctrl, ni_type) name,
    NI_XLIST(ni_xmacro)
#undef ni_xmacro
    NI_TOTAL
};
enum
{
#define ni_aux_xmacro(name, port , pin, inv) name,
    NI_AUX_XLIST(ni_aux_xmacro)
#undef ni_aux_xmacro
    NI_AUX_TOTAL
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
extern const DOconf_t DOconf[];
extern const NIs_t NIs[];
extern const NI_AUXs_t NI_AUXs[];
extern const DI_vadc_conf_t DI_vadc_conf[];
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
 * X macros for creating a list of CAN controls
 */
enum
{
#define can_xmacro(_name, _mod, _node, _baudrate, _rx_pin, _tx_pin, _rxCallback) _name,
    CAN_XLIST(can_xmacro)
#undef can_xmacro
    CAN_TOTAL
};
/********************* VADC MUX **************************************/
#define DMA_VADS_START_REG_READY    IfxVadc_ChannelResult_0
void bsp_set_vadc_mux(int);
#include "ainputs.h"
#include "do.h"
#include "pwm.h"
#include "ni.h"
#include "di_vadc.h"
#include "can.h"

int ll_can_init(int can_ndx);
int ll_can_send(int can_ndx, can_message_t *can_message);

#include "mku_data_struct.h"
#include "pu_data_struct.h"
#include "dbk_data_struct.h"
#include "hmi_data_struct.h"
#include "jstck_data_struct.h"
typedef struct
{
    dbk_data_t              *dbk_data;
    pu_data_t               *pu_data;
    mku_data_t              *mku_data;
    jstck_data_t            *jstck_data;
    hmi_data_t              *hmi_data;
}onboard_io_t;
extern const onboard_io_t   onboard_io;
#endif /* BSP_H_ */
