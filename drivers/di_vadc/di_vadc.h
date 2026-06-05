/*
 * di_vadc.h
 *
 *  Created on: 4 мая 2022 г.
 *      Author: 038070
 */

#ifndef DRIVERS_DI_VADC_DI_VADC_H_
#define DRIVERS_DI_VADC_DI_VADC_H_


#include <stdint.h>
#include <stdbool.h>
#include "device_common.h"

/*
 * Structure For driver ioctl(dd_DI_VADC, ulRequest, di_vadc_iocl_struct_t*)
 * Example:
 *          di_vadc_iocl_config_t di_vadc_iocl_config = {.ndx=DI_2_02, .threshold=2.5, .hysteresis=0.2};
 *          ioctl(dd_DI_VADC, ioctlSET_INPUT_THRESHOLD, &di_vadc_iocl_config);
 * Sets threshold as 2.5 with hysteresis 20% at DI_2_20 input
 */
typedef struct
{
    uint16_t    ndx;
    float       threshold;
    float       hysteresis;
}di_vadc_iocl_config_t;
extern const Peripheral_Descriptor_t DI_VADC;    /* DI vadc device descriptor */
extern Peripheral_Descriptor_t* dd_DI_VADC;      /* DI vadc device descriptor pointer */

#endif /* DRIVERS_DI_VADC_DI_VADC_H_ */
