/*
 * mcal.c
 *
 *  Created on: 17 дек. 2021 г.
 *      Author: 038070
 */
#include "bsp.h"
#include <stdint.h>
#include "device_common.h"
/******************** TriCore Port Control **********************************/
/*===========================================================================*/
void mcal_port_set_pin_mode_pushpull(volatile void* _port, const uint8_t _pin)
{
    Ifx_P *port = (Ifx_P*)_port;
    IfxPort_setPinModeOutput(port, _pin, IfxPort_OutputMode_pushPull, IfxPort_OutputIdx_general);
}
/*===========================================================================*/
void mcal_port_set_pin_mode_input_no_pull(volatile void* _port, const uint8_t _pin)
{
    Ifx_P *port = (Ifx_P*)_port;
    IfxPort_setPinModeInput(port, _pin, IfxPort_InputMode_noPullDevice);
}
/*===========================================================================*/
void mcal_port_set_pin_mode_input_pull_up(volatile void* _port, const uint8_t _pin)
{
    Ifx_P *port = (Ifx_P*)_port;
    IfxPort_setPinModeInput(port, _pin, IfxPort_InputMode_pullUp);
}
/*===========================================================================*/
void mcal_port_set_pin_mode_input_pull_down(volatile void* _port, const uint8_t _pin)
{
    Ifx_P *port = (Ifx_P*)_port;
    IfxPort_setPinModeInput(port, _pin, IfxPort_InputMode_pullDown);
}
/*===========================================================================*/
void mcal_port_set_pin_low(volatile void* _port, const uint8_t _pin)
{
    Ifx_P *port = (Ifx_P*)_port;
    IfxPort_setPinLow(port, _pin);
}
/*===========================================================================*/
void mcal_port_set_pin_high(volatile void* _port, const uint8_t _pin)
{
    Ifx_P *port = (Ifx_P*)_port;
    IfxPort_setPinHigh(port, _pin);
}
/*===========================================================================*/
void mcal_port_toggle_pin(volatile void* _port, const uint8_t _pin)
{
    Ifx_P *port = (Ifx_P*)_port;
    IfxPort_togglePin(port, _pin);
}
/*===========================================================================*/
bool mcal_port_get_pin_state(volatile void* _port, const uint8_t _pin)
{
    Ifx_P *port = (Ifx_P*)_port;
    return IfxPort_getPinState(port, _pin);
}
/******************** TriCore Temperature ************************************/

int mcal_main_system_start(cpu_config_t *_cpu_config)
{
#ifndef IFX_CFG_CPU_CSTART_ENABLE_TRICORE0_PCACHE
#   define IFX_CFG_CPU_CSTART_ENABLE_TRICORE0_PCACHE (1)  /**< Program Cache enabled by default*/
#endif
#ifndef IFX_CFG_CPU_CSTART_ENABLE_TRICORE0_DCACHE
#   define IFX_CFG_CPU_CSTART_ENABLE_TRICORE0_DCACHE (1)  /**< Data Cache enabled by default*/
#endif
    int ret = 1;
    /*iLLD clock setup*/
    IfxScuCcu_init(&IfxScuCcu_defaultClockConfig);
    ret = 0;
    if(NULL != _cpu_config)
    {
        _cpu_config->CpuFreq = IfxScuCcu_getCpuFrequency(0);
        _cpu_config->PllFreq = IfxScuCcu_getPllFrequency();
        _cpu_config->SriFreq = IfxScuCcu_getSriFrequency();
        _cpu_config->SpbFreq = IfxScuCcu_getSpbFrequency();
    }
    else
    {
        ret = 6;
    }
    /*END iLLD clock setup*/
    /*enable/disable program cache depending on the configuration */
//    IfxCpu_setProgramCache(IFX_CFG_CPU_CSTART_ENABLE_TRICORE0_PCACHE);
//    /*enable/disable data cache depending on the configuration */
//    IfxCpu_setDataCache(IFX_CFG_CPU_CSTART_ENABLE_TRICORE0_DCACHE);
    return ret;
}
/******************** TriCore Temperature ************************************/
#include "IfxDts_Dts.h"

static IfxDts_Dts_Config dtsConfig;
/*===========================================================================*/
void mcal_core_temperatute_init(void)
{
    //Die temperature sensor init
    IfxDts_Dts_initModuleConfig(&dtsConfig);
    dtsConfig.lowerTemperatureLimit = -35;  // SMU alarm if temperature value is below this Celsius value
    dtsConfig.upperTemperatureLimit = 150;  // SMU alarm if temperature value is above this Celsius value
    IfxDts_Dts_initModule((const IfxDts_Dts_Config*)&dtsConfig);
}
/*===========================================================================*/
float mcal_core_temperatute_read(void)
{
    // start Sensor
    IfxDts_Dts_startSensor();
    // wait until a new DTS result is available
    while( IfxDts_Dts_isBusy() );
//  temperatureRaw = IfxDts_Dts_getTemperatureValue();
//  temperatureCelsius = IfxDts_Dts_getTemperatureCelsius();
    return IfxDts_Dts_getTemperatureCelsius();
}
/******************** TriCore CPU ********************************************/
#include "IfxScuCcu.h"
#include "IfxStm.h"
/*===========================================================================*/
float mcal_cpu_get_frequency(const uint8_t _cpu)
{
    IfxCpu_ResourceCpu cpu = (IfxCpu_ResourceCpu) _cpu;
    return IfxScuCcu_getCpuFrequency(cpu);
}
uint32_t mcal_systime_390625Hz_get(void)                     /* 1 MHZ / 256 */
{
    return IfxStm_getOffset8Timer(&MODULE_STM0);
}
/******************** TriCore DMA ********************************************/
rsm_dma_t *rsm_dma;

//IfxDma_Dma  dma;
//IfxDma_Dma_Channel chn[IFX_DMA_CH_TOTAL];

static void null_function(int i){};
void (*dmaChxxx_callback[IFX_DMA_CH_TOTAL])(int) =
{
        null_function,null_function,null_function,null_function,
        null_function,null_function,null_function,null_function,
        null_function,null_function,null_function,null_function,
        null_function,null_function,null_function,null_function
};


void dmaCh000ISR(void){ dmaChxxx_callback[0](0); };
void dmaCh001ISR(void){ dmaChxxx_callback[1](1); };
void dmaCh002ISR(void){ dmaChxxx_callback[2](2); };
void dmaCh003ISR(void){ dmaChxxx_callback[3](3); };
void dmaCh004ISR(void){ dmaChxxx_callback[4](4); };
void dmaCh005ISR(void){ dmaChxxx_callback[5](5); };
void dmaCh006ISR(void){ dmaChxxx_callback[6](6); };
void dmaCh007ISR(void){ dmaChxxx_callback[7](7); };
void dmaCh008ISR(void){ dmaChxxx_callback[8](8); };
void dmaCh009ISR(void){ dmaChxxx_callback[9](9); };
void dmaCh010ISR(void){ dmaChxxx_callback[10](10); };
void dmaCh011ISR(void){ dmaChxxx_callback[11](11); };
void dmaCh012ISR(void){ dmaChxxx_callback[12](12); };
void dmaCh013ISR(void){ dmaChxxx_callback[13](13); };
void dmaCh014ISR(void){ dmaChxxx_callback[14](14); };
void dmaCh015ISR(void){ dmaChxxx_callback[15](15); };


void (* const dma_ISR_arr[IFX_DMA_CH_TOTAL])(void) =
{
        dmaCh000ISR,dmaCh001ISR,dmaCh002ISR,dmaCh003ISR,dmaCh004ISR,dmaCh005ISR,dmaCh006ISR,dmaCh007ISR,dmaCh008ISR,dmaCh009ISR,
        dmaCh010ISR,dmaCh011ISR,dmaCh012ISR,dmaCh013ISR,dmaCh014ISR,dmaCh015ISR
};


IFX_INTERRUPT(dmaCh000ISR, 0, IFX_INTPRIO_DMA_CH_000);
IFX_INTERRUPT(dmaCh001ISR, 0, IFX_INTPRIO_DMA_CH_001);
IFX_INTERRUPT(dmaCh002ISR, 0, IFX_INTPRIO_DMA_CH_002);
IFX_INTERRUPT(dmaCh003ISR, 0, IFX_INTPRIO_DMA_CH_003);
IFX_INTERRUPT(dmaCh004ISR, 0, IFX_INTPRIO_DMA_CH_004);
IFX_INTERRUPT(dmaCh005ISR, 0, IFX_INTPRIO_DMA_CH_005);
IFX_INTERRUPT(dmaCh006ISR, 0, IFX_INTPRIO_DMA_CH_006);
IFX_INTERRUPT(dmaCh007ISR, 0, IFX_INTPRIO_DMA_CH_007);
IFX_INTERRUPT(dmaCh008ISR, 0, IFX_INTPRIO_DMA_CH_008);
IFX_INTERRUPT(dmaCh009ISR, 0, IFX_INTPRIO_DMA_CH_009);
IFX_INTERRUPT(dmaCh010ISR, 0, IFX_INTPRIO_DMA_CH_010);
IFX_INTERRUPT(dmaCh011ISR, 0, IFX_INTPRIO_DMA_CH_011);
IFX_INTERRUPT(dmaCh012ISR, 0, IFX_INTPRIO_DMA_CH_012);
IFX_INTERRUPT(dmaCh013ISR, 0, IFX_INTPRIO_DMA_CH_013);
IFX_INTERRUPT(dmaCh014ISR, 0, IFX_INTPRIO_DMA_CH_014);
IFX_INTERRUPT(dmaCh015ISR, 0, IFX_INTPRIO_DMA_CH_015);

int dma_install_callback(int channel_id,void (*callback)(int))
{
    int ret = DMA_ISR_ERR;
    if(channel_id < IFX_DMA_CH_TOTAL)
    {
        if(callback != NULL_PTR)
        {
            dmaChxxx_callback[channel_id] = callback;
            ret = DMA_ISR_INSTALL_OK;
        }else
        {
            ret = DMA_ISR_ERR_CALLBACK_ADDR;
        }
    }else
    {
        ret = DMA_ISR_ERR_CH_ID;
    }
    return ret;
}
int dma_install_interrupt_vector(int channel_id)
{
    int ret = DMA_ISR_ERR;
    if(channel_id < IFX_DMA_CH_TOTAL)
    {
        _install_int_handler(IFX_INTPRIO_DMA_CH_000+channel_id, (void (*)(int))dma_ISR_arr[channel_id], IFX_INTPRIO_DMA_CH_000+channel_id);
        ret = DMA_ISR_INSTALL_OK;
    }else
    {
        ret = DMA_ISR_ERR_CH_ID;
    }
    return ret;
}
void mcal_interrupt_init(void)
{
	InterruptInit();
}
int dma_module_init(void)
{
    rsm_dma = pvPortMalloc(sizeof(rsm_dma_t));

    // create module config
    IfxDma_Dma_Config dmaConfig;
    IfxDma_Dma_initModuleConfig(&dmaConfig, &MODULE_DMA);

    // initialize module
    IfxDma_Dma_initModule(&rsm_dma->dma, &dmaConfig);
    return TRUE;
}
int mcal_dma_init(void){
	return dma_module_init();
}
/******************** TriCore VADC ********************************************/
/*================================================ Typedefs ===================================================================*/
typedef struct
{
    IfxVadc_Adc                 vadc;
    IfxVadc_Adc_Group           adcGroup[IFXVADC_NUM_ADC_GROUPS];
    IfxVadc_Adc_Channel         adcChannel[IFXVADC_NUM_ADC_GROUPS][IfxVadc_ChannelId_11+1];
}rsm_vadc_t;
/*================================================ Defines ====================================================================*/
#ifndef NULL_PTR
#define NULL_PTR            ((void *)0)
#endif
#define VADC_TIMEOUT        5
#define VADC_LOW_ChannelId  IfxDma_ChannelId_0
//#define VADC_RESULT_REG       IfxVadc_ChannelResult_15
/*================================================ Function ==================================================================*/
__attribute__((weak)) void vadc_group_channel_common_init_callback(int group,int channel){};

static void vadc_reset(void);
static void Ccu6Timer_init(void);
static void vadc_start(void);
static void start_vadc_group(int group);
//static void vadc_init(IfxVadc_Adc_Config *);
//static void vadc_start(void);
static int vadc_start_one_group(int);
static void vadc_group_00_processing(void);
static void vadc_group_01_processing(void);

static int vdc_group00_init(void);
static int vdc_group01_init(void);

static void vdc_group00_channel00_init(void);
static void vdc_group00_channel01_init(void);
static void vdc_group00_channel02_init(void);
static void vdc_group00_channel03_init(void);
static void vdc_group00_channel04_init(void);
static void vdc_group00_channel05_init(void);
static void vdc_group00_channel06_init(void);
static void vdc_group00_channel07_init(void);
static void vdc_group00_channel08_init(void);
static void vdc_group00_channel09_init(void);
static void vdc_group00_channel10_init(void);
static void vdc_group00_channel11_init(void);
static void vdc_group01_channel00_init(void);
static void vdc_group01_channel01_init(void);
static void vdc_group01_channel02_init(void);
static void vdc_group01_channel03_init(void);
static void vdc_group01_channel04_init(void);
static void vdc_group01_channel05_init(void);
static void vdc_group01_channel06_init(void);
static void vdc_group01_channel07_init(void);
static void vdc_group01_channel08_init(void);
static void vdc_group01_channel09_init(void);
static void vdc_group01_channel10_init(void);
static void vdc_group01_channel11_init(void);

static int vadc_dma_channel00_init(void);
static int vadc_dma_channel01_init(void);

static void vadc_dma_scan_cannel00_complete_callback(int);
static void vadc_dma_scan_cannel01_complete_callback(int);

extern void bsp_set_vadc_mux(int mux_step_number);
/*================================================ Variables =================================================================*/

static rsm_vadc_t *rsm_vadc;

// VADC handle
//static IfxVadc_Adc_Group  adcGroup[IFXVADC_NUM_ADC_GROUPS];                               /* Array of VADC Group objects */
//static IfxVadc_Adc_Channel    adcChannel[IFXVADC_NUM_ADC_GROUPS][IfxVadc_ChannelId_11+1];     /* Array of VADC channel objects */

volatile unsigned short /*__attribute__ ((aligned(64)))*/ vadc_samples[IFXVADC_NUM_ADC_GROUPS][IfxVadc_ChannelId_11+1];     /* Array for VADC data */
//static IfxVadc_Adc  vadc;
volatile static int mux_step_number = 0;
volatile unsigned short mux_vadc_samples[IFXVADC_NUM_ADC_GROUPS][IfxVadc_ChannelId_11+1][MUX_CN];
/*================================================ Constants =================================================================*/

/*************************************************Config for vadc module*******************************************************/
const IfxVadc_Adc_Config vadc_config =
{
    .analogFrequency                = IFXVADC_ANALOG_FREQUENCY_MAX,
    .startupCalibration             = TRUE,                                         /**< \brief Can be enabled to execute a startup calibration (disabled by default) */
    .supplyVoltage                  = IfxVadc_LowSupplyVoltageSelect_5V,            /**< \brief Select Low Power Supply Voltage */
    .globalInputClass[0].resolution = IfxVadc_ChannelResolution_12bit,
    .globalInputClass[0].sampleTime = 1.0e-6,
    .globalInputClass[1].resolution = IfxVadc_ChannelResolution_12bit,
    .globalInputClass[1].sampleTime = 1.0e-6,
};
/*----------------------------------------------------------------------------------------------------------------------------*/
struct {
    IfxVadc_GroupId             master;
    boolean                     requestSlotScanEnabled;
    boolean                     requestSlotQueueEnabled;
    boolean                     requestSlotBackgroundScanEnabled;
    boolean                     autoscanEnabled;
    IfxVadc_ChannelResolution   resolution;
    float32                     sampleTime;
} const groups_config[] =
{       /* master               Scan    Queue   BackGr  autoscan    resolution                      SampleTime */
        {IfxVadc_GroupId_0,     TRUE,   FALSE,  FALSE,  FALSE,  IfxVadc_ChannelResolution_12bit,    2.5e-6/*6.5e-6*/},
        {IfxVadc_GroupId_1,     TRUE,   FALSE,  FALSE,  FALSE,  IfxVadc_ChannelResolution_12bit,    2.5e-6/*6.5e-6*/}
};
/*----------------------------------------------------------------------------------------------------------------------------*/
struct
{
    volatile unsigned short     *destinationAddress;
    unsigned short              transferCount;
}const dma_cannel_config[] =
{       /* Destination address in memory                            Counter of transfers*/
        {&vadc_samples[IfxVadc_GroupId_0][IfxVadc_ChannelId_11],        (IfxVadc_ChannelId_11+1)},
        {&vadc_samples[IfxVadc_GroupId_1][IfxVadc_ChannelId_11],        (IfxVadc_ChannelId_11+1)}
};
/*----------------------------------------------------------------------------------------------------------------------------*/
static const boolean group_enable[] =
{
    TRUE,TRUE
};
/*----------------------------------------------------------------------------------------------------------------------------*/
enum
{
    CH_OFF = 0,
    CH_BACKGR,
    CH_SCAN,
    CH_QUEUE,
    CH_LIST_1,
    CH_LIST_2
};
/*----------------------------------------------------------------------------------------------------------------------------*/
struct
{
    int scan_type;
}static const channel_config[IFXVADC_NUM_ADC_GROUPS][IfxVadc_ChannelId_11+1] =
{
        CHANNEL_CONFIG
};
/*----------------------------------------------------------------------------------------------------------------------------*/
static int (* const vdc_group_init[IFXVADC_NUM_ADC_GROUPS])(void) =                             /* Array of initialization function for every vADC group */
{
        vdc_group00_init,vdc_group01_init
};
/*----------------------------------------------------------------------------------------------------------------------------*/
static void (* const vdc_channel_init[IFXVADC_NUM_ADC_GROUPS][IfxVadc_ChannelId_11+1])(void) =  /* Array of initialization function for every vADC cannel */
{
        {
                vdc_group00_channel00_init, vdc_group00_channel01_init, vdc_group00_channel02_init, vdc_group00_channel03_init,
                vdc_group00_channel04_init, vdc_group00_channel05_init, vdc_group00_channel06_init, vdc_group00_channel07_init,
                vdc_group00_channel08_init, vdc_group00_channel09_init, vdc_group00_channel10_init, vdc_group00_channel11_init
        },
        {
                vdc_group01_channel00_init, vdc_group01_channel01_init, vdc_group01_channel02_init, vdc_group01_channel03_init,
                vdc_group01_channel04_init, vdc_group01_channel05_init, vdc_group01_channel06_init, vdc_group01_channel07_init,
                vdc_group01_channel08_init, vdc_group01_channel09_init, vdc_group01_channel10_init, vdc_group01_channel11_init
        }
};
/*----------------------------------------------------------------------------------------------------------------------------*/
static int (* const vadc_dma_channel_init[IFXVADC_NUM_ADC_GROUPS])(void) =                      /* Array of dma initialization function for every vADC group */
{
        vadc_dma_channel00_init,vadc_dma_channel01_init
};
/*----------------------------------------------------------------------------------------------------------------------------*/
static void (* const vadc_dma_scan_complete_callback[IFXVADC_NUM_ADC_GROUPS])(int) =                /* Array of callback function for every interrupt dma channel */
{
        vadc_dma_scan_cannel00_complete_callback,vadc_dma_scan_cannel01_complete_callback
};
/*----------------------------------------------------------------------------------------------------------------------------*/
int vadc_read(int group,int channel)                    /* Read results of vadc scan */
{
    int conversionResult;
    conversionResult = vadc_samples[group][channel];                /* You can add processing of results for groups or (and) channels */
    return conversionResult;/*/4;*/
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vadc_reset(void)
{
    /* Reset VADC */
    if(rsm_vadc->vadc.vadc == &MODULE_VADC)
        IfxVadc_Adc_deInitModule(&rsm_vadc->vadc);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
void vadc_init(IfxVadc_Adc_Config *ptp_vadc_config)                     /* Initialization VADC */
{
    bsp_set_vadc_mux(mux_step_number = 0);
    rsm_vadc = (rsm_vadc_t*)pvPortMalloc(sizeof(rsm_vadc_t));
    IfxVadc_Adc_Config adcConfig;
    IfxVadc_Adc_initModuleConfig(&adcConfig, &MODULE_VADC);
    adcConfig.analogFrequency                   = ptp_vadc_config->analogFrequency;
    adcConfig.startupCalibration                = ptp_vadc_config->startupCalibration;
    adcConfig.supplyVoltage                     = ptp_vadc_config->supplyVoltage;
    adcConfig.globalInputClass[0].resolution    = ptp_vadc_config->globalInputClass[0].resolution;
    adcConfig.globalInputClass[0].sampleTime    = ptp_vadc_config->globalInputClass[0].sampleTime;
    adcConfig.globalInputClass[1].resolution    = ptp_vadc_config->globalInputClass[1].resolution;
    adcConfig.globalInputClass[1].sampleTime    = ptp_vadc_config->globalInputClass[1].sampleTime;
    IfxVadc_Adc_initModule(&rsm_vadc->vadc, &adcConfig);                            /* initialize module */
    //IfxVadc_Adc_initModule(&vadc, &adcConfig);                                    /* initialize module */
    for(int group = IfxVadc_GroupId_1;group >=0;--group)
    {
        if(group_enable[group])
        {
            vdc_group_init[group]();                                                /* initialize group */
            for(int chnIx = 0;chnIx <= IfxVadc_ChannelId_11;++chnIx)
            {
                vdc_channel_init[group][chnIx]();                                   /* initialize channel */
            }
            vadc_dma_channel_init[group]();                                         /* Init corresponding DMA channel */
            volatile Ifx_SRC_SRCR *src;                                             /* send service request to DMA Channel */
            src = IfxVadc_getSrcAddress(group, IfxVadc_SrcNr_group0);
            IfxSrc_init(src, IfxSrc_Tos_dma, VADC_LOW_ChannelId+group);
            rsm_vadc->adcGroup[group].group->RCR[DMA_VADS_START_REG_READY].B.SRGEN = 1;      /* interrupt when new results in channel is available */
            IfxSrc_enable(src);
        }
    }
    Ccu6Timer_init();
}
/************************************************* VADC Init Functions ***********************************************************************/
static int vdc_group_common_init(int group)                                         /* Common function group initialization (can not use) */
{
    // create group config
    IfxVadc_Adc_GroupConfig adcGroupConfig;
    IfxVadc_Adc_initGroupConfig(&adcGroupConfig, &rsm_vadc->vadc);

    adcGroupConfig.groupId = group;                                                                     // change group (default is GroupId_0, change to group  GroupId)

    adcGroupConfig.master = groups_config[group].master;                                                /* Set master for this group */
    // enable arbiter request source
    if(groups_config[group].requestSlotScanEnabled)
    {
        adcGroupConfig.arbiter.requestSlotScanEnabled           = groups_config[group].requestSlotScanEnabled;          // enable Scan mode
        adcGroupConfig.scanRequest.autoscanEnabled              = groups_config[group].autoscanEnabled;                 /* Autoscan for Scan mode only*/
    }
    if(groups_config[group].requestSlotQueueEnabled)
    {
        adcGroupConfig.arbiter.requestSlotQueueEnabled          = groups_config[group].requestSlotQueueEnabled;         // enable Queue mode
    }
    if(groups_config[group].requestSlotBackgroundScanEnabled)
    {
        adcGroupConfig.arbiter.requestSlotBackgroundScanEnabled         = groups_config[group].requestSlotBackgroundScanEnabled;// Enable Background Scan
        adcGroupConfig.backgroundScanRequest.autoBackgroundScanEnabled  = groups_config[group].autoscanEnabled;                 /* Autoscan for Background Scan mode only*/
    }

    adcGroupConfig.scanRequest.triggerConfig.gatingMode     = IfxVadc_GatingMode_always;                    // enable gate in "always" mode (no edge detection)

    adcGroupConfig.inputClass[0].resolution = groups_config[group].resolution;                          /* Set Resolution */
    adcGroupConfig.inputClass[0].sampleTime = groups_config[group].sampleTime;                          /* Set sample time to */

    if(group == groups_config[group].master)
    {
        if(groups_config[group].requestSlotScanEnabled)
        {
            adcGroupConfig.scanRequest.triggerConfig.gatingMode     = IfxVadc_GatingMode_always;                    // enable gate in "always" mode (no edge detection)
            /* Configure the VADC module to trigger a conversion based on CCU6 timer period match event */
            /* Trigger 0 is connected to CCU6 ServiceRequest_3 line */
//          adcGroupConfig.scanRequest.triggerConfig.triggerSource = IfxVadc_TriggerSource_0;
            /* Select the trigger event type */
//          adcGroupConfig.scanRequest.triggerConfig.triggerMode = IfxVadc_TriggerMode_uponRisingEdge;
        }
        if(groups_config[group].requestSlotBackgroundScanEnabled)
        {
#if 1
            adcGroupConfig.backgroundScanRequest.triggerConfig.gatingMode       = IfxVadc_GatingMode_always;        // enable gate in "always" mode (no edge detection)
            /* Configure the VADC module to trigger a conversion based on CCU6 timer period match event */
            /* Trigger 0 is connected to CCU6 ServiceRequest_3 line */
//          adcGroupConfig.backgroundScanRequest.triggerConfig.triggerSource = IfxVadc_TriggerSource_0;
            /* Select the trigger event type */
//          adcGroupConfig.backgroundScanRequest.triggerConfig.triggerMode = IfxVadc_TriggerMode_uponRisingEdge;
#endif
        }
    }
    // initialize the group
    IfxVadc_Adc_initGroup(&rsm_vadc->adcGroup[group], &adcGroupConfig);

    return TRUE;
}
/******************************************************** Individual group setting function ************************************************/
static int vdc_group00_init(void)
{
    /* You can do self initialization on each group */
    vdc_group_common_init(IfxVadc_GroupId_0);
    return TRUE;
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static int vdc_group01_init(void)
{
    /* You can do self initialization on each group */
    vdc_group_common_init(IfxVadc_GroupId_1);
    return TRUE;
}
/******************************************************** Individual channel setting function ************************************************/
static void vdc_group_channel_common_init(int group,int channel)
{   // create channel config
    IfxVadc_Adc_ChannelConfig adcChannelConfig;
    IfxVadc_Adc_initChannelConfig(&adcChannelConfig, &rsm_vadc->adcGroup[group]);

    adcChannelConfig.channelId      = channel;
    adcChannelConfig.reference      = IfxVadc_ChannelReference_standard;
    if(channel_config[group][channel].scan_type == CH_SCAN)
    {
#ifdef VADC_RESULT_REG
        adcChannelConfig.resultRegister = VADC_RESULT_REG;                                                  /* use one register */
#else
        //adcChannelConfig.group->group->RCR[IfxVadc_ChannelResult_8+channel].B.DMM = 0;                    /* Standard data reduction (accumulation) */
        //adcChannelConfig.group->group->RCR[IfxVadc_ChannelResult_8+channel].B.DRCTR = 3;                  /* Accumulate 4 result values */
        adcChannelConfig.resultRegister = channel;                                                          /* use all registers */
#endif
    }else if(channel_config[group][channel].scan_type == CH_BACKGR)
    {

    }else if(channel_config[group][channel].scan_type == CH_QUEUE)
    {

    }

    adcChannelConfig.inputClass = IfxVadc_InputClasses_group0;                                          /* Resolution & Sample time */
    adcChannelConfig.rightAlignedStorage = TRUE;                                                        /* Aligned */
    if(group == groups_config[group].master)
    {
        adcChannelConfig.backgroundChannel = (channel_config[group][channel].scan_type == CH_BACKGR)? TRUE:FALSE;
        adcChannelConfig.synchonize = FALSE;
    }else
    {
        //adcChannelConfig.synchonize = TRUE;
    }
    IfxVadc_Adc_initChannel(&rsm_vadc->adcChannel[group][channel], &adcChannelConfig);                          /* initialize the channel */
    if(group == groups_config[group].master)
    {
        if(channel_config[group][channel].scan_type == CH_SCAN)
        {
            IfxVadc_Adc_configureWaitForReadMode(&rsm_vadc->adcChannel[group][channel], TRUE);
            unsigned channels = (1 << adcChannelConfig.channelId);
            unsigned mask = channels;
            IfxVadc_Adc_setScan(&rsm_vadc->adcGroup[group], channels, mask);                                        /* add to scan list */
        }else if(channel_config[group][channel].scan_type == CH_BACKGR)
        {
            /* add to background scan */
        }
        else if(channel_config[group][channel].scan_type == CH_QUEUE)
        {
            /* add to queue scan */
        }
    }
}
static void vdc_group00_channel00_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_0,IfxVadc_ChannelId_0);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_0,IfxVadc_ChannelId_0);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group00_channel01_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_0,IfxVadc_ChannelId_1);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_0,IfxVadc_ChannelId_1);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group00_channel02_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_0,IfxVadc_ChannelId_2);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_0,IfxVadc_ChannelId_2);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group00_channel03_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_0,IfxVadc_ChannelId_3);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_0,IfxVadc_ChannelId_3);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group00_channel04_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_0,IfxVadc_ChannelId_4);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_0,IfxVadc_ChannelId_4);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group00_channel05_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_0,IfxVadc_ChannelId_5);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_0,IfxVadc_ChannelId_5);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group00_channel06_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_0,IfxVadc_ChannelId_6);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_0,IfxVadc_ChannelId_6);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group00_channel07_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_0,IfxVadc_ChannelId_7);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_0,IfxVadc_ChannelId_7);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group00_channel08_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_0,IfxVadc_ChannelId_8);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_0,IfxVadc_ChannelId_8);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group00_channel09_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_0,IfxVadc_ChannelId_9);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_0,IfxVadc_ChannelId_9);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group00_channel10_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_0,IfxVadc_ChannelId_10);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_0,IfxVadc_ChannelId_10);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group00_channel11_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_0,IfxVadc_ChannelId_11);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_0,IfxVadc_ChannelId_11);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group01_channel00_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_1,IfxVadc_ChannelId_0);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_1,IfxVadc_ChannelId_0);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group01_channel01_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_1,IfxVadc_ChannelId_1);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_1,IfxVadc_ChannelId_1);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group01_channel02_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_1,IfxVadc_ChannelId_2);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_1,IfxVadc_ChannelId_2);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group01_channel03_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_1,IfxVadc_ChannelId_3);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_1,IfxVadc_ChannelId_3);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group01_channel04_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_1,IfxVadc_ChannelId_4);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_1,IfxVadc_ChannelId_4);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group01_channel05_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_1,IfxVadc_ChannelId_5);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_1,IfxVadc_ChannelId_5);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group01_channel06_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_1,IfxVadc_ChannelId_6);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_1,IfxVadc_ChannelId_6);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group01_channel07_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_1,IfxVadc_ChannelId_7);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_1,IfxVadc_ChannelId_7);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group01_channel08_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_1,IfxVadc_ChannelId_8);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_1,IfxVadc_ChannelId_8);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group01_channel09_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_1,IfxVadc_ChannelId_9);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_1,IfxVadc_ChannelId_9);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group01_channel10_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_1,IfxVadc_ChannelId_10);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_1,IfxVadc_ChannelId_10);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vdc_group01_channel11_init(void)
{   // create channel config
    vdc_group_channel_common_init(IfxVadc_GroupId_1,IfxVadc_ChannelId_11);
    vadc_group_channel_common_init_callback(IfxVadc_GroupId_1,IfxVadc_ChannelId_11);
}
/************************************************* DMA For VADC Init Functions ***********************************************************************/
static int vadc_dma_channel_common_init(int group)                              /* Common function dma initialization (can not use) */
{
    IfxDma_Dma_ChannelConfig chnCfg;

    dma_install_callback(VADC_LOW_ChannelId+group,vadc_dma_scan_complete_callback[group]);  /* Installing callback on dma channel*/
    dma_install_interrupt_vector(VADC_LOW_ChannelId+group);                                 /* Installing interrupt vector on dma channel*/

    // construct the channel configuration
    IfxDma_Dma_initChannelConfig(&chnCfg, &rsm_dma->dma);

    // select DMA channel which should be used
    chnCfg.channelId           = VADC_LOW_ChannelId+group;
    chnCfg.hardwareRequestEnabled  = TRUE;                          // will be triggered from vadc

    // source and destination address
    chnCfg.sourceCircularBufferEnabled = TRUE;
#ifdef VADC_RESULT_REG
    chnCfg.sourceAddress  = (uint32) &rsm_vadc->adcGroup[group].group->RES[VADC_RESULT_REG];            /* From vADC */
    chnCfg.sourceAddressCircularRange = IfxDma_ChannelIncrementCircular_none;                           /* Address is constant */
#else
    chnCfg.sourceAddressIncrementDirection = IfxDma_ChannelIncrementDirection_negative;
    chnCfg.sourceAddressIncrementStep = IfxDma_ChannelIncrementStep_2;
    chnCfg.sourceAddressIncrementDirection = IfxDma_ChannelIncrementDirection_negative;
    chnCfg.sourceAddress  = (uint32)  &rsm_vadc->adcGroup[group].group->RES[IfxVadc_ChannelResult_11];  /* From vADC */
    chnCfg.sourceAddressCircularRange = IfxDma_ChannelIncrementCircular_32768;                          /* Address is constant */
#endif
    chnCfg.destinationAddress  = (uint32) IFXCPU_GLB_ADDR_DSPR(IfxCpu_getCoreId(), dma_cannel_config[group].destinationAddress);// &vadc_samples[group][IfxVadc_ChannelId_7]);  /* To memory, every channel have yourself place */
    chnCfg.destinationAddressIncrementDirection = IfxDma_ChannelIncrementDirection_negative;                                    /* vADC scans from Channel 7 to Channel 0 */
    chnCfg.destinationAddressIncrementStep = IfxDma_ChannelIncrementStep_1;
//  chnCfg.destinationCircularBufferEnabled = TRUE;
//  chnCfg.destinationAddressCircularRange = IfxDma_ChannelIncrementCircular_16;

    // move size, transfer count and request/operation mode
    chnCfg.moveSize            = IfxDma_ChannelMoveSize_16bit;
    chnCfg.transferCount       = dma_cannel_config[group].transferCount;                    /* for channels to be scanned */
    chnCfg.requestMode         = IfxDma_ChannelRequestMode_completeTransactionPerRequest;   //IfxDma_ChannelRequestMode_oneTransferPerRequest;
    chnCfg.operationMode       = IfxDma_ChannelOperationMode_continuous;                    //IfxDma_ChannelOperationMode_single;

    // interrupt configuration
    chnCfg.channelInterruptEnabled       = TRUE;                                                        /* service request from DMA after all words have been transfered */
    chnCfg.channelInterruptPriority      = IFX_INTPRIO_DMA_CH_000+VADC_LOW_ChannelId+group;             /* Set interrupt priority of DMA transfer */
    chnCfg.channelInterruptTypeOfService = IfxCpu_getCoreId();

    // transfer configuration into DMA channel registers
    IfxDma_Dma_initChannel(&rsm_dma->chn[VADC_LOW_ChannelId+group], &chnCfg);
    IfxDma_enableChannelTransaction(rsm_dma->chn[VADC_LOW_ChannelId+group].dma, rsm_dma->chn[VADC_LOW_ChannelId+group].channelId);      /* Enable channel */
    return TRUE;
}
/******************************************************** Individual DMA channel setting function ************************************************/
static int vadc_dma_channel00_init(void)
{
    /* You can do self initialization on each channel */
    return vadc_dma_channel_common_init(IfxVadc_GroupId_0);
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static int vadc_dma_channel01_init(void)
{
    /* You can do self initialization on each channel */
    return vadc_dma_channel_common_init(IfxVadc_GroupId_1);
}
/************************************************* DMA complete callback ***********************************************************************/
void (*adc_complete_callback)(void) = NULL;
static void vadc_dma_scan_cannel00_complete_callback(int channel)
{
    /* Interrupt callback: End of scan vADC & DMA transfer. */
    /* Data in memory. You can process the data. You can signal. You can start a new scan.*/
    if(NULL != adc_complete_callback)adc_complete_callback();
}
/*----------------------------------------------------------------------------------------------------------------------------*/
static void vadc_dma_scan_cannel01_complete_callback(int channel)
{
    /* Interrupt callback: End of scan vADC & DMA transfer. */
    /* Data in memory. You can process the data. You can signal. You can start a new scan.*/
    for(int i=IfxVadc_ChannelResult_0;i<=IfxVadc_ChannelResult_11;++i)
    {
        mux_vadc_samples[IfxVadc_GroupId_0][i][mux_step_number] = vadc_samples[IfxVadc_GroupId_0][i];
        mux_vadc_samples[IfxVadc_GroupId_1][i][mux_step_number] = vadc_samples[IfxVadc_GroupId_1][i];
    }
    mux_step_number = (mux_step_number + 1) & (MUX_CN-1);
    bsp_set_vadc_mux(mux_step_number);
}
static void start_vadc_group(int group)
{
    IfxVadc_Adc_startScan(&rsm_vadc->adcGroup[group]);
}
typedef struct
{
    struct
    {
        IfxCcu6_Timer timer;                      /**< \brief Timer interface */
    }      drivers;

    uint32 count;
} App_Ccu6Timer;

#if appConfBOARD == BRD_MKU_TC224
typedef struct
{
    uint32_t    counter_100_uS;
    float       freq;
    uint32_t    pulses;
}ni_aux_data_t;
static ni_aux_data_t ni_aux_data[NI_AUX_TOTAL];
#endif

void ccu6_ISR_Timer(void)
{
    IfxDma_Dma_setChannelDestinationAddress(&rsm_dma->chn[VADC_LOW_ChannelId+IfxVadc_GroupId_0], (uint32) IFXCPU_GLB_ADDR_DSPR(IfxCpu_getCoreId(), dma_cannel_config[IfxVadc_GroupId_0].destinationAddress));
    IfxDma_Dma_setChannelSourceAddress(&rsm_dma->chn[VADC_LOW_ChannelId+IfxVadc_GroupId_0],&rsm_vadc->adcGroup[IfxVadc_GroupId_0].group->RES[IfxVadc_ChannelResult_11]);
    start_vadc_group(IfxVadc_GroupId_0);
    IfxDma_Dma_setChannelDestinationAddress(&rsm_dma->chn[VADC_LOW_ChannelId+IfxVadc_GroupId_1], (uint32) IFXCPU_GLB_ADDR_DSPR(IfxCpu_getCoreId(), dma_cannel_config[IfxVadc_GroupId_1].destinationAddress));
    IfxDma_Dma_setChannelSourceAddress(&rsm_dma->chn[VADC_LOW_ChannelId+IfxVadc_GroupId_1],&rsm_vadc->adcGroup[IfxVadc_GroupId_1].group->RES[IfxVadc_ChannelResult_11]);
    start_vadc_group(IfxVadc_GroupId_1);

    IfxCpu_enableInterrupts();
    IfxCcu6_clearInterruptStatusFlag(&MODULE_CCU60, IfxCcu6_InterruptSource_t13PeriodMatch);
#if appConfBOARD == BRD_MKU_TC224
    for(unsigned int i = 0; i < NI_AUX_TOTAL; ++i)                  /* For each item in NI_AUXs[] */
    {
        if(ni_aux_data[i].counter_100_uS < (uint32_t)(NI_AUX_TIMEOUT / CCU60_TIME))
        {
            ++ni_aux_data[i].counter_100_uS;                                        /* Inc every 100 uS */
        }else if (ni_aux_data[i].counter_100_uS == (uint32_t)(NI_AUX_TIMEOUT / CCU60_TIME))
        {
            ++ni_aux_data[i].counter_100_uS;
            ni_aux_data[i].freq = 0.0;
        }
    }
#endif
}
static void Ccu6Timer_init(void)
{
    App_Ccu6Timer g_Ccu6Timer;
    /* disable interrupts */
    boolean              interruptState = IfxCpu_disableInterrupts();
    /* create configuration */
    IfxCcu6_Timer_Config timerConfig;
    IfxCcu6_Timer_initModuleConfig(&timerConfig, &MODULE_CCU60);

    /* configure the frequency of the timer in case of internal start */
    /* this frequency will be set for the timer block selected later */
    /* The Serial Peripheral Bus has a default Frequency of Fcc6 = 100000000 Hz = 100 MHz
     * Possible frequencies for the CCU6 timer are:
     *       - 100000000 Hz = 100 MHz   (Fcc6)
     *       - 50000000 Hz  = 50 MHz    (Fcc6/2)
     *       - 25000000 Hz  = 25 MHz    (Fcc6/4)
     *       - 12500000 Hz  = 12.5 MHz  (Fcc6/8)
     *       - 6250000 Hz   = 6.25 MHz  (Fcc6/16)
     *       - 3125000 Hz   ~ 3 MHz     (Fcc6/32)
     *       - 1562500 Hz   ~ 1.5 MHz   (Fcc6/64)
     *       - 781250 Hz    ~ 780 KHz   (Fcc6/128)
     *       - 390625 Hz    ~ 390 KHz   (Fcc6/256)
     *       - 195312.5 Hz  ~ 200 KHz   (Fcc6/512)
     *       - 97656.25 Hz  ~ 100 KHz   (Fcc6/1024)
     *       - 48828.12 Hz  ~ 50 KHz    (Fcc6/2048)
     *       - 24414.06 Hz  ~ 25 KHz    (Fcc6/4096)
     *       - 12207.03 Hz  ~ 12.5 KHz  (Fcc6/8192)
     *       - 6103.51 Hz   ~ 6 KHz     (Fcc6/16384)
     *       - 3051.75 Hz   ~ 3 KHz     (Fcc6/32768)
     */
    float32 ccu6_freq = IfxScuCcu_getSpbFrequency();
    timerConfig.base.t13Frequency = ccu6_freq;
    timerConfig.base.t13Period = ccu6_freq * CCU60_TIME;
    /* select the timer that needs to be started */
    timerConfig.timer = IfxCcu6_TimerId_t13;

    /* select the synchronous operation if both timers need to be start at the same time */
    /* previous selection of timer block can be ignored in this mode */
    timerConfig.synchronousOperation = FALSE;

    /* configure the clock for internal mode */
    timerConfig.clock.t13ExtClockEnabled   = FALSE;
    timerConfig.clock.t13ExtClockInput     = NULL_PTR;
    timerConfig.clock.t13countingInputMode = IfxCcu6_CountingInputMode_internal;

    /* configure the selected timer block */
    timerConfig.timer13.counterValue = 0;

    /* configure the interrupts */
    timerConfig.interrupt1.source         = IfxCcu6_InterruptSource_t13PeriodMatch;
    timerConfig.interrupt1.serviceRequest = IfxCcu6_ServiceRequest_3;
    timerConfig.interrupt1.priority       = ISR_PRIORITY_CCU6_TIMER;
    timerConfig.interrupt1.typeOfService  = IfxSrc_Tos_cpu0;

    /* configure triggers */
    timerConfig.trigger.t13InSyncWithT12 = FALSE;

    /* initialize the module */
    IfxCcu6_Timer_initModule(&g_Ccu6Timer.drivers.timer, &timerConfig);
    /* Activate the line ServiceRequest_3 to route the T13 period match event trigger to the VADC module */
    IfxCcu6_enableInterrupt(&MODULE_CCU60, IfxCcu6_InterruptSource_t13PeriodMatch);
    IfxCcu6_routeInterruptNode(&MODULE_CCU60, IfxCcu6_InterruptSource_t13PeriodMatch, IfxCcu6_ServiceRequest_3);
    _install_int_handler(ISR_PRIORITY_CCU6_TIMER, (void (*)(int))ccu6_ISR_Timer, ISR_PRIORITY_CCU6_TIMER);
    /* enable interrupts again */
    IfxCpu_restoreInterrupts(interruptState);
    IfxCcu6_Timer_start(&g_Ccu6Timer.drivers.timer);
    return;
}

IfxVadc_Adc_Group* vadc_get_adcGroup(int group)
{
    return &rsm_vadc->adcGroup[group];
}
IfxVadc_Adc_Channel* vadc_get_adcChannel(int group,int channel)
{
    return &rsm_vadc->adcChannel[group][channel];
}
unsigned short read_vadc(int channel)
{
    unsigned short ret;
    ret = vadc_samples[channel/8][channel%8];
    return ret;
}
/******************** TriCore GTM PWM ********************************************/

#define PWM_CLKSRC_FREQUENCY    IfxGtm_Cmu_getGclkFrequency(&MODULE_GTM)    /*TOM CLK source frequency                      */
#define PWM_CLKSRC_DIVIDER_1    16                                          /*TOM CLK source frequency divider for Fxclk1   */
#define PWM_CLKSRC_DIVIDER_2    256                                         /*TOM CLK source frequency divider for Fxclk2   */
#define PWM_THRESHOLD_FREQUENCY 100                                         /*threshold frequency for switching divider (Hz)*/

static IfxGtm_Tom_ToutMap *pwm_out_pin[PWM_TOTAL] =
{
#define pwm_xmacro(name, port,period,ainput) port,
    PWM_XLIST(pwm_xmacro)
#undef pwm_xmacro
};
extern unsigned int pwm_frequency[PWM_TOTAL];

static IfxGtm_Tom_Pwm_Config g_tomConfig[PWM_TOTAL];                /* Timer configuration structure                */
static IfxGtm_Tom_Pwm_Driver g_tomDriver[PWM_TOTAL];                /* Timer Driver structure                       */
/* This function initializes the TOM */
unsigned int mcal_initPwm(int pwm)
{
    unsigned int ret = ERR_FAIL;
    unsigned int divider_value = PWM_CLKSRC_DIVIDER_1;

    if(!IfxGtm_isEnabled(&MODULE_GTM))
    {
        IfxGtm_enable(&MODULE_GTM);                                     /* Enable GTM                                   */
    }
    if(!IfxGtm_Cmu_isFxClockEnabled(&MODULE_GTM))
    {
        IfxGtm_Cmu_enableClocks(&MODULE_GTM, GTM_PWM_CLK);              /* Enable the FXU clock                         */
    }
    /* Initialize the configuration structure with default parameters */
    IfxGtm_Tom_Pwm_initConfig(&g_tomConfig[pwm], &MODULE_GTM);

    g_tomConfig[pwm].tom = pwm_out_pin[pwm]->tom;                       /* Select the TOM depending on the LED          */
    g_tomConfig[pwm].tomChannel = pwm_out_pin[pwm]->channel;            /* Select the channel depending on the LED      */
    if (pwm_frequency[pwm] >= PWM_THRESHOLD_FREQUENCY)
    {
        g_tomConfig[pwm].clock = IfxGtm_Tom_Ch_ClkSrc_cmuFxclk1;
        divider_value = PWM_CLKSRC_DIVIDER_1;
    }
    else
    {
        g_tomConfig[pwm].clock = IfxGtm_Tom_Ch_ClkSrc_cmuFxclk2;
        divider_value = PWM_CLKSRC_DIVIDER_2;
    }
    g_tomConfig[pwm].period = (unsigned int)(PWM_CLKSRC_FREQUENCY / (divider_value * pwm_frequency[pwm]));  /* Set the timer period */
    g_tomConfig[pwm].pin.outputPin = pwm_out_pin[pwm];                  /* Set the PWM port pin as output               */
    g_tomConfig[pwm].synchronousUpdateEnabled = TRUE;                   /* Enable synchronous update                    */

    IfxGtm_Tom_Pwm_init(&g_tomDriver[pwm], &g_tomConfig[pwm]);          /* Initialize the GTM TOM                       */
    IfxGtm_Tom_Pwm_start(&g_tomDriver[pwm], TRUE);                      /* Start the PWM                                */
    ret = ERR_SUCCESS;
    return ret;
}

/* This function sets the duty cycle of the PWM */
unsigned int mcal_setDutyCyclePWM(int pwm,uint32 dutyCycle)
{
    unsigned int ret = ERR_FAIL;
    uint32 tmp_dutyCycle = g_tomConfig[pwm].period *dutyCycle/PWM_RESOL;
    if(tmp_dutyCycle != g_tomConfig[pwm].dutyCycle)
    {
        g_tomConfig[pwm].dutyCycle = tmp_dutyCycle;                                 /* Change the value of the duty cycle           */
        IfxGtm_Tom_Pwm_init(&g_tomDriver[pwm], &g_tomConfig[pwm]);                  /* Re-initialize the PWM                        */
    }
    ret = ERR_SUCCESS;
    return ret;
}
/******************** TriCore GTM NI ********************************************/
#if appConfBOARD == BRD_MKU_TC224
static IfxGtm_Tim_In timDriver[NI_TOTAL];
unsigned int mcal_ni_init(const unsigned int ulFlags)
{
    IFX_UNUSED_PARAMETER(ulFlags);
    int ret = ERR_NOT_INIT;
    IfxGtm_Tim_In_Config configTim;

    if(!IfxGtm_isEnabled(&MODULE_GTM))
    {
        IfxGtm_enable(&MODULE_GTM);
    }
    if(!IfxGtm_Cmu_isClkClockEnabled(&MODULE_GTM, IFXGTM_CMU_CLKEN_CLK0))
    {
        // set CMU0 frequency
        IfxGtm_Cmu_setClkFrequency(&MODULE_GTM, IfxGtm_Cmu_Clk_0, RSM_CMU_CLK_0);
        // enable CMU0 clock
        IfxGtm_Cmu_enableClocks(&MODULE_GTM, IFXGTM_CMU_CLKEN_CLK0);
    }

    for(unsigned int i = 0; i < NI_TOTAL; ++i)                  /* For each item in NIs[] */
    {
        IfxGtm_Tim_In_initConfig(&configTim, &MODULE_GTM);
        configTim.capture.clock       = IfxGtm_Cmu_Clk_0;
        configTim.capture.mode        = Ifx_Pwm_Mode_rightAligned;          // The PWM period starts with a falling edge
        configTim.filter.inputPin     = NIs[i].pin_in;                      // select channel
        configTim.filter.inputPinMode = IfxPort_Mode_inputNoPullDevice;     // select mode
        configTim.filter.risingEdgeMode        = IfxGtm_Tim_In_ConfigFilterMode_immediateEdgePropagation;
        configTim.filter.fallingEdgeMode       = IfxGtm_Tim_In_ConfigFilterMode_immediateEdgePropagation;
        configTim.filter.risingEdgeFilterTime  = /*2.75e-3;*/100.e-6;
        configTim.filter.fallingEdgeFilterTime = /*2.75e-3;*/100.e-6;
        IfxGtm_Tim_In_init(&timDriver[i], &configTim);

        switch(NIs[i].ni_type)
        {
        case NI_INDUCTOR:
            /* Control pin configure as output */
            IfxPort_setPinModeOutput(NIs[i].pin_ctrl->port, NIs[i].pin_ctrl->pinIndex, IfxPort_OutputMode_pushPull, IfxPort_OutputIdx_general);
            IfxPort_setPinHigh(NIs[i].pin_ctrl->port, NIs[i].pin_ctrl->pinIndex);
            break;
        case NI_HALL:
            /* Control pin configure as output */
            IfxPort_setPinModeOutput(NIs[i].pin_ctrl->port, NIs[i].pin_ctrl->pinIndex, IfxPort_OutputMode_pushPull, IfxPort_OutputIdx_general);
            IfxPort_setPinLow(NIs[i].pin_ctrl->port, NIs[i].pin_ctrl->pinIndex);
            break;
        default:
            break;
        }
    }
    ret = ERR_SUCCESS;
    return ret;
}
int mcal_ni_read(void * const pvBuffer, const unsigned int xBytes)
{
    int ret = ERR_VALUE;
    NiData_t* out = pvBuffer;
    if (IfxGtm_Tim_Ch_isNewValueEvent(timDriver[xBytes].channel))
    {
//              Ifx_GTM_TIM_CH_GPR0 GPR0;
        Ifx_GTM_TIM_CH_GPR1 GPR1;
        uint32 period_ticks;
        uint32 ni_counter;
        float _frequency;
        IfxGtm_Tim_Ch_clearNewValueEvent(timDriver[xBytes].channel);
        // get values from registers
        GPR1.U       = timDriver[xBytes].channel->GPR1.U;
//              GPR0.U       = timDriver[xBytes].channel->GPR0.U;
        period_ticks = GPR1.B.GPR1;
        ni_counter = GPR1.B.ECNT;
        // calculate frequency
        _frequency = IfxGtm_Cmu_getClkFrequency(&MODULE_GTM, IfxGtm_Cmu_Clk_0,TRUE);
        _frequency /= (float)period_ticks;
        out->freq = _frequency;
        out->pulses = ni_counter;
        ret = ERR_SUCCESS;
    }
    return ret;
}
static void eru_ISR_req_common(uint32_t chn)
{
    /* disable interrupts */
    boolean interruptState = IfxCpu_disableInterrupts();
    ni_aux_data[chn].freq = 1 / (CCU60_TIME  * ni_aux_data[chn].counter_100_uS);
    ++ni_aux_data[chn].pulses;
    ni_aux_data[chn].counter_100_uS = 0;
    /* enable interrupts again */
    IfxCpu_restoreInterrupts(interruptState);
}
static void eru_ISR_req0(void)
{
    eru_ISR_req_common(0);
}
static void eru_ISR_req1(void)
{
    eru_ISR_req_common(1);
}
static void (* const eru_ISR_req[NI_AUX_TOTAL])(void) =                      /* Array of eru initialization function for every vADC group */
{
        eru_ISR_req0,eru_ISR_req1
};
unsigned int mcal_ni_aux_init(const unsigned int ulFlags)
{
    IFX_UNUSED_PARAMETER(ulFlags);
    int ret = ERR_NOT_INIT;
    /* disable interrupts */
    boolean interruptState = IfxCpu_disableInterrupts();
    for(unsigned int i = 0; i < NI_AUX_TOTAL; ++i)                  /* For each item in NIs[] */
    {
        ni_aux_data[i].counter_100_uS   = 0;
        ni_aux_data[i].freq             = 0;
        ni_aux_data[i].pulses           = 0;
        /* select external request pin */
        IfxScu_Req_In *reqPin = NI_AUXs[i].pin_req;
        /* initialize this pin with pull-up enabled */
        /* this function will also configure the input multiplexers of the ERU (EICRm.EXISx) */
        IfxScuEru_initReqPin(reqPin, IfxPort_InputMode_pullDown);

        /* determine input channel EICRm depending on input pin */
        IfxScuEru_InputChannel inputChannel = (IfxScuEru_InputChannel)reqPin->channelId;

        /* signal destination */
        IfxScuEru_InputNodePointer triggerSelect = IfxScuEru_InputNodePointer_0 + i;                           /* TRx0 + ni aux number */
        IfxScuEru_OutputChannel    outputChannel = IfxScuEru_OutputChannel_0 + i;                              /* OGU channel 0 + ni aux number */

        /* input channel configuration */
        IfxScuEru_disableFallingEdgeDetection(inputChannel);                                               /* EICRm.FENn */
        IfxScuEru_enableRisingEdgeDetection(inputChannel);                                                 /* EICRm.RENn */
        IfxScuEru_enableAutoClear(inputChannel);                                                           /* EICRm.LDENn */

        /* Connecting Matrix, Event Trigger Logic ETL block */
        IfxScuEru_enableTriggerPulse(inputChannel);                                                        /* EICRm.EIENn */
        IfxScuEru_connectTrigger(inputChannel, triggerSelect);                                             /* EICRm.INPn */

        /* output channels, OutputGating Unit OGU block */
        IfxScuEru_setFlagPatternDetection(outputChannel, inputChannel, TRUE);                              /* IGCRm.IPENn */
        IfxScuEru_enablePatternDetectionTrigger(outputChannel);                                            /* IGCRm.GEENn */
        IfxScuEru_setInterruptGatingPattern(outputChannel, IfxScuEru_InterruptGatingPattern_patternMatch); /* IGCEm.IGPn */

        volatile Ifx_SRC_SRCR *src = &MODULE_SRC.SCU.SCU.ERU[(int)outputChannel % 4];
        IfxSrc_init(src, IfxSrc_Tos_cpu0, ISR_PRIORITY_ERU_REQ0 + i);
        _install_int_handler(ISR_PRIORITY_ERU_REQ0 + i, (void (*)(int))eru_ISR_req[i], ISR_PRIORITY_ERU_REQ0 + i);
        IfxSrc_enable(src);

        switch(NI_AUXs[i].ni_type)
        {
        case NI_INDUCTOR:
            /* Control pin configure as output */
            IfxPort_setPinModeOutput(NI_AUXs[i].pin_ctrl->port, NI_AUXs[i].pin_ctrl->pinIndex, IfxPort_OutputMode_pushPull, IfxPort_OutputIdx_general);
            IfxPort_setPinHigh(NI_AUXs[i].pin_ctrl->port, NI_AUXs[i].pin_ctrl->pinIndex);
            break;
        case NI_HALL:
            /* Control pin configure as output */
            IfxPort_setPinModeOutput(NI_AUXs[i].pin_ctrl->port, NI_AUXs[i].pin_ctrl->pinIndex, IfxPort_OutputMode_pushPull, IfxPort_OutputIdx_general);
            IfxPort_setPinLow(NI_AUXs[i].pin_ctrl->port, NI_AUXs[i].pin_ctrl->pinIndex);
            break;
        default:
            break;
        }
    }

    /* enable interrupts again */
    IfxCpu_restoreInterrupts(interruptState);
    ret = ERR_SUCCESS;
    return ret;
}
int mcal_ni_aux_read(void * const pvBuffer, const unsigned int xBytes)
{
    int ret = ERR_VALUE;
    NiData_t* out = pvBuffer;
    out->freq = ni_aux_data[xBytes].freq;
    out->pulses = ni_aux_data[xBytes].pulses;
    ret = ERR_SUCCESS;
    return ret;
}
#endif
/******************** TriCore DFLASH ********************************************/
#if appConfBOARD == BRD_TCU_TC224
#include "IfxFlash.h"
uint8 rtos_dflash_waitUnbusy(uint32 flash, IfxFlash_FlashType flashType)        /* Waiting Procedure for RTOS Implementation */
{
    if (flash == 0)
    {
        while (FLASH0_FSR.U & (1 << flashType))
        {taskYIELD();}                                                          /* Call RTOS Scheduler */
    }
    else
    {
        return 1; // invalid flash selected
    }
    __dsync();
    return 0;     // finished
}
void dfash_erase(unsigned int address,unsigned int sect)                            /* Erase "sect" sectors in DFLASH from "address" */
{
    unsigned short  endinitSfty_pw = IfxScuWdt_getSafetyWatchdogPasswordInline();
    rtos_dflash_waitUnbusy(0, IfxFlash_FlashType_D0);
    IfxScuWdt_clearSafetyEndinitInline(endinitSfty_pw);
    IfxFlash_eraseMultipleSectors(address,sect);
    IfxScuWdt_setSafetyEndinitInline(endinitSfty_pw);
    rtos_dflash_waitUnbusy(0, IfxFlash_FlashType_D0);
}
void dflash_programm(unsigned int address,long long value)                          /* Write 64-bits "value" to "address" in DFLASH */
{
    unsigned short  endinitSfty_pw = IfxScuWdt_getSafetyWatchdogPasswordInline();
    rtos_dflash_waitUnbusy(0, IfxFlash_FlashType_D0);
    IfxFlash_enterPageMode(address);
    rtos_dflash_waitUnbusy(0, IfxFlash_FlashType_D0);
    IfxFlash_loadPage2X32(address, (unsigned int)value, (unsigned int)(value>>32));
    IfxScuWdt_clearSafetyEndinitInline(endinitSfty_pw);
    IfxFlash_writePage(address);
    IfxScuWdt_setSafetyEndinitInline(endinitSfty_pw);
    rtos_dflash_waitUnbusy(0, IfxFlash_FlashType_D0);
}
long long dflash_cell_read(unsigned int cell_address)
{
    long long *ptr_sector = NULL;
    long long temp_read = 0;

    ptr_sector = (long long *)cell_address;
    temp_read = *(ptr_sector);

    return temp_read;
}
#endif
