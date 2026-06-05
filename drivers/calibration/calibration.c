/*
 * calibration.c
 *
 *  Created on: 24 θών. 2022 γ.
 *      Author: 038070
 */
#include <stdint.h>
#include <stdbool.h>
#include "bsp.h"

uint8_t CRC8(const uint8_t *data,uint32_t length,uint8_t seed);

static unsigned int CLBRTN_init(const unsigned int ulFlags);
static unsigned int CLBRTN_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int CLBRTN_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
static unsigned int CLBRTN_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue );
static bool is_ram_address(uint32_t address_ram);
static bool is_dfalsh_address(uint32_t address_dflash);
static bool is_valid_size_in_ram(uint32_t size_in_ram);
static bool is_valid_size_in_dflash(uint32_t size_in_dflash);

Peripheral_Descriptor_t* dd_CLBRTN;     /* Calibration descriptor pointer */
static bool isOpened = FALSE;
struct calibr_s
{
    uint32_t    address_ram;
    uint32_t    size_in_ram;
    uint32_t    address_dflash;
    uint32_t    size_in_dflash;
    uint32_t    crc;
}calibr;
const Peripheral_Descriptor_t CLBRTN =  /* Calibration descriptor */
{
        .signature = SIGN_DFLASH,
        .open = CLBRTN_init,
        .read = CLBRTN_read,
        .write = CLBRTN_write,
        .ioctl = CLBRTN_ioctl
};

/*
 * Initialization for DFLASH
 */
static unsigned int CLBRTN_init(const unsigned int ulFlags)
{
    unsigned int ret = ERR_NOT_INIT;
    if(!isOpened)
    {
        switch(ulFlags)
        {
            case FLAG_NONE:
            {
                if (dd_DFLASH != NULL_PTR)
                {
                    calibr.address_ram      = 0;
                    calibr.size_in_ram      = 0;
                    calibr.address_dflash   = 0;
                    calibr.size_in_dflash   = 0;
                    calibr.crc              = 0;
                    ret = ERR_SUCCESS;
                    isOpened = TRUE;
                }
                break;
            }
            default:
                break;
        }
    }
    else
    {
        ret = ERR_REQUEST;
    }
    return ret;
}
static unsigned int CLBRTN_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
    (void)(pvBuffer);
    (void)(xBytes);
    int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == CLBRTN.signature) && isOpened)  /* Check descriptor */
    {
        ret = ERR_NOT_INIT;
        if(calibr.address_ram && calibr.size_in_ram && calibr.address_dflash && calibr.size_in_dflash)   /* Configured? */
        {
            calibr.crc = CRC8((const uint8_t *)calibr.address_dflash,calibr.size_in_ram,CRC8_SEED);
            uint64_t data_to_read = 0;
            RSM_read(dd_DFLASH, (void*)&data_to_read, calibr.address_dflash + calibr.size_in_dflash - sizeof(uint64_t));
            if((uint64_t)calibr.crc == data_to_read)
            {
                unsigned int i,j;
                uint8_t *ptr = (uint8_t *)calibr.address_ram;
                for(i=0,j=0;i<(calibr.size_in_dflash-sizeof(uint64_t));i+=sizeof(uint64_t))
                {
                    RSM_read(dd_DFLASH, (void*)&data_to_read, calibr.address_dflash + i);
                    uint32_t shift = 0;
                    for(unsigned int k=0;k<sizeof(uint64_t);++k)
                    {
                        if(j < calibr.size_in_ram)
                        {
                            ptr[j++] = (data_to_read >> shift) & 0xFF;
                            shift += sizeof(uint8_t)*8;
                        }
                        else
                        {
                            break;
                        }
                    }
                }
                ret = ERR_SUCCESS;
            }
            else
            {
                ret = ERR_VALUE;
            }
        }
    }
    return ret;
}

static unsigned int CLBRTN_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes )
{
    (void)(pvBuffer);
    (void)(xBytes);
    unsigned int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == CLBRTN.signature) && isOpened)                  /* Check descriptor */
    {
        ret = ERR_NOT_INIT;
        if(calibr.address_ram && calibr.size_in_ram && calibr.address_dflash && calibr.size_in_dflash)   /* Configured? */
        {
            calibr.crc = CRC8((const uint8_t *)calibr.address_ram,calibr.size_in_ram,CRC8_SEED);
            if(ERR_SUCCESS == RSM_ioctl(dd_DFLASH, ioctlERASE, (void*)calibr.address_dflash))
            {
                unsigned int i;
                uint64_t data_to_write = 0;
                uint32_t shift = 0;
                uint8_t *ptr = (uint8_t *)calibr.address_ram;
                for(i = 0;i<calibr.size_in_ram;++i)
                {
                    uint64_t data = ptr[i];
                    data_to_write |= data << shift;
                    shift += sizeof(uint8_t)*8;
                    if(shift >= sizeof(uint64_t)*8)
                    {
                        shift = 0;
                        RSM_write(dd_DFLASH, (void*)&data_to_write, calibr.address_dflash+i-sizeof(uint64_t)+1);
                        data_to_write = 0;
                    }
                }
                if(i & (sizeof(uint64_t)-1))
                {
                    i &= ~(sizeof(uint64_t)-1);
                    i += sizeof(uint64_t);
                    //i = (i/sizeof(uint64_t)+1)*sizeof(uint64_t);
                    RSM_write(dd_DFLASH, (void*)&data_to_write, calibr.address_dflash+i-sizeof(uint64_t));
                }
                data_to_write = calibr.crc;
                RSM_write(dd_DFLASH, (void*)&data_to_write, calibr.address_dflash+calibr.size_in_dflash-sizeof(uint64_t));
                ret = ERR_SUCCESS;
            }
        }
    }
    return ret;
}
static unsigned int CLBRTN_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue )
{
    unsigned int ret = ERR_DESCRIPTOR;
    if((Peripheral_Descriptor->signature == CLBRTN.signature) && isOpened)                  /* Check descriptor */
    {
        ret = ERR_PARAMETER;
        switch(ulRequest)
        {
            case ioctlMAKE_CONFIG:
            {
                calibraion_ioctl_t *calibraion_ioctl = (calibraion_ioctl_t*)pvValue;
                if(is_ram_address(calibraion_ioctl->address_ram) && is_dfalsh_address(calibraion_ioctl->address_dflash) && is_valid_size_in_ram(calibraion_ioctl->size_in_ram) )
                {
                    calibr.address_ram      = calibraion_ioctl->address_ram;
                    calibr.size_in_ram      = calibraion_ioctl->size_in_ram;
                    calibr.address_dflash   = calibraion_ioctl->address_dflash;
                    calibr.crc              = 0;
                    if(calibraion_ioctl->size_in_ram & (sizeof(uint64_t)-1))
                    {
                        calibr.size_in_dflash   = (calibraion_ioctl->size_in_ram & ~(sizeof(uint64_t)-1)) + 2 * sizeof(uint64_t);
                    }
                    else
                    {
                        calibr.size_in_dflash   = calibraion_ioctl->size_in_ram + sizeof(uint64_t);
                    }
                    if(is_valid_size_in_dflash(calibr.size_in_dflash))
                    {
                        ret = RSM_read(dd_CLBRTN, NULL, NULL);
                    }
                }
                break;
            }
            default:
                break;
        }
    }
    return ret;
}
static bool is_ram_address(uint32_t address_ram)
{
    uint32_t _address = IFXCPU_GLB_ADDR_DSPR(IfxCpu_getCoreId(), address_ram);
    _address >>= 24;
    return (_address == 0x70)?TRUE:FALSE;
}
static bool is_dfalsh_address(uint32_t address_dflash)
{
    bool ret = FALSE;
    if(DFLASH_BEGIN <= address_dflash)
        if((DFLASH_BEGIN+DFLASH_SECT_SIZE*(DFLASH_SECT_NUMB-1)) >= address_dflash)
            if(!(address_dflash % 0x2000))
                ret = TRUE;
    return ret;
}
static bool is_valid_size_in_ram(uint32_t size_in_ram)
{
    return ((DFLASH_SECT_SIZE-8) >= size_in_ram)?TRUE:FALSE;
}
static bool is_valid_size_in_dflash(uint32_t size_in_dflash)
{
    return (DFLASH_SECT_SIZE >= size_in_dflash)?TRUE:FALSE;
}

