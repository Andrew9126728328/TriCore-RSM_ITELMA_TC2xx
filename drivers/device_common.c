/*
 * device_test.c
 *
 *  Created on: 19 дек. 2019 г.
 *      Author: 038070
 */


#include <string.h>
#include "device_common.h"
#include "bsp.h"

/*
 * Must be in device driver header files
 */

unsigned int 	device_null_init(const unsigned int ulFlags){return ERR_SUCCESS;};
unsigned int	device_null_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes ){return 0;};
unsigned int	device_null_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes ){return 0;};
unsigned int 	device_null_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue ){return ERR_SUCCESS;};

/*************************************************************************************************************************************/
/*
 *  POSIX Type drivers
 */

/*
 * Begin of common driver body
 */
/*
 * RSM_open() gets the device name string and return pointer to device descriptor.
 * Valid names of descriptors now: see descriptors_table[].
 * ulFlags not used now.
 */
Peripheral_Descriptor_t* RSM_open(const char *pcPath,const unsigned int ulFlags )
{
	/* Find device and choice the descriptor */
	Peripheral_Descriptor_t* ret_descriptor = NULLPTR;
	for(int i = 0; i < size_of_descriptors_table; ++i)
	{
		if (strcmp (pcPath, descriptors_table[i].name) == 0)
		{
			ret_descriptor = (Peripheral_Descriptor_t*)descriptors_table[i].descriptor;
			break;
		}
	}
	if(ret_descriptor != NULLPTR)		/* If descriptor was found */
	{
		/* Device init */
		if(ret_descriptor->open(ulFlags) != ERR_SUCCESS)
		{
			ret_descriptor = NULLPTR;	/* If the device is not initialized */
		}
	}
	return ret_descriptor;
}
/*
 * RSM_read() gets pointer to device descriptor, pointer to the read buffer and number of bytes for read.
 * Read bytes from the device to the buffer, return the actual number of bytes read.
 */
unsigned int RSM_read(Peripheral_Descriptor_t* const xPeripheral,void * const pvBuffer, const unsigned int xBytes )
{
	unsigned int ret = 0;
	if(xPeripheral != NULLPTR)		/* If descriptor is created */
	{
		ret = xPeripheral->read(xPeripheral,pvBuffer,xBytes);
	}else
	{
		/* Signal "Bad Descriptor" */
	}
	return ret;
}
/*
 * RSM_write() gets pointer to device descriptor, pointer to the write buffer and number of bytes for write.
 * Write bytes to the device from the buffer, return the actual number of bytes write.
 */
unsigned int RSM_write(Peripheral_Descriptor_t* const xPeripheral,void * const pvBuffer, const unsigned int xBytes )
{
	unsigned int ret = 0;
	if(xPeripheral != NULLPTR)		/* If descriptor is created */
	{
		ret = xPeripheral->write(xPeripheral,pvBuffer,xBytes);
	}else
	{
		/* Signal "Bad Descriptor" */
	}
	return ret;
}
/*
 * RSM ioctl () gets a pointer to a device descriptor, parameter identifier, parameter value.
 * Sets this value to this parameter.
 */
unsigned int RSM_ioctl(Peripheral_Descriptor_t* const xPeripheral,unsigned int ulRequest, void *pvValue )
{
	unsigned int ret = ERR_DESCRIPTOR;
	if(xPeripheral != NULLPTR)		/* If descriptor is created */
	{
		ret = xPeripheral->ioctl(xPeripheral,ulRequest,pvValue);
	}else
	{
		/* Signal "Bad Descriptor" */
	}
	return ret;
}
