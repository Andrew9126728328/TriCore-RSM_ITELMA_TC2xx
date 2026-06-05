/*
 * device_common.h
 *
 *  Created on: 19 дек. 2019 г.
 *      Author: 038070
 */

#ifndef DEVICE_COMMON_H_
#define DEVICE_COMMON_H_


#ifndef NULLPTR
	#define NULLPTR	((void*)0)
#endif

/*
 * Driver return codes
 */
typedef enum
{
	ERR_CRASH = -1,
	ERR_SUCCESS = 0,
	ERR_FAIL,
	ERR_BUSY,
	ERR_NOT_FOUND,
	ERR_NOT_INIT,
	ERR_DESCRIPTOR,
	ERR_REQUEST,
	ERR_PARAMETER,
	ERR_VALUE,
	ERR_METHOD,
	ERR_END_OF_MEMORY,
	ERR_INDETERMINATE,
	ERR_ETH_NOTLINK,
	ERR_ETH_NOTNEG,
	ERR_ETH_DATA,
	ERR_ETH_RXINT,
}drv_error_t;
/*
 * Driver flags. Must be used as (1<<FLAG)
 */
typedef enum
{
	FLAG_NONE=0,
	FLAG_POLL,
	FLAG_IRQ,
	FLAG_DMA,
	FLAG_POL_READ_IRQ_WRITE,
	FLAG_POL_READ_DMA_WRITE,
	FLAG_IRQ_READ_POL_WRITE,
	FLAG_IRQ_READ_DMA_WRITE,
	FLAG_DMA_READ_POL_WRITE,
	FLAG_DMA_READ_IRQ_WRITE,
	FLAG_RTOS,
	FLAG_PWM_100_HZ,
	FLAG_PWM_200_HZ
}drv_flag_t;
/*
 * Signatures of device descriptors
 */
typedef enum
{
	SIGN_NONE = 0,
	SIGN_DMA,
	SIGN_UART,SIGN_UART0,SIGN_UART1,SIGN_UART2,	SIGN_UART3,
	SIGN_CAN, SIGN_CAN0, SIGN_CAN1, SIGN_CAN2, SIGN_CAN3, SIGN_CAN4, SIGN_CAN5,
	SIGN_LEDS,
	SIGN_ADC0,SIGN_ADC1,SIGN_ADC2,
	SIGN_PWM,
	SIGN_DO,
	SIGN_DI,
	SIGN_DI_MUX,
	SIGN_DI_VADC,
	SIGN_NI,
	SIGN_NI_AUX,
	SIGN_AI,
	SIGN_DFLASH,
    SIGN_EEPROM,
	SIGN_FUEL_LEVEL,
	SIGN_ENGINE_COOLANT_TEMPERATURE,
	SIGN_EOIL_PRESSURE,
	SIGN_HGD_OIL_TEMPERATURE,
	SIGN_HARVESTER_SPEED,
	SIGN_TRANSFER_GEARBOX_OIL_PRESSURE,
	SIGN_ROTOR_DRIVE_GEARBOX_OIL_PRESSURE,
	SIGN_ENGINE_RPM,
	SIGN_REEL_RPM,
	SIGN_TRESHING_DRUM_RPM,
	SIGN_ROTOR_RPM,
	SIGN_SEPARATOR_DRUM_RPM,
	SIGN_BLOWER_RPM,
	SIGN_STRAW_WALKER_RPM,
	SIGN_STRAW_BEATER_RPM,
	SIGN_STRAW_SEPARATOR_RPM,
	SIGN_GRAIN_AUGER_RPM,
	SIGN_RETURN_AUGER_RPM,
	SIGN_STRAW_CHOPPER_RPM,
	SIGN_CLEANER_SHAFT_RPM,
	SIGN_STRAW_WALKER_LOSSES,
	SIGN_ROTOR_LOSSES,
	SIGN_CLEANER_LOSSES,
	SIGN_CONCAVE_CLEARANCE,
	SIGN_SEPARATOR_CONCAVE_CLEARANCE,
	SIGN_HORIZONTAL_POSITION,
	SIGN_CLEANING_3D,
	SIGN_GRAIN_TANK_TRAPDOOR,
	SIGN_CHAFF_SPREADER_RPM,
	SIGN_STAW_MAKER_RPM,
	SIGN_GRAIN_MOISTURE,
	SIGN_HMI,
	SIGN_NIA,
	SIGN_KBD,
}drv_signature_t;
/*
 * IOCTL Codes for device control
 */
typedef enum
{
	ioctlREQUEST_NONE = 0,
	ioctlSET_IRQ_VECT,
	ioctlSET_CB_WRITE,
	ioctlSET_CB_READ,
	ioctlSET_CB_END,
	ioctlSET_CB_SYNC,
	ioctlSET_CB_ERROR,
	ioctlSET_SPEED,
	ioctlSET_DATA_BITS,
	ioctlSET_PARITY,
	ioctlSET_TIME,
	ioctlSET_INTERRUPT_PRIORITY,
	ioctlSET_DMA_CANNEL,
	ioctlSET_FILTER,
	ioctlSET_TRISTATE,
	ioctlSET_OUTPUT,
	ioctlSET_INPUT,
	ioctlSET_INPUT_PULLUP,
	ioctlSET_INPUT_PULLDOWN,
	ioctlSET_INPUT_DEBONCE,
	ioctlSET_INPUT_THRESHOLD,
	ioctlINIT_DMA_CANNEL_CONFIG,
	ioctlSET_DMA_CANNEL_CONFIG,
	ioctlUSE_CIRCULAR_BUFFER,
	ioctlUSE_MUTEX,
	ioctlUSE_SEMAPHORE,
	ioctlUSE_QUEUE,
	ioctlMAKE_CONFIG,
    ioctlEE_REQ_TRANSFER,
	ioctlEE_REQ_FORMAT,
	ioctlEE_REQ_ERASE_ALL,
	ioctlAI_OFFSET_INC,
	ioctlAI_OFFSET_DEC,
	ioctlAI_GAINT_INC,
	ioctlAI_GAINT_DEC,
	ioctlAI_UTIME_READ,
	ioctlAI_MES_CIR__READ,
	ioctlREQ_FREESPACE,
	ioctlREQ_RECEIVED_LEN,
	ioctlREQ_OPENED,
	ioctlREQ_MODE,
	ioctlREQ_STATE,
	ioctlFLUSH_RX,
	ioctlERASE,
	ioctlVARISCITE_RESET,
	ioctlKBD_TIMER_RESET,
}ioctlRequest_t;
/*
 * Device descriptor
 * Must be created for each device inside the device driver
 */

typedef struct Peripheral_Descriptor_s
{
	unsigned int		signature;								/* Signature of device. */
	unsigned int 		(*open)(const unsigned int ulFlags );	/* Open (initialization) of device */
	unsigned int		(*read)(struct Peripheral_Descriptor_s *Peripheral_Descriptor,void * const pvBuffer, const unsigned int xBytes );	/* Read n bytes from device to buffer */
	unsigned int		(*write)(struct Peripheral_Descriptor_s *Peripheral_Descriptor,void * const pvBuffer, const unsigned int xBytes );	/* Write from buffer to device n bytes */
	unsigned int 		(*ioctl)(struct Peripheral_Descriptor_s *Peripheral_Descriptor,unsigned int ulRequest, void *pvValue );				/* Device control routine */
}Peripheral_Descriptor_t;
typedef struct
{
    const char                      *name;
    const Peripheral_Descriptor_t   *descriptor;
}descriptors_table_t;
extern const  descriptors_table_t descriptors_table[];
extern const  int size_of_descriptors_table;
/*
 * RSM_open() gets the device name string and return pointer to device descriptor.
 * Valid names of descriptors now: "UART0" "UART1" "UART2" "CAN".
 * ulFlags not used now.
 */
Peripheral_Descriptor_t* RSM_open(const char *pcPath,const unsigned int ulFlags );
/*
 * RSM_read() gets pointer to device descriptor, pointer to the read buffer and number of bytes for read.
 * Read bytes from the device to the buffer, return the actual number of bytes read.
 */
unsigned int RSM_read(Peripheral_Descriptor_t* const xPeripheral,void * const pvBuffer, const unsigned int xBytes );
/*
 * RSM_write() gets pointer to device descriptor, pointer to the write buffer and number of bytes for write.
 * Write bytes to the device from the buffer, return the actual number of bytes write.
 */
unsigned int RSM_write(Peripheral_Descriptor_t* const xPeripheral,void * const pvBuffer, const unsigned int xBytes );
/*
 * RSM ioctl () gets a pointer to a device descriptor, parameter identifier, parameter value.
 * Sets this value to this parameter.
 */
unsigned int RSM_ioctl(Peripheral_Descriptor_t* const xPeripheral,unsigned int ulRequest, void *pvValue );

/* Empty function for castrated devices */
unsigned int  	device_null_init(const unsigned int);
unsigned int	device_null_read(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
unsigned int	device_null_write(Peripheral_Descriptor_t *Peripheral_Descriptor, void * const pvBuffer, const unsigned int xBytes );
unsigned int 	device_null_ioctl(Peripheral_Descriptor_t *Peripheral_Descriptor, unsigned int ulRequest, void *pvValue );
#endif /* DEVICE_COMMON_H_ */
