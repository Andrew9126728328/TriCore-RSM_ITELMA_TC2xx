/*
 * can_task.c
 *
 *  Created on: 7 апр. 2022 г.
 *      Author: 038070
 */
/*============================ FreeRTOS Headers ==========================*/
#include "mcal.h"
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"

#include "bsp.h"

/*================================================================================================*/

#define CAN_RX_QUEUE_LENGTH     (32)
#define CAN_TX_QUEUE_LENGTH     (32)

QueueHandle_t xcanRxQ[CAN_TOTAL];                       /* can Rx Queue */
QueueHandle_t xcanTxQ[CAN_TOTAL];                       /* can Tx Queue */
Peripheral_Descriptor_t* dd_CAN = NULL;                 /* can device descriptor pointer */
static bool isOpened = FALSE;

static unsigned int can_init(const unsigned int ulFlags);
static unsigned int can_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int can_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int can_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue );
static void vcanTxTask(void *pvParameters __attribute__((unused)));

const Peripheral_Descriptor_t CAN =         /* can device descriptor */
{
        .signature = SIGN_CAN,
        .open = can_init,
        .read = can_read,
        .write = can_write,
        .ioctl = can_ioctl
};

/*================================================================================================*/
static unsigned int can_init(const unsigned int ulFlags)
{
    unsigned int ret = ERR_NOT_INIT;
    if(!isOpened)
    {
        for(int can_ndx=0;can_ndx<CAN_TOTAL;++can_ndx)
        {
            switch(ulFlags)
            {
                case FLAG_RTOS:
                    xcanRxQ[can_ndx] = xQueueCreate(CAN_RX_QUEUE_LENGTH, sizeof(can_message_t));
                    xcanTxQ[can_ndx] = xQueueCreate(CAN_TX_QUEUE_LENGTH, sizeof(can_message_t));
                    if((xcanRxQ[can_ndx] != NULL) && (xcanTxQ[can_ndx] != NULL))
                    {
                        if(ll_can_init(can_ndx) == ERR_SUCCESS)
                        {
                            TaskHandle_t xcanTxTaskHandle = NULL;
                            if(pdTRUE == xTaskCreate(vcanTxTask,"CAN_Tx",configMINIMAL_STACK_SIZE * 2,(void *) can_ndx,tskIDLE_PRIORITY,&xcanTxTaskHandle))
                            {
                                isOpened = TRUE;
                                ret = ERR_SUCCESS;
                            }
                        }
                    }
                    break;
                default:
                    break;
            }
        }
    }
    else
    {
        ret = ERR_REQUEST;
    }
    return ret;

}
static unsigned int can_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
    int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == CAN.signature) && isOpened)  /* Check descriptor */
    {
        ret = ERR_REQUEST;
        if((pvBuffer != NULLPTR) && (xBytes < CAN_TOTAL))    /* check number */
        {

            ret = ERR_SUCCESS;
        }
    }
    return ret;
}
static unsigned int can_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
    unsigned int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == CAN.signature) && isOpened)                  /* Check descriptor */
    {
        ret = ERR_REQUEST;
        if((pvBuffer != NULLPTR) && (xBytes < CAN_TOTAL))
        {
        	can_message_t *can_message = (can_message_t*)pvBuffer;
        	if(NULL != xcanTxQ[xBytes])xQueueSend( xcanTxQ[xBytes], can_message, 0 );
        }
    }
    return ret;
}
static unsigned int can_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue )
{
    IFX_UNUSED_PARAMETER(pvValue);
    unsigned int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == CAN.signature) && isOpened)                  /* Check descriptor */
    {
        ret = ERR_REQUEST;
    }
    return ret;
}
static void vcanTxTask(void *pvParameters)
{
    unsigned int can_ndx = (unsigned int)pvParameters;
	can_message_t can_message;
	for(;NULL != xcanTxQ;)
	{
		if( pdPASS == xQueueReceive( xcanTxQ[can_ndx], &can_message ,( TickType_t ) 250 ) )
		{
			while(ll_can_send(can_ndx,&can_message) != ERR_SUCCESS)
			{
				taskYIELD();
			}
		}
	}
}
