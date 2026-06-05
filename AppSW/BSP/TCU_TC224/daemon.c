/*
 * daemon.c
 *
 *  Created on: 9 апр. 2022 г.
 *      Author: 038070
 */
/*============================ FreeRTOS Headers ==========================*/
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "mcal.h"
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"

#include "bsp.h"
#include "harvester.h"
#include "harvester_task.h"
#include "can_protocol_detect.h"

#include "can_j1939_transport_protocol.h"

static TimerHandle_t Harvester10mSTimerHandle   = NULL;
static TimerHandle_t Harvester50mSTimerHandle   = NULL;
static TimerHandle_t Harvester100mSTimerHandle  = NULL;
static TimerHandle_t Harvester250mSTimerHandle  = NULL;
static TimerHandle_t Harvester500mSTimerHandle  = NULL;
static TimerHandle_t Harvester1000mSTimerHandle = NULL;

extern QueueHandle_t xcanRxQ[CAN_TOTAL];                  /* can Rx Queue */
extern void _InitCCPMonitor(void);
void vcan1RxTask(void *pvParameters __attribute__((unused)))
{
    can_message_t can_message;
//    _InitCCPMonitor();
    while(NULL != xcanRxQ[CAN_1])
    {
        if( pdPASS == xQueueReceive( xcanRxQ[CAN_1], &can_message ,( TickType_t ) 250 ) )
        {
            if(ERR_SUCCESS == CAN_protocol_detect(&can_message))
            {

            }
        }
    }
}
void vcan2RxTask(void *pvParameters __attribute__((unused)))
{
    can_message_t can_message;
    while(NULL != xcanRxQ[CAN_2])
    {
        if( pdPASS == xQueueReceive( xcanRxQ[CAN_2], &can_message ,( TickType_t ) 250 ) )
        {
            if(ERR_SUCCESS == CAN_protocol_detect(&can_message))
            {

            }
        }
    }
}

static void vHarvesterTimerCallBack(TimerHandle_t xTimer)
{
    send_signal((unsigned int)pvTimerGetTimerID(xTimer));
}
void vDaemonTask(void *pvParameters __attribute__((unused)))
{
    vTaskDelay(300);
    if (dd_DFLASH == NULL_PTR)                      /* if DO has not been initialized */
    {
        dd_DFLASH = RSM_open("DFLASH", FLAG_RTOS);
    }
    if (dd_DO == NULL_PTR)                      /* if DO has not been initialized */
    {
        dd_DO = RSM_open("DO", FLAG_NONE);
    }
    if (dd_AI == NULL_PTR)                      /* if AI has not been initialized */
    {
        dd_AI = RSM_open("AI", FLAG_NONE);
    }
    if (dd_DI_VADC == NULL_PTR)                 /* if DI has not been initialized */
    {
        dd_DI_VADC = RSM_open("DI_VADC", FLAG_RTOS);
    }
    if (dd_pwm == NULL_PTR)                      /* if PWM has not been initialized */
    {
        dd_pwm = RSM_open("PWM", FLAG_NONE);
    }
    if (dd_CAN == NULL_PTR)                      /* if CAN has not been initialized */
    {
        dd_CAN = RSM_open("CAN", FLAG_RTOS);
    }
    {
        TaskHandle_t xcanRxTaskHandle = NULL;
        if (pdTRUE != xTaskCreate(vcan1RxTask,"CAN1_RX",configMINIMAL_STACK_SIZE * 2,(void *) NULL,tskIDLE_PRIORITY + 3,&xcanRxTaskHandle))
        {

        }
        xcanRxTaskHandle = NULL;
        if (pdTRUE != xTaskCreate(vcan2RxTask,"CAN2_RX",configMINIMAL_STACK_SIZE * 2,(void *) NULL,tskIDLE_PRIORITY + 3,&xcanRxTaskHandle))
        {

        }

        TaskHandle_t xTransportProtocolTaskHandle = NULL;
        if (pdTRUE != xTaskCreate(vTransportProtocolTask,"TransportProtocol",configMINIMAL_STACK_SIZE * 4,(void *) NULL,tskIDLE_PRIORITY + 1,&xTransportProtocolTaskHandle))
        {

        }
    }
    {
        TaskHandle_t xHarvesterTaskHandle = NULL;
        if (pdTRUE == xTaskCreate(vHarvesterTask,"Harvester",configMINIMAL_STACK_SIZE * 2,(void *) harvester_table,tskIDLE_PRIORITY + 4,&xHarvesterTaskHandle))
        {
            send_signal(SIG_RESET);
            Harvester10mSTimerHandle    = xTimerCreate("Hrv10MsTimer",  pdMS_TO_TICKS(10),      pdTRUE, ( void * ) SIG_10MS,  vHarvesterTimerCallBack);
            Harvester50mSTimerHandle    = xTimerCreate("Hrv50MsTimer",  pdMS_TO_TICKS(50),      pdTRUE, ( void * ) SIG_50MS,  vHarvesterTimerCallBack);
            Harvester100mSTimerHandle   = xTimerCreate("Hrv100MsTimer", pdMS_TO_TICKS(100),     pdTRUE, ( void * ) SIG_100MS, vHarvesterTimerCallBack);
            Harvester250mSTimerHandle   = xTimerCreate("Hrv250MsTimer", pdMS_TO_TICKS(250),     pdTRUE, ( void * ) SIG_250MS, vHarvesterTimerCallBack);
            Harvester500mSTimerHandle   = xTimerCreate("Hrv500MsTimer", pdMS_TO_TICKS(500),     pdTRUE, ( void * ) SIG_500MS, vHarvesterTimerCallBack);
            Harvester1000mSTimerHandle  = xTimerCreate("Hrv500MsTimer", pdMS_TO_TICKS(1000),    pdTRUE, ( void * ) SIG_1000MS,vHarvesterTimerCallBack);
            xTimerStart(Harvester10mSTimerHandle, 0);
            xTimerStart(Harvester50mSTimerHandle, 0);
            xTimerStart(Harvester100mSTimerHandle, 0);
            xTimerStart(Harvester250mSTimerHandle, 0);
            xTimerStart(Harvester500mSTimerHandle, 0);
            xTimerStart(Harvester1000mSTimerHandle, 0);
        }
        else
        {

        }
    }
    for(;;)
    {
        vTaskDelay(1000);
    }
    vTaskSuspend( NULL); /* This task is no longer needed */
}
