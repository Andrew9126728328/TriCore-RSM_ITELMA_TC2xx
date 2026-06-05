/*====================================================================
* Project:  Board Support Package (BSP) examples
* Function: empty main function
*
* Copyright HighTec EDV-Systeme GmbH 1982-2019
*====================================================================*/
/*============================ Standard libraries Headers ================*/
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/*============================ FreeRTOS Headers ==========================*/
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "semphr.h"
/*============================ User libraries Headers ====================*/
#include "bsp.h"
#include "interrupts.h"

#include "daemon.h"
/*========================================================================*/

const char proj_vendor[]    = PROJ_VENDOR;
const char proj_name[]      = PROJ_NAME;

const char proj_version[]   = PROJ_VER_STRING(PROJ_VER_MAJOR, PROJ_VER_MINOR, PROJ_VER_REVISION);
const char proj_date[]      = __DATE__;
const char proj_time[]      = __TIME__;

cpu_config_t     *cpu_config;

uint8_t *J1939_SW_ID_X_str;
const uint32_t J1939_SW_ID_X_str_size = sizeof(proj_name)+sizeof(proj_version)+sizeof(proj_date);
/*================================================================================================*/

int main(void)
{

    TaskHandle_t xDaemonTaskHandle = NULL;

    mcal_dma_init();                            /* Initialization DMA. One call for all DMA consumers. */
    mcal_interrupt_init();                      /* Setup interrupt handlers */

    cpu_config = pvPortMalloc(sizeof(cpu_config_t));
    cpu_config->Load = 0;
    cpu_config->uptime = 0;

    J1939_SW_ID_X_str = pvPortMalloc(sizeof(proj_name)+sizeof(proj_version)+sizeof(proj_date));
    memcpy(J1939_SW_ID_X_str,proj_name,sizeof(proj_name));
    J1939_SW_ID_X_str[sizeof(proj_name)-1] = ':';
    memcpy(&J1939_SW_ID_X_str[sizeof(proj_name)],proj_version,sizeof(proj_version));
    J1939_SW_ID_X_str[sizeof(proj_name)+sizeof(proj_version)-1] = ':';
    memcpy(&J1939_SW_ID_X_str[sizeof(proj_name)+sizeof(proj_version)],proj_date,sizeof(proj_date));

    if(mcal_main_system_start((cpu_config)))	/* cpu_config - bad pointer */
    {

    }
    if (pdTRUE == xTaskCreate(vDaemonTask,"DAEMON",configMINIMAL_STACK_SIZE * 8,(void *) NULL,tskIDLE_PRIORITY + 1,&xDaemonTaskHandle))
    {
        vTaskStartScheduler();
    }
    // The following line should never be reached.
    while (1)
    {
        portNOP();
    }
    return EXIT_SUCCESS;
}

void vApplicationTickHook(void)
{
    ++cpu_config->uptime;
}
void vApplicationIdleHook(void)
{
    static struct
    {
        unsigned long _counter;
        unsigned int _last_tick;
        unsigned int _max_count;
    }load_calc = {0};
    load_calc._counter++;
	if((load_calc._last_tick + 250) < xTaskGetTickCount())
	{ //  250  (250    )
	    load_calc._last_tick = xTaskGetTickCount();
	    if(load_calc._counter > load_calc._max_count) load_calc._max_count = load_calc._counter;          //
	    cpu_config->Load = 1000 * (load_calc._max_count - load_calc._counter) / load_calc._max_count;        //
	    load_calc._counter = 0;
	    cpu_config->heap_free = xPortGetFreeHeapSize();
	}

}

void vApplicationStackOverflowHook(TaskHandle_t *pxTask __attribute__((unused)),
        signed char *pcTaskName __attribute__((unused)))
{
    while (1)
    {
        portNOP();
    }
}
