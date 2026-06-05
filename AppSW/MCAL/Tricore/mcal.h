/*
 * mcal.h
 *
 *  Created on: 17 дек. 2021 г.
 *      Author: 038070
 */

#ifndef MCAL_TRICORE_PORT_H_
#define MCAL_TRICORE_PORT_H_

#include <stdint.h>
#include <stdbool.h>
#include "Ifx_IntPrioDef.h"
#include "cint.h"
#include "IfxPort.h"
#include "IfxPort_Io.h"
#include "IfxPort_PinMap.h"
#include "IfxSrc_cfg.h"
#include "Ifx_reg.h"
#include "IfxStm.h"
#include "IfxGtm.h"
#include "IfxGtm_Tim_In.h"
#include "IfxGtm_Tom_Pwm.h"
#include "IfxCcu6_Icu.h"
#include "IfxCcu6_Timer.h"
#include "IfxScuEru.h"
#include "IfxSrc.h"
#include "drivers_HW_config.h"
/********************* Defines *******************************/
#define RSM_CMU_CLK_0               1000000.0f//100000000.0f
/********************* Typedefs ******************************/
typedef struct
{
    float CpuFreq;
    float PllFreq;
    float SriFreq;
    float SpbFreq;
    unsigned int Load;
    unsigned int heap_free;
    unsigned int uptime;
} cpu_config_t;

typedef struct
{
    Ifx_P * port;
    unsigned short pin;
    unsigned short inv;
}DOconf_t;
typedef struct
{
    IfxGtm_Tim_TinMap   *pin_in;
    IfxPort_Pin         *pin_ctrl;
    int                 ni_type;
}NIs_t;
typedef struct
{
    IfxScu_Req_In       *pin_req;
    IfxPort_Pin         *pin_ctrl;
    int                 ni_type;
}NI_AUXs_t;
typedef struct
{
    Ifx_P *     port;
    uint8_t     pin;
    bool        inv;
    uint16_t    bounce;
}DIconf_t;
typedef struct
{
    unsigned short mux;
    unsigned short chn;
}DI_mux_conf_t;
typedef struct
{
    Ifx_P *     port;
    uint8_t     pin;
}DMUXconf_t;
typedef struct
{
    uint32_t    ai_ndx;
    float       threshold;
    float       hysteresis;
}DI_vadc_conf_t;
typedef struct
{
    Ifx_P *     port;
    uint8_t     pin;
}KBD_COLconf_t;
/********************* Ports ******************************/
void mcal_port_set_pin_mode_pushpull(volatile void* _port, const uint8_t _pin);
void mcal_port_set_pin_mode_input_no_pull(volatile void* _port, const uint8_t _pin);
void mcal_port_set_pin_mode_input_pull_up(volatile void* _port, const uint8_t _pin);
void mcal_port_set_pin_mode_input_pull_down(volatile void* _port, const uint8_t _pin);
void mcal_port_set_pin_low(volatile void* _port, const uint8_t _pin);
void mcal_port_set_pin_high(volatile void* _port, const uint8_t _pin);
void mcal_port_toggle_pin(volatile void* _port, const uint8_t _pin);
bool mcal_port_get_pin_state(volatile void* _port, const uint8_t _pin);

int mcal_main_system_start(cpu_config_t *_cpu_config);
/********************* Temperature ******************************/
void mcal_core_temperatute_init();
float mcal_core_temperatute_read();
/********************* CPU **************************************/
float mcal_cpu_get_frequency(const uint8_t _cpu);
uint32_t mcal_systime_390625Hz_get(void);
/********************* Interrupts *******************************/
#include "interrupts.h"
void mcal_interrupt_init(void);
/********************* DMA **************************************/
#include "IfxDma_Dma.h"

enum {DMA_ISR_INSTALL_OK=0,DMA_ISR_ERR,DMA_ISR_ERR_CH_ID,DMA_ISR_ERR_CALLBACK_ADDR};
#define IFX_DMA_CH_TOTAL 16

typedef struct
{
    IfxDma_Dma  dma;
    IfxDma_Dma_Channel chn[IFX_DMA_CH_TOTAL];
}rsm_dma_t;
extern rsm_dma_t *rsm_dma;

int dma_module_init(void);
int dma_install_callback(int channel_id,void (*callback)(int));
int dma_install_interrupt_vector(int channel_id);

int mcal_dma_init(void);
/********************* VADC **************************************/
#include "IfxVadc_Adc.h"

extern const IfxVadc_Adc_Config vadc_config;
extern volatile unsigned short vadc_samples[IFXVADC_NUM_ADC_GROUPS][IfxVadc_ChannelId_11+1];
extern volatile unsigned short mux_vadc_samples[IFXVADC_NUM_ADC_GROUPS][IfxVadc_ChannelId_11+1][MUX_CN];
extern void (*adc_complete_callback)(void);

int vadc_read(int group,int channel);
void vadc_init(IfxVadc_Adc_Config *ptp_vadc_config);
IfxVadc_Adc_Group* vadc_get_adcGroup(int group);
IfxVadc_Adc_Channel* vadc_get_adcChannel(int group,int channel);
extern void vadc_group_channel_common_init_callback(int group,int channel) __attribute__((weak));

__inline void mcal_vadc_init(void){vadc_init((IfxVadc_Adc_Config*)&vadc_config);};
/********************* CCU6 ***********************************/

/********************* GTM PWM ***********************************/
unsigned int mcal_initPwm(int pwm);
unsigned int mcal_setDutyCyclePWM(int pwm,uint32 dutyCycle);
/********************* GTM NI ***********************************/
unsigned int mcal_ni_init(const unsigned int ulFlags);
int mcal_ni_read(void * const pvBuffer, const unsigned int xBytes);
unsigned int mcal_ni_aux_init(const unsigned int ulFlags);
int mcal_ni_aux_read(void * const pvBuffer, const unsigned int xBytes);
/******************** TriCore DFLASH ********************************************/
void dflash_guard_create(void);
void dfash_erase(unsigned int address,unsigned int sect);
void dflash_programm(unsigned int address,long long value);
long long dflash_cell_read(unsigned int cell_address);
#endif /* MCAL_TRICORE_PORT_H_ */
