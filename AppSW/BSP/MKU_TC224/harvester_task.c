/*
 * harvester_task.c
 *
 *  Created on: 27 џэт. 2022 у.
 *      Author: 038070
 */

#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"
#include "bsp.h"
#include "can_protocol_detect.h"
#include "can_rsm_protocol.h"
#include "can_j1939_protocol.h"
#include "harvester.h"
#include "acros585.h"
#include "middleware.h"

#define J1939TIMEOUT    (1000)
static TimerHandle_t j1939EngineTimeoutTimerHandle;
//------------------------------------------------------------------------------
static void empty_func(void){};
//------------------------------------------------------------------------------
static void test_10_ms(void);
static void test_250_ms(void);
static void ni_update_250_ms(void);
static void ni_aux_update_250_ms(void);
static void ai_update_10_ms(void);
static void ai_update_100_ms(void);
static void ai_update_250_ms(void);
static void di_update_10_ms(void);
static void do_update(void);
static void pwm_update(void);
static void tx_50_ms(void);
static void tx_100_ms(void);
static void tx_250_ms(void);
static void tx_do_to_pu(void);
static void j1939_init(void);
static void j1939_pgn_0000F6(void);
static void j1939_engine_rx(void);
static void j1939_timeout(void);
static void inital_al(void);
static void DAQ_time_event(void);

//------------------------------------------------------------------------------
static const fsm_table_t test_table[] =
{/*         From mode       From state                  Got a signal            Execute function        Go to State                 Go to Mode  */
        {   MODE_ANY,       STATE_ANY,                  SIG_RESET,              empty_func,             STATE_OFF,                  MODE_MAIN },
        {   MODE_MAIN,      STATE_ANY,                  SIG_250MS,              ni_update_250_ms,       STATE_NO_NEW,               MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ANY,                  SIG_250MS,              ni_aux_update_250_ms,   STATE_NO_NEW,               MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ANY,                  SIG_10MS,               ai_update_10_ms,        STATE_NO_NEW,               MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ANY,                  SIG_100MS,              ai_update_100_ms,       STATE_NO_NEW,               MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ANY,                  SIG_250MS,              ai_update_250_ms,       STATE_NO_NEW,               MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ANY,                  SIG_DO_UPDATE,          do_update,              STATE_NO_NEW,               MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ANY,                  SIG_10MS,               di_update_10_ms,        STATE_NO_NEW,               MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ANY,                  SIG_10MS,               DAQ_time_event,         STATE_NO_NEW,               MODE_NO_NEW },
};
//------------------------------------------------------------------------------
static const fsm_table_t can1_tx[] =
{/*         From mode       From state                  Got a signal            Execute function    Go to State                 Go to Mode  */
        {   MODE_ANY,       STATE_ANY,                  SIG_RESET,              empty_func,         STATE_ON,                  MODE_MAIN },
        {   MODE_MAIN,      STATE_ON,                   SIG_50MS,               tx_50_ms,           STATE_NO_NEW,              MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,                   SIG_100MS,              tx_100_ms,          STATE_NO_NEW,              MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,                   SIG_250MS,              tx_250_ms,          STATE_NO_NEW,              MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,                   SIG_DO_UPDATE,          tx_do_to_pu,        STATE_NO_NEW,              MODE_NO_NEW },
};
//------------------------------------------------------------------------------
static const fsm_table_t eng_table[] =
{/*         From mode       From state                  Got a signal                Execute function    Go to State                 Go to Mode  */
        {   MODE_ANY,       STATE_ANY,                  SIG_RESET,                  j1939_init,         STATE_ON,                    MODE_MAIN },
        {   MODE_MAIN,      STATE_ON,                   SIG_10MS,                   j1939_pgn_0000F6,   STATE_NO_NEW,                MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,                   SIG_CAN_J1939_ENG_RX,       j1939_engine_rx,    STATE_NO_NEW,                MODE_NO_NEW },
        {   MODE_MAIN,      STATE_ON,                   SIG_CAN_J1939_ENG_TIMEOUT,  j1939_timeout,      STATE_NO_NEW,                MODE_NO_NEW },
};
//------------------------------------------------------------------------------
static const fsm_table_t al_table[]  =
{/*         From mode       From state                  Got a signal                Execute function    Go to State                 Go to Mode  */
        {   MODE_ANY,       STATE_ANY,                  SIG_RESET,                  inital_al,         STATE_ON,                    MODE_MAIN },
        {   MODE_MAIN,      STATE_ON,                   SIG_10MS,                   MainAL,            STATE_NO_NEW,                MODE_NO_NEW },
};
//------------------------------------------------------------------------------
fsm_t harvester_table[] =
{
        { test_table,           sizeof(test_table)/sizeof(fsm_table_t),     STATE_NO_NEW,           MODE_NO_NEW },
        { eng_table,            sizeof(eng_table)/sizeof(fsm_table_t),      STATE_NO_NEW,           MODE_NO_NEW },
        { al_table,             sizeof(al_table)/sizeof(fsm_table_t),       STATE_NO_NEW,           MODE_NO_NEW },
        { can1_tx,              sizeof(can1_tx)/sizeof(fsm_table_t),        STATE_NO_NEW,           MODE_NO_NEW },
        { (fsm_table_t*)NULL,   (int)NULL,                                  (unsigned int)NULL,     (unsigned int)NULL},
};
//------------------------------------------------------------------------------
static void test_10_ms(void)
{
    RSM_write(dd_DO, (void*)DO_TOGGLE, CTRL_1_34);
}
static void test_250_ms(void)
{
    RSM_write(dd_DO, (void*)DO_TOGGLE, CTRL_4_01);
    RSM_write(dd_DO, (void*)DO_TOGGLE, CTRL_4_02);
}
static void ni_update_250_ms(void)
{
    for(int i=0;i<NI_TOTAL;++i)
    {
        NiData_t ni_out;
        if(ERR_SUCCESS == RSM_read(dd_NI, (void*)&ni_out, i))
        {
            mku_data.inputs.ni[i].freq = (uint16_t)(ni_out.freq*10);
            mku_data.inputs.ni[i].cntr = (uint16_t)(ni_out.pulses);
        }else
        {
            mku_data.inputs.ni[i].freq = 0;
            mku_data.inputs.ni[i].cntr = 0;
        }
    }
}
static void ni_aux_update_250_ms(void)
{
    for(int i=0;i<NI_AUX_TOTAL;++i)
    {
        NiData_t ni_out;
        if(ERR_SUCCESS == RSM_read(dd_NI_aux, (void*)&ni_out, i))
        {
            mku_data.inputs.ni[NI_TOTAL + i].freq = (uint16_t)(ni_out.freq*10);
            mku_data.inputs.ni[NI_TOTAL + i].cntr = (uint16_t)(ni_out.pulses);
        }else
        {
            mku_data.inputs.ni[NI_TOTAL + i].freq = 0;
            mku_data.inputs.ni[NI_TOTAL + i].cntr = 0;
        }
    }
}
static ai_update_by_time(unsigned int _utime)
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
            mku_data.inputs.ai[i].val = (ERR_SUCCESS == ret)?(uint16_t)value:0;
        }
    }
}
static void ai_update_10_ms(void)
{
    ai_update_by_time(10);
}
static void ai_update_100_ms(void)
{
    ai_update_by_time(100);
}
static void ai_update_250_ms(void)
{
    ai_update_by_time(250);
}
static void di_update_10_ms(void)
{
    bool di_turn = FALSE;
    for(int i=0;i<DI_VADC_TOTAL;++i)
    {
        uint8_t tmp;
        RSM_read(dd_DI_VADC, (void*)&tmp, i);
        if(mku_data.inputs.di[i].val != tmp)
        {
            mku_data.inputs.di[i].val = tmp;
            di_turn = TRUE;
        }
    }
    if(TRUE == di_turn)send_signal(SIG_DI_TURN);
}
static void do_update(void)
{
    for(int i=0;i<=CTRL_4_34;++i)
    {
        RSM_write(dd_DO,(void*)((mku_data.outputs.dout[i].setpoint == 1)?DO_ON:DO_OFF),i);
    }
    pwm_update();
}
static void pwm_update(void)
{
    for(int i=0;i<PWM_TOTAL;++i)
    {
        RSM_write(dd_pwm,(void*)((uint32_t)mku_data.outputs.pwm[i].setpoint),i);
    }
}
static void DAQ_time_event(void)
{
    extern void _DAQprocessor(void);
	_DAQprocessor();
}
//------------------------------------------------------------------------------
static void tx_50_ms(void)
{
    static uint8_t _state=0;
    can_message_t can_message;
    if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_PU,RSM_ID_0x201,&can_message))
    {
        can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_3);
        RSM_write(dd_CAN, (void*)&can_message, CAN_1);
    }
    switch(_state++)
    {
        case 0:
            if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x500,&can_message))
            {
                can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_5);
                RSM_write(dd_CAN, (void*)&can_message, CAN_1);
            }
            if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x501,&can_message))
            {
                can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_5);
                RSM_write(dd_CAN, (void*)&can_message, CAN_1);
            }
            break;
        case 1:
            if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x502,&can_message))
            {
                can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_5);
                RSM_write(dd_CAN, (void*)&can_message, CAN_1);
            }
            if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x503,&can_message))
            {
                can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_5);
                RSM_write(dd_CAN, (void*)&can_message, CAN_1);
            }
            break;
        case 2:
            if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x504,&can_message))
            {
                can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_5);
                RSM_write(dd_CAN, (void*)&can_message, CAN_1);
            }
            if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x505,&can_message))
            {
                can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_5);
                RSM_write(dd_CAN, (void*)&can_message, CAN_1);
            }
            break;
        case 3:
            if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x506,&can_message))
            {
                can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_5);
                RSM_write(dd_CAN, (void*)&can_message, CAN_1);
            }
            if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x507,&can_message))
            {
                can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_5);
                RSM_write(dd_CAN, (void*)&can_message, CAN_1);
            }
            break;
        default:
            if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x508,&can_message))
            {
                can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_5);
                RSM_write(dd_CAN, (void*)&can_message, CAN_1);
            }
            if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x700,&can_message))
            {
                can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_5);
                RSM_write(dd_CAN, (void*)&can_message, CAN_1);
            }
            if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x701,&can_message))
            {
                can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_5);
                RSM_write(dd_CAN, (void*)&can_message, CAN_1);
            }
            _state=0;
            break;
    }
}
static void tx_100_ms(void)
{
    can_message_t can_message;
    if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_PU,RSM_ID_0x600,&can_message))
    {
        can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_4);
        RSM_write(dd_CAN, (void*)&can_message, CAN_1);
    }
    if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x300,&can_message))
    {
        can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_4);
        RSM_write(dd_CAN, (void*)&can_message, CAN_1);
    }
    if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x301,&can_message))
    {
        can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_4);
        RSM_write(dd_CAN, (void*)&can_message, CAN_1);
    }
}
static void tx_250_ms(void)
{
    can_message_t can_message;
    if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_DBK,RSM_ID_0x400,&can_message))
    {
        can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_6);
        RSM_write(dd_CAN, (void*)&can_message, CAN_1);
    }
}
//------------------------------------------------------------------------------
static void tx_do_to_pu(void)
{
    can_message_t can_message;
    if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_PU,RSM_ID_0x200,&can_message))
    {
        can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_3);
        RSM_write(dd_CAN, (void*)&can_message, CAN_1);
    }
    if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_DBK,RSM_ID_0x200,&can_message))
    {
        can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_3);
        RSM_write(dd_CAN, (void*)&can_message, CAN_1);
    }
}
//------------------------------------------------------------------------------
void vTimeoutTimerCallBack(TimerHandle_t xTimer)
{
    send_signal((unsigned int)pvTimerGetTimerID(xTimer));
}
static void j1939_engine_rx(void)
{
    mku_data.engine.connect = true;
    xTimerReset(j1939EngineTimeoutTimerHandle, 0);
}
//------------------------------------------------------------------------------
static void j1939_init(void)
{
    j1939EngineTimeoutTimerHandle   = xTimerCreate("Hrv500MsTimer", pdMS_TO_TICKS(J1939TIMEOUT),pdFALSE, ( void * ) SIG_CAN_J1939_ENG_TIMEOUT, vTimeoutTimerCallBack);
    xTimerStart(j1939EngineTimeoutTimerHandle, 0);
}
static void j1939_pgn_0000F6(void)
{
    can_message_t can_message;
    if((mku_data.engine.setpoint.rpm > mku_data.engine.settings.rpm_min) && (mku_data.engine.setpoint.rpm <= mku_data.engine.settings.rpm_max))
    {
        if(ERR_SUCCESS == assemble_j1939_id(J1939_PGN_0000F6,&can_message))
        {
            can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_1);
            RSM_write(dd_CAN, (void*)&can_message, CAN_2);
        }
    }
}
static void j1939_timeout(void)
{
    mku_data.engine.connect = false;
    mku_data.engine.feedback.rpm = 0;
}
//------------------------------------------------------------------------------
#define DURATION 10
static void inital_al(void)
{
    InitalAL(DURATION);
    MiddleWareInital();
}
