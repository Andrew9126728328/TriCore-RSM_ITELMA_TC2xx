/*
 * harvester.h
 *
 *  Created on: 27 џэт. 2022 у.
 *      Author: 038070
 */

#ifndef HARVESTER_H_
#define HARVESTER_H_

#include "harvester_task.h"

//------------------------------------------------------------------------------
enum {
    SIG_NONE = 0,
    SIG_RESET,
    SIG_START,
    SIG_STOP,
    SIG_5MS,
    SIG_10MS,
    SIG_25MS,
    SIG_50MS,
    SIG_100MS,
    SIG_250MS,
    SIG_500MS,
    SIG_1000MS,
    SIG_CAN_RX_RSM_P2P_0x200,
    SIG_CAN_RX_RSM_P2P_0x201,
    SIG_CAN_RX_RSM_P2P_0x600,
    SIG_CAN_RSM_BRC_RX,
    SIG_CAN_J1939_ENG_RX,
    SIG_CAN_J1939_ENG_TIMEOUT,
    SIG_CAN_J1939_JSTCK_RX,
    SIG_CAN_J1939_CMD_RX,
    SIG_CAN_J1939_CMD_TIMEOUT,
    SIG_CAN_J1939_TP_END,
    SIG_NI_AUX_TIMEOUT,
    SIG_DI_TURN,
    SIG_DO_UPDATE,
    SIG_DO_ST_TURN,
    SIG_KBD_TURN,
/************************** End Of Signals ****************************************/
    SIG_TOTAL           /* Number of signals */
};
//------------------------------------------------------------------------------
enum {
/*************************** Common States ***************************************/
    STATE_NO_NEW = 0,
    STATE_ANY,
    STATE_INIT,
    STATE_OFF,
    STATE_ON,
    STATE_WAIT,
    STATE_FAULT,

/************************** End Of States ****************************************/
    STATE_TOTAL,        /* Number of states */
};
enum {
    /*************************** Common Modes ***************************************/
        MODE_NO_NEW = 0,
        MODE_ANY,
        MODE_MAIN,
        MODE_ALT,
        MODE_AJUST,
        MODE_TEST,
    /************************** End Of Modes ****************************************/
        MODE_TOTAL,         /* Number of modes */
};

/* Table of States for Finite-State Machine */
typedef void (*fuction_pointer_t)(void);
typedef struct{
    unsigned int        current_mode;
    unsigned int        current_state;
    unsigned int        received_signal;
    fuction_pointer_t   execute_function;
    unsigned int        next_state;
    unsigned int        next_mode;
}fsm_table_t;
/* List of Finite-State Machines */
typedef struct{
    const fsm_table_t   *state_table;
    unsigned int        size_of_table;
    unsigned int        current_state;
    unsigned int        current_mode;
}fsm_t;

extern fsm_t harvester_table[];

void vHarvesterTask(void *pvParameters );       /* FREERTOS task for harvester finite-state machine */
void send_signal(unsigned int sig);

#endif /* HARVESTER_H_ */
