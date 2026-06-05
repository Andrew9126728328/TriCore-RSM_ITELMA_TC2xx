/*
 * can_task.h
 *
 *  Created on: 7 апр. 2022 г.
 *      Author: 038070
 */

#ifndef APPSW_BSP_MKU_TC224_CAN_H_
#define APPSW_BSP_MKU_TC224_CAN_H_

//#include <stdint.h>
#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

typedef struct
{
    uint32_t    canID:29;
    uint32_t    ext:1;
    uint32_t    rtr:1;
    uint32_t    dlc:4;
    union
    {
        uint64_t    data64[1];
        uint32_t    data32[2];
        uint16_t    data16[4];
        uint8_t     data8[8];
    };

}can_message_t;

extern const Peripheral_Descriptor_t CAN;       /* can device descriptor */
extern Peripheral_Descriptor_t* dd_CAN;         /* can device descriptor pointer */
extern QueueHandle_t xcanRxQ[CAN_TOTAL];                   /* can Rx Queue */

#endif /* APPSW_BSP_MKU_TC224_CAN_H_ */
