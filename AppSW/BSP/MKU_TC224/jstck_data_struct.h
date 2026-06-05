/*
 * jstck.h
 *
 *  Created on: 13 мая 2022 г.
 *      Author: 038070
 */

#ifndef APPSW_BSP_MKU_TC224_JSTCK_DATA_STRUCT_H_
#define APPSW_BSP_MKU_TC224_JSTCK_DATA_STRUCT_H_

#include "drivers_HW_config.h"

typedef struct
{
    uint8_t quick_stop;
    uint8_t key[JSTCK_KEY_NUMBER];
}jstck_data_t;

extern jstck_data_t jstck_data;

#endif /* APPSW_BSP_MKU_TC224_JSTCK_DATA_STRUCT_H_ */
