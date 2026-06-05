/*
 * harvester_task.c
 *
 *  Created on: 27 џэт. 2022 у.
 *      Author: 038070
 */

#include <stdlib.h>
#include "bsp.h"
#include "can_protocol_detect.h"
#include "can_rsm_protocol.h"
#include "can_j1939_protocol.h"
#include "harvester.h"
//------------------------------------------------------------------------------
static void empty_func(void){};
//------------------------------------------------------------------------------
void turn_kbd(void);
void repeat_kbd(void);
void turn_di(void);
void repeat_500_ms(void);
void pu_indata_func(void);
void can_rx_rsm_p2p_0x200(void);
void can_rx_rsm_p2p_0x201(void);
void can_rx_rsm_p2p_0x600(void);
void can_rx_rsm_brcast(void);
//------------------------------------------------------------------------------
static const fsm_table_t keyboard_table[] =
{/*         From mode       From state                  Got a signal            Execute function    Go to State                 Go to Mode  */
        {   MODE_ANY,       STATE_ANY,                  SIG_RESET,              empty_func,         STATE_ON,                   MODE_MAIN },
        {   MODE_MAIN,      STATE_ON,                   SIG_KBD_TURN,           turn_kbd,           STATE_NO_NEW,               MODE_MAIN },
        {   MODE_MAIN,      STATE_ON,                   SIG_500MS,              repeat_kbd,         STATE_NO_NEW,               MODE_MAIN },
};
//------------------------------------------------------------------------------
static const fsm_table_t pu_indata[] =
{/*         From mode       From state                  Got a signal            Execute function    Go to State                 Go to Mode  */
        /********************************************** Store input data into pu image ******************************************************/
        {   MODE_ANY,       STATE_ANY,                  SIG_RESET,                  empty_func,             STATE_ON,                   MODE_MAIN },
        {   MODE_ANY,       STATE_ON,                   SIG_10MS,                   pu_indata_func,         STATE_NO_NEW,               MODE_MAIN },
        {   MODE_MAIN,      STATE_ON,                   SIG_DI_TURN,                turn_di,                STATE_NO_NEW,               MODE_MAIN },
        {   MODE_MAIN,      STATE_ON,                   SIG_500MS,                  repeat_500_ms,          STATE_NO_NEW,               MODE_MAIN },
};
//------------------------------------------------------------------------------
static const fsm_table_t pu_can_rx[] =
{/*         From mode       From state                  Got a signal            Execute function    Go to State                 Go to Mode  */
        /********************************************** CAN Rx Job **************************************************************************/
        {   MODE_ANY,       STATE_ANY,                  SIG_RESET,                  empty_func,             STATE_ON,                   MODE_MAIN },
        {   MODE_ANY,       STATE_ON,                   SIG_CAN_RX_RSM_P2P_0x200,   can_rx_rsm_p2p_0x200,   STATE_NO_NEW,               MODE_MAIN },
        {   MODE_ANY,       STATE_ON,                   SIG_CAN_RX_RSM_P2P_0x201,   can_rx_rsm_p2p_0x201,   STATE_NO_NEW,               MODE_MAIN },
        {   MODE_ANY,       STATE_ON,                   SIG_CAN_RX_RSM_P2P_0x600,   can_rx_rsm_p2p_0x600,   STATE_NO_NEW,               MODE_MAIN },
        {   MODE_ANY,       STATE_ON,                   SIG_CAN_RSM_BRC_RX,         can_rx_rsm_brcast,      STATE_NO_NEW,               MODE_MAIN },
};
//------------------------------------------------------------------------------
fsm_t harvester_table[] =
{
        { keyboard_table,                       sizeof(keyboard_table)/sizeof(fsm_table_t),             STATE_NO_NEW,           MODE_NO_NEW },
        { pu_indata,                            sizeof(pu_indata)/sizeof(fsm_table_t),                  STATE_NO_NEW,           MODE_NO_NEW },
        { pu_can_rx,                            sizeof(pu_can_rx)/sizeof(fsm_table_t),                  STATE_NO_NEW,           MODE_NO_NEW },
        { (fsm_table_t*)NULL,                   (int)NULL,                                              (unsigned int)NULL,     (unsigned int)NULL},
};
//------------------------------------------------------------------------------
static void kbd_tx(uint64_t prio)
{
    can_message_t can_message;
    if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x1000,&can_message))
    {
        can_message.canID |= prio;
        RSM_write(dd_CAN, (void*)&can_message, CAN_0);
    }
    RSM_ioctl(dd_KBD, ioctlKBD_TIMER_RESET, (void*)NULL);
}
//------------------------------------------------------------------------------
void turn_kbd(void)
{
    kbd_tx(SET_CAN_J1939_PRIO(CAN_J1939_PRIO_3));
}
//------------------------------------------------------------------------------
void repeat_kbd(void)
{
    kbd_tx(SET_CAN_J1939_PRIO(CAN_J1939_PRIO_7));
}
//------------------------------------------------------------------------------
static void di_tx(uint64_t prio)
{
    can_message_t can_message;
    if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x100,&can_message))
    {
        can_message.canID |= prio;
        RSM_write(dd_CAN, (void*)&can_message, CAN_0);
    }
}
//------------------------------------------------------------------------------
void turn_di(void)
{
    di_tx(SET_CAN_J1939_PRIO(CAN_J1939_PRIO_3));
}
//------------------------------------------------------------------------------
static void repeat_di(void)
{
    di_tx(SET_CAN_J1939_PRIO(CAN_J1939_PRIO_7));
}
//------------------------------------------------------------------------------
static void repeat_ai(void)
{
    can_message_t can_message;
    if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x500,&can_message))
    {
        can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_7);
        RSM_write(dd_CAN, (void*)&can_message, CAN_0);
    }
    if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,RSM_ID_0x501,&can_message))
    {
        can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_7);
        RSM_write(dd_CAN, (void*)&can_message, CAN_0);
    }
}
//------------------------------------------------------------------------------
static void repeat_status(void)
{
    enum
    {
        TX_STATUS_STEP_1 = 0,
        TX_STATUS_STEP_2
    };
    static int step;
    uint16_t rsm_id = 0;
    switch(step++)
    {
        case TX_STATUS_STEP_1:
            rsm_id = RSM_ID_0x300;
            break;
        case TX_STATUS_STEP_2:
            rsm_id = RSM_ID_0x301;
            break;
        default:
            step = TX_STATUS_STEP_1;
            break;
    }
    if(rsm_id)
    {
        can_message_t can_message;
        if(ERR_SUCCESS == assemble_rsm_id(ADDRESS_BRCST_RSM,rsm_id,&can_message))
        {
            can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_7);
            RSM_write(dd_CAN, (void*)&can_message, CAN_0);
        }
    }
}
//------------------------------------------------------------------------------
void repeat_500_ms(void)
{
    repeat_di();
    repeat_ai();
    repeat_status();
}
//------------------------------------------------------------------------------
void pu_indata_func(void)
{
    for(int i=0;i<AI_TOTAL;++i)
    {
        float tmp;
        RSM_read(dd_AI, (void*)&tmp, i);
        pu_data.inputs.ai[i].val = (uint16_t)tmp;
    }
    {
        bool di_turn = FALSE;
        for(int i=0;i<DI_VADC_TOTAL;++i)
        {
            uint8_t tmp;
            RSM_read(dd_DI_VADC, (void*)&tmp, i);
            if(pu_data.inputs.di[i].val != tmp)
            {
                pu_data.inputs.di[i].val = tmp;
                di_turn = TRUE;
            }
        }
        if(TRUE == di_turn)send_signal(SIG_DI_TURN);
    }
    {
        for(int i=0;i<DI_MUX_TOTAL;++i)
        {
            pu_data.outputs.dout[i+CTRL1_01].status = (pu_data.inputs.di_mux & (1<<i))?1:0;
        }
    }
}
//------------------------------------------------------------------------------
void can_rx_rsm_p2p_0x200(void)
{

    for(int i=CTRL1_01;i<=CTRL1_23;++i)
    {
        RSM_write(dd_DO, (void*)((pu_data.outputs.dout[i].setpoint == 1)?DO_ON:DO_OFF), i);
    }
}
//------------------------------------------------------------------------------
void can_rx_rsm_p2p_0x201(void)
{
    for(int i=LED_1;i<=LED_6;++i)
    {
        RSM_write(dd_DO, (void*)((pu_data.outputs.dout[i].setpoint == 1)?DO_ON:DO_OFF), i);
    }
}
//------------------------------------------------------------------------------
void can_rx_rsm_p2p_0x600(void)
{
    /* backlight */
    RSM_write(dd_DO, (void*)DO_ON, LED_DIM_EN);
    RSM_write(dd_pwm, (void*)((int)pu_data.outputs.pwm[0].setpoint), PWM_00);
}
//------------------------------------------------------------------------------
void can_rx_rsm_brcast(void)
{

}
//------------------------------------------------------------------------------
