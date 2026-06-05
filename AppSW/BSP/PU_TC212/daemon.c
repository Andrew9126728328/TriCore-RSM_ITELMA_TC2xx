/*
 * daemon.c
 *
 *  Created on: 4 мар. 2022 г.
 *      Author: codegen
 */

/*============================ FreeRTOS Headers ==========================*/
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

/*================================================================================================*/
static TimerHandle_t Harvester10mSTimerHandle;
static TimerHandle_t Harvester100mSTimerHandle;
static TimerHandle_t Harvester500mSTimerHandle;
/*================================================================================================*/
extern QueueHandle_t xcanRxQ;                      /* can Rx Queue */
void vcanRxTask(void *pvParameters __attribute__((unused)))
{
    can_message_t can_message;
    while(NULL != xcanRxQ)
    {
        if( pdPASS == xQueueReceive( xcanRxQ, &can_message ,( TickType_t ) 250 ) )
        {
            if(ERR_SUCCESS == CAN_protocol_detect(&can_message))
            {

            }
        }
    }
}
/*================================================================================================*/
static void vHarvesterTimerCallBack(TimerHandle_t xTimer)
{
    send_signal((unsigned int)pvTimerGetTimerID(xTimer));
}
/*================================================================================================*/
void vDaemonTask(void *pvParameters __attribute__((unused)))
{
    vTaskDelay(300);
    unsigned int dimming = 0;
    unsigned int do_ch = CTRL1_01;
#if (KBD_COL_TOTAL*KBD_ROW_TOTAL) <= 32
    unsigned int scancode;
#else
#error: KeyBoard Scan Code Too Long
#endif

    memset(&pu_data, 0,sizeof(pu_data));

    if (dd_DO == NULL_PTR)                      /* if DO has not been initialized */
    {
        dd_DO = RSM_open("DO", FLAG_NONE);
    }
    /* backlight */
    RSM_write(dd_DO, (void*)DO_ON, LED_DIM_EN);
    if (dd_DI_MUX == NULL_PTR)                      /* if DO has not been initialized */
    {
        dd_DI_MUX = RSM_open("DI_MUX", FLAG_RTOS);
    }
    if (dd_AI == NULL_PTR)                          /* if AI has not been initialized */
    {
        dd_AI = RSM_open("AI", FLAG_NONE);
    }
    if (dd_DI_VADC == NULL_PTR)                      /* if DI has not been initialized */
    {
        dd_DI_VADC = RSM_open("DI_VADC", FLAG_RTOS);
    }
    if (dd_pwm == NULL_PTR)                      /* if AI has not been initialized */
        {
            dd_pwm = RSM_open("PWM", FLAG_NONE);
        }
    if (dd_KBD == NULL_PTR)                      /* if KeyBoard has not been initialized */
    {
        dd_KBD = RSM_open("KBD", FLAG_RTOS);
    }
    if (dd_CAN == NULL_PTR)                      /* if KeyBoard has not been initialized */
	{
		dd_CAN = RSM_open("CAN", FLAG_RTOS);
	}
    {
    	TaskHandle_t xcanRxTaskHandle = NULL;
    	if (pdTRUE == xTaskCreate(vcanRxTask,"CAN_RX",configMINIMAL_STACK_SIZE * 2,(void *) NULL,tskIDLE_PRIORITY + 3,&xcanRxTaskHandle))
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
            Harvester10mSTimerHandle    = xTimerCreate("Hrv10MsTimer",  pdMS_TO_TICKS(10),      pdTRUE, ( void * ) SIG_10MS, vHarvesterTimerCallBack);
            Harvester100mSTimerHandle   = xTimerCreate("Hrv100MsTimer", pdMS_TO_TICKS(100),     pdTRUE, ( void * ) SIG_100MS, vHarvesterTimerCallBack);
            Harvester500mSTimerHandle   = xTimerCreate("Hrv500MsTimer", pdMS_TO_TICKS(500),     pdTRUE, ( void * ) SIG_500MS, vHarvesterTimerCallBack);
            xTimerStart(Harvester10mSTimerHandle, 0);
            xTimerStart(Harvester100mSTimerHandle, 0);
            xTimerStart(Harvester500mSTimerHandle, 0);
        }
        else
        {

        }
    }
    for (;;)
    {
        if( xQueueReceive( xkeyboardQ, &pu_data.key_board.scancode ,( TickType_t ) 500 ) == pdPASS )
        {
            send_signal(SIG_KBD_TURN);
        }
        else
        {

        }
    }
    vTaskSuspend( NULL); /* This task is no longer needed */
}
