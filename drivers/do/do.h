
/*
 * do.h
 *
 *  Created on: 28 марта 2020 г.
 *      Author: 038070
 */

#ifndef DO_H_
#define DO_H_

#include <stdint.h>
#include <stdbool.h>
#include "device_common.h"


enum	/* DO Command */
{
	DO_NONE = 0,
	DO_ON,
	DO_OFF,
	DO_ON_ALL,
	DO_OFF_ALL,
	DO_TOGGLE,
	DO_FLASH,
	DO_READ,
};


/*
 * Structure For driver ioctl(dd_DO, ulRequest, do_iocl_struct_t*)
 * Example:
 *          do_iocl_config_t do_iocl_config = {.ndx=CTRL_1_04};
 *          ioctl(dd_DO, ioctlSET_INPUT_DEBONCE, &do_iocl_config);
 *          if(do_iocl_config.isOpened == TRUE)
 *          {
 *              ...
 *          }
 *
 */
typedef struct
{
    uint16_t    ndx;
    bool        isOpened;
}do_iocl_config_t;

extern const Peripheral_Descriptor_t DO;	/* DOs device descriptor */
extern Peripheral_Descriptor_t* dd_DO;		/* DOs device descriptor pointer */

#endif /* DO_H_ */
