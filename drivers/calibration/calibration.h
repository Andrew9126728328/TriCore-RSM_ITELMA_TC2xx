/*
 * calibration.h
 *
 *  Created on: 24 θών. 2022 γ.
 *      Author: 038070
 */

#ifndef DRIVERS_CALIBRATION_CALIBRATION_H_
#define DRIVERS_CALIBRATION_CALIBRATION_H_

typedef struct
{
    uint32_t    address_ram;            /* Address of calibration data in RAM */
    uint32_t    size_in_ram;            /* Size of calibration data in RAM in bytes */
    uint32_t    address_dflash;         /* Address of calibration table in DFlash (should be first address of DFlash sector) */
}calibraion_ioctl_t;

extern const Peripheral_Descriptor_t CLBRTN;    /* Calibration descriptor */
extern Peripheral_Descriptor_t* dd_CLBRTN;      /* Calibration descriptor pointer */

#endif /* DRIVERS_CALIBRATION_CALIBRATION_H_ */
