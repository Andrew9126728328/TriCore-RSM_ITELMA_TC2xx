/*
 * harvester.c
 *
 *  Created on: 27 џэт. 2022 у.
 *      Author: 038070
 */
#include "applicationconfig.h"
#include "harvester.h"
#include "harvester_task.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "timers.h"

#define HARVESTER_QUEUE_LENGTH  128


QueueHandle_t xHarvesterQ = NULL;

/* The main procedure of event driven of finite-states machine */
static void harvester_process(fsm_t *harvester_table,unsigned int signal)   /* Pointer to harvester state table and signal */
{
    for(fsm_t *fsm = harvester_table;fsm->state_table;++fsm)            /* Step through the all state tables of harvester */
    {
        const fsm_table_t *fsm_table = fsm->state_table;
        for(unsigned int j = 0;j<fsm->size_of_table;++j,++fsm_table)             /* Find the received signal in the state table */
        {
            if(signal == fsm_table->received_signal)                    /* Signat was found! */
            {
                if((fsm->current_mode == fsm_table->current_mode) || (fsm_table->current_mode == MODE_ANY))             /* Check MODE */
                {
                    if((fsm->current_state == fsm_table->current_state) || (fsm_table->current_state == STATE_ANY))     /* Check STATE */
                    {
                        fsm_table->execute_function();                              /* If MODE & STATE matches -> execute function() */
                        if(fsm_table->next_state != STATE_NO_NEW)
                        {
                            fsm->current_state = fsm_table->next_state;             /* Change STATE if needed */
                        }
                        if(fsm_table->next_mode != MODE_NO_NEW)
                        {
                            fsm->current_mode = fsm_table->next_mode;               /* Change MODE if needed */
                        }
//                        break;
                    }
                }
            }
        }
    }
}
void vHarvesterTask(void *pvParameters )
{
    fsm_t *harvester_table = pvParameters;
    unsigned int signal;
    xHarvesterQ = xQueueCreate(HARVESTER_QUEUE_LENGTH, sizeof(unsigned int));
    while(NULL != xHarvesterQ)
    {
        if(xQueueReceive( xHarvesterQ, &signal, 500) == pdTRUE)         /* Signal Received */
        {
            harvester_process(harvester_table,signal);                  /* Signal processing */
        }else
        {
            /* Timeout of FSM */
        }
    }
    vTaskSuspend( NULL );  /* This task is no longer needed */
}

void send_signal(unsigned int sig)
{
    if(xHarvesterQ)
    {
        xQueueSend( xHarvesterQ, &sig, 0 );
    }
}
