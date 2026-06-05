/*
 * harvester_task.c
 *
 *  Created on: 27 янв. 2022 г.
 *      Author: 038070
 */

#include <stdlib.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"
#include "bsp.h"
#include "can_protocol_detect.h"
#include "can_rsm_protocol.h"
#include "can_j1939_protocol.h"
#include "harvester.h"
#include "ema.h"
#include "pid.h"

typedef struct
{
    float setpoint;
    float feedback;
    float out;
}pwm_control_t;
pwm_control_t pwm_curr_control[PWM_TOTAL];
ema_filter_t ema_filter[PWM_TOTAL] =
{
#define pwm_xmacro(name, port,period,ainput) {ainput, &pwm_curr_control[name].feedback, 0.995},
    PWM_XLIST(pwm_xmacro)
#undef pwm_xmacro
};
pid_config_t pid_config[PWM_TOTAL] =
{
#define pwm_xmacro(name, port,period,ainput) {&pwm_curr_control[name].feedback,    &pwm_curr_control[name].out,    &pwm_curr_control[name].setpoint,    10.0,     100.0,     0.0,     0.0,    5.0,    10,  (void (*)(void))NULL,   (void (*)(void))NULL},
    PWM_XLIST(pwm_xmacro)
#undef pwm_xmacro
};
#define J1939TIMEOUT    (1000)
static TimerHandle_t j1939EngineTimeoutTimerHandle;
static TimerHandle_t j1939CmdTimeoutTimerHandle;
//------------------------------------------------------------------------------
// функция инициализации прикладного уровня
static void inital_al(void);
//------------------------------------------------------------------------------
// основная функция прикладного уровня
static void main_loop_al(void);
//------------------------------------------------------------------------------
static void empty_func(void){};
static void init_preprocess(void);
static void pwm_process_10_mS(void);
static void ai_update_10_ms(void);
static void ai_update_100_ms(void);
static void ai_update_250_ms(void);
static void di_update_10_ms(void);
static void do_update(void);
static void can1_tx_state_proc(void);
static void can1_tx_DM1_proc(void);
static void can1_rx_cmd_proc(void);
static void can1_rx_cmd_timeout(void);
static void j1939_init(void);
static void j1939_engine_rx(void);
static void j1939_timeout(void);
static void tcu_ema_process(void);
//------------------------------------------------------------------------------
static void test_1000mS(void)
{
    static int _state = 0;
    switch(++_state)
    {
        case 1:
            tcu_data.outputs.pwm[0].setpoint = 250;
            tcu_data.outputs.pwm[1].setpoint = 250;
            break;
        default:
            tcu_data.outputs.pwm[0].setpoint = 0;
            tcu_data.outputs.pwm[1].setpoint = 0;
            _state = 0;
            break;
    }
}
static const fsm_table_t test_table[] =
{/*         From mode       From state      Got a signal            Execute function        Go to State                 Go to Mode  */
        {   MODE_ANY,       STATE_ANY,      SIG_START,              empty_func,             STATE_ON,                   MODE_MAIN },
        {   MODE_MAIN,      STATE_ON,       SIG_1000MS,             test_1000mS,            STATE_NO_NEW,               MODE_NO_NEW },
};
//------------------------------------------------------------------------------
static const fsm_table_t io_upd_table[] =
{/*         From mode       From state      Got a signal            Execute function        Go to State                 Go to Mode  */
        {   MODE_ANY,       STATE_ANY,      SIG_RESET,              init_preprocess,        STATE_ON,                   MODE_MAIN },
        {   MODE_MAIN,      STATE_ON,       SIG_10MS,               di_update_10_ms,        STATE_NO_NEW,               MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,       SIG_10MS,               ai_update_10_ms,        STATE_NO_NEW,               MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,       SIG_10MS,               pwm_process_10_mS,      STATE_NO_NEW,               MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,       SIG_DO_UPDATE,          do_update,              STATE_NO_NEW,               MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,       SIG_100MS,              ai_update_100_ms,       STATE_NO_NEW,               MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,       SIG_250MS,              ai_update_250_ms,       STATE_NO_NEW,               MODE_NO_NEW },
};
//------------------------------------------------------------------------------
static const fsm_table_t can1_tx[] =
{/*         From mode       From state      Got a signal            Execute function        Go to State     Go to Mode  */
        {   MODE_ANY,       STATE_ANY,      SIG_START,              empty_func,             STATE_ON,       MODE_MAIN },
        {   MODE_MAIN,      STATE_ON,       SIG_100MS,              can1_tx_state_proc,     STATE_NO_NEW,   MODE_NO_NEW },
};
//------------------------------------------------------------------------------
static const fsm_table_t can1_tx_dm1[] =
{/*         From mode       From state      Got a signal            Execute function                            Go to State     Go to Mode  */
        {   MODE_ANY,       STATE_ANY,      SIG_START,              empty_func,                                 STATE_OFF,       MODE_MAIN },
        {   MODE_MAIN,      STATE_ANY,      SIG_1000MS,             can1_tx_DM1_proc,                           STATE_WAIT,      MODE_NO_NEW },

//        {   MODE_MAIN,      STATE_ANY,       SIG_1000MS,               TEST_BAM,   	STATE_NO_NEW,    MODE_NO_NEW },
//        {   MODE_MAIN,      STATE_WAIT,     SIG_10MS,               empty_func,                                 STATE_ON,        MODE_NO_NEW },
//        {   MODE_MAIN,      STATE_ANY,      SIG_CAN_J1939_TP_END,   empty_func,                                 STATE_OFF,       MODE_NO_NEW },
};
//------------------------------------------------------------------------------
static const fsm_table_t can1_rx[] =
{/*         From mode       From state      Got a signal                Execute function    Go to State                 Go to Mode  */
        {   MODE_ANY,       STATE_ANY,      SIG_START,                  j1939_init,         STATE_ON,                  MODE_MAIN },
        {   MODE_MAIN,      STATE_ON,       SIG_CAN_J1939_CMD_RX,       can1_rx_cmd_proc,   STATE_NO_NEW,              MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,       SIG_CAN_J1939_CMD_TIMEOUT,  can1_rx_cmd_timeout,STATE_NO_NEW,              MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,       SIG_CAN_J1939_ENG_RX,       j1939_engine_rx,    STATE_NO_NEW,              MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,       SIG_CAN_J1939_ENG_TIMEOUT,  j1939_timeout,      STATE_NO_NEW,              MODE_NO_NEW },
};
//------------------------------------------------------------------------------
static const fsm_table_t al_table[]  =
{/*         From mode       From state      Got a signal            Execute function    Go to State                 Go to Mode  */
        {   MODE_ANY,       STATE_ANY,      SIG_START,              inital_al,         STATE_ON,                    MODE_MAIN },
        {   MODE_MAIN,      STATE_ON,       SIG_10MS,               main_loop_al,      STATE_NO_NEW,                MODE_NO_NEW },
};
//------------------------------------------------------------------------------
fsm_t harvester_table[] =
{
        { io_upd_table,         sizeof(io_upd_table)/sizeof(fsm_table_t),       STATE_NO_NEW,           MODE_NO_NEW },
        { can1_rx,              sizeof(can1_rx)/sizeof(fsm_table_t),            STATE_NO_NEW,           MODE_NO_NEW },
        { can1_tx,              sizeof(can1_tx)/sizeof(fsm_table_t),            STATE_NO_NEW,           MODE_NO_NEW },
        { can1_tx_dm1,          sizeof(can1_tx_dm1)/sizeof(fsm_table_t),        STATE_NO_NEW,           MODE_NO_NEW },
#if 0
        { test_table,           sizeof(test_table)/sizeof(fsm_table_t),         STATE_NO_NEW,           MODE_NO_NEW },
#endif
        { al_table,             sizeof(al_table)/sizeof(fsm_table_t),           STATE_NO_NEW,           MODE_NO_NEW },
        { (fsm_table_t*)NULL,   (int)NULL,                                      (unsigned int)NULL,     (unsigned int)NULL},
};
//------------------------------------------------------------------------------
static void init_preprocess(void)
{
    /* Calibration from flash */
    calibraion_ioctl_t calibraion_ioctl;
    dd_CLBRTN = RSM_open("CLBRTN", FLAG_NONE);
    calibraion_ioctl.address_ram = (uint32_t)&tcu_calibration;
    calibraion_ioctl.size_in_ram = sizeof(tcu_calibration);
    calibraion_ioctl.address_dflash = DFLASH_BEGIN + (DFLASH_SECT_SIZE*2);

    if(ERR_SUCCESS != RSM_ioctl(dd_CLBRTN, ioctlMAKE_CONFIG, (void*)&calibraion_ioctl))
    {
        uint8_t *from = (uint8_t *)&tcu_calibration_default;            /* Default calibration */
        uint8_t *to = (uint8_t *)tcu_control.calibration;
        for(unsigned int i=0;i<sizeof(tcu_calibration_t);++i)
        {
            to[i] = from[i];
        }
        RSM_write(dd_CLBRTN, NULL, (uint32_t)NULL);
    }
    RSM_read(dd_CLBRTN, NULL, (uint32_t)NULL);

    tcu_data.outputs.pwm[PWM_1_1].mode = 1;
    tcu_data.outputs.pwm[PWM_1_2].mode = 1;

    /* Set ema filter start value */
    for(unsigned int i=0;i<sizeof(ema_filter)/sizeof(ema_filter_t);++i)
    {
        float value;
        RSM_read(dd_AI,(void*)&value,ema_filter[i].ai_channel_in);
        *ema_filter[i].ema_out = value;
    }
    adc_complete_callback = tcu_ema_process;                        /* EMA filter process */
    for(unsigned int i=0;i<PWM_TOTAL;++i)                           /* PID config */
    {
        pid.init(i,&pid_config[i]);
        pid.enable(i);
    }
    {
        j1939_dm.lamp(J1939_LS_MIL, J1939_LS_OFF,J1939_LS_FLASH_ON);
        j1939_dm.lamp(J1939_LS_RSL, J1939_LS_OFF,J1939_LS_FLASH_ON);
        j1939_dm.lamp(J1939_LS_AWL, J1939_LS_OFF,J1939_LS_FLASH_ON);
        j1939_dm.lamp(J1939_LS_PL,  J1939_LS_OFF,J1939_LS_FLASH_ON);
#if 0
        j1939_dm.dtc_add(0x12345,5,1,0x1f);
        j1939_dm.dtc_add(0x67892,0x17,0,0x3a);
#endif
    }
    send_signal(SIG_START);
}
//------------------------------------------------------------------------------
static void pwm_process_10_mS(void)                     /* PWM PID 10 mS process */
{
    for(unsigned int i=0;i<PWM_TOTAL;++i)
    {
        uint16_t u16_setpoint;
        switch(tcu_data.outputs.pwm[i].mode)
        {
            case 0:
                u16_setpoint = tcu_data.outputs.pwm[i].setpoint;
                break;
            case 1:
            {
                float f_setpoint;
                pid.set(i,(tcu_data.outputs.pwm[i].setpoint / 1000.0));
                pid.compute(i);
                pid.get(i,&f_setpoint);
                u16_setpoint = (uint16_t)(f_setpoint * MA_2_PWM_RESIZE);
                break;
            }
        }
        RSM_write(dd_pwm,(void*)((uint32_t)u16_setpoint),i);
        tcu_data.outputs.pwm[i].feedback = (uint16_t)(*ema_filter[i].ema_out * 1000);
    }
}
//------------------------------------------------------------------------------
static void ai_update_by_time(unsigned int _utime)
{
    for(int i=0;i<AI_TOTAL;++i)
    {
        int ret;
        ai_iocl_struct_t ai_iocl;
        ai_iocl.ai_num = i;
        ret = RSM_ioctl(dd_AI,ioctlAI_UTIME_READ,(void*)&ai_iocl);
        if((unsigned int)ai_iocl.int_value == _utime)
        {
            float value;
            ai_iocl.ai_num = i;
            ret = RSM_ioctl(dd_AI,ioctlAI_MES_CIR__READ,(void*)&ai_iocl);
            ret = RSM_read(dd_AI,(void*)&value,i);
            switch(ai_iocl.int_value)
            {
                case(  AI_UREF_2V5):
                case(  AI_BTS723W_ST):
                case(  AI_I_PWM):
                case(  AI_CTRL_MINUS_G):
                case(  AI_CTRL_MINUS_OL):
                case(  AI_U5V):
                case(  AI_IMON_5V):
                case(  AI_U12V):
                case(  AI_IMON_12V):
                case(  AI_U24V):
                case(  AI_U6V):
                case(  AI_DI):
                    value *= 1000;
                    break;
                case(  AI_NI):
                case(  AI_TEMPER):
                    value *= 10;
                    break;
                case(  AI_R):
                    break;
            }
            tcu_data.inputs.ai[i].val = (ERR_SUCCESS == ret)?(uint16_t)value:0;
        }
    }
}
//------------------------------------------------------------------------------
static void ai_update_10_ms(void)
{
    ai_update_by_time(10);
}
//------------------------------------------------------------------------------
static void ai_update_100_ms(void)
{
    ai_update_by_time(100);
}
//------------------------------------------------------------------------------
static void ai_update_250_ms(void)
{
    ai_update_by_time(250);
}
//------------------------------------------------------------------------------
static void di_update_10_ms(void)
{
    bool di_turn = FALSE;
    for(int i=0;i<DI_VADC_TOTAL;++i)
    {
        uint8_t tmp;
        RSM_read(dd_DI_VADC, (void*)&tmp, i);
        if(tcu_data.inputs.di[i].val != tmp)
        {
            tcu_data.inputs.di[i].val = tmp;
            di_turn = TRUE;
        }
    }
    if(TRUE == di_turn)send_signal(SIG_DI_TURN);
}
//------------------------------------------------------------------------------
static void do_update(void)
{
    for(int i=0;i<=CTRL_2_34_5V_FUSE1;++i)
    {
        RSM_write(dd_DO,(void*)((tcu_data.outputs.dout[i].setpoint == 1)?DO_ON:DO_OFF),i);
    }
}
//------------------------------------------------------------------------------
static void can1_tx_state_proc(void)
{
    can_message_t can_message;
    if(ERR_SUCCESS == assemble_j1939_id(J1939_PGN_FED904,&can_message))
    {
        can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_6);
        RSM_write(dd_CAN, (void*)&can_message, CAN_1);
    }
}
//------------------------------------------------------------------------------
static void can1_tx_DM1_proc(void)
{
    if (j1939_dm.number > 1)
    {
        uint8_t temp_dm1_tx_buffer[sizeof(j1939_dm.ls) + sizeof(j1939_dm.j1939_dtc[0])*J1939_DTC_NUMB_MAX];
        memcpy(temp_dm1_tx_buffer,(uint8_t*)&j1939_dm.ls,sizeof(j1939_dm.ls));
        memcpy(temp_dm1_tx_buffer+sizeof(j1939_dm.ls),&j1939_dm.j1939_dtc[0],sizeof(j1939_dm.j1939_dtc[0])*j1939_dm.number);
        CAN_j1939_transport_protocol_dt_transmit_request(ADDRESS_BRDCST, (J1939_PGN_FECA04>>8), temp_dm1_tx_buffer, sizeof(j1939_dm.ls) + sizeof(j1939_dm.j1939_dtc[0])*j1939_dm.number);
    }
    else
    {
        can_message_t can_message;
        if(ERR_SUCCESS == assemble_j1939_id(J1939_PGN_FECA04,&can_message))
        {
            can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_6);
            RSM_write(dd_CAN, (void*)&can_message, CAN_1);
        }
    }
}
//------------------------------------------------------------------------------
static void can1_rx_cmd_proc(void)
{
    tcu_command.cmd_connect = true;
    xTimerReset(j1939CmdTimeoutTimerHandle, 0);
}
//------------------------------------------------------------------------------
static void can1_rx_cmd_timeout(void)
{
    tcu_command.cmd_connect = false;
    tcu_command.j1939_diesel.rpm = 0;
}
//------------------------------------------------------------------------------
static void vTimeoutTimerCallBack(TimerHandle_t xTimer)
{
    send_signal((unsigned int)pvTimerGetTimerID(xTimer));
}
//------------------------------------------------------------------------------
static void j1939_init(void)
{
    j1939EngineTimeoutTimerHandle   = xTimerCreate("Eng Timeout", pdMS_TO_TICKS(J1939TIMEOUT),pdFALSE, ( void * ) SIG_CAN_J1939_ENG_TIMEOUT, vTimeoutTimerCallBack);
    xTimerStart(j1939EngineTimeoutTimerHandle, 0);
    j1939CmdTimeoutTimerHandle   = xTimerCreate("Cmd Timeout", pdMS_TO_TICKS(J1939TIMEOUT),pdFALSE, ( void * ) SIG_CAN_J1939_CMD_TIMEOUT, vTimeoutTimerCallBack);
    xTimerStart(j1939CmdTimeoutTimerHandle, 0);
}
//------------------------------------------------------------------------------
static void j1939_engine_rx(void)
{
    tcu_command.j1939_diesel.connect = true;
    xTimerReset(j1939EngineTimeoutTimerHandle, 0);
}
//------------------------------------------------------------------------------
static void j1939_timeout(void)
{
    tcu_command.j1939_diesel.connect = false;
    tcu_command.j1939_diesel.rpm = 0;
}
//------------------------------------------------------------------------------
static void tcu_ema_process(void)
{
    for(unsigned int i=0;i<sizeof(ema_filter)/sizeof(ema_filter_t);++i)
    {
        float value;
        RSM_read(dd_AI,(void*)&value,ema_filter[i].ai_channel_in);
        *ema_filter[i].ema_out = ema_filter[i].ema_alpha * (*ema_filter[i].ema_out) + (1.0 - ema_filter[i].ema_alpha) * value;    /* Canonical way EMA */
    }
}
//------------------------------------------------------------------------------
// функция инициализации прикладного уровня
void inital_al(void)
{
  MiddleWareInital();
}
//------------------------------------------------------------------------------
// Основная функция прикладного уровня
void main_loop_al(void)
{
  MiddleWareStep();
}
