/*
 * bsp.c
 *
 *  Created on: 14 мар. 2022 г.
 *      Author: 038070
 */
#include "bsp.h"
#include "can_j1939_protocol.h"
#include "can_protocol_detect.h"

#if appConfBOARD == BRD_MKU_TC224

const unsigned int      rsm_my_address = ADDRESS_MKU;

#elif appConfBOARD == BRD_PU_TC212

const unsigned int      rsm_my_address = ADDRESS_PU;

#elif appConfBOARD == BRD_TCU_TC224

const unsigned int      rsm_my_address = ADDRESS_TCU_2;

#endif

tcu_data_t              tcu_data;
tcu_calibration_t       tcu_calibration;
tcu_command_t           tcu_command;
tcu_control_t           tcu_control = {.calibration = &tcu_calibration};
const tcu_calibration_t tcu_calibration_default =
{
     .d_max         = 4500/10,  .r_min         = 250/10,    .d_zero       = 1200/10,     .r_zero     = 1100/10,
     .pwm_curr_max  = 500,      .pwm_curr_min  = 100,       .pwm_freq     = 200,        .pwm_mode   = 1,
     .accel_rate    = 150,      .deaccel_rate  = 50,        .status       = 0,
};
/***************************************************************************************
 * X macros for creating a config of DO controls
 *
 *           Port          Pin     Inversion
 */
const DOconf_t DOconf[] =
{
#define do_xmacro(_name, _port , _pin, _inv) {.port = _port, .pin = _pin, .inv = _inv},
        DO_XLIST(do_xmacro)
#undef do_xmacro
};
/***************************************************************************************
 * X macros for creating a config of DI vadc controls
 *
 *                                                                  AI ndx
 */
const DI_vadc_conf_t DI_vadc_conf[] =
{
#define di_vadc_xmacro(_name, _ai_ndx, _threshold, _hysteresis) {.ai_ndx = _ai_ndx, .threshold = _threshold, .hysteresis = _hysteresis},
        DI_VADC_XLIST(di_vadc_xmacro)
#undef di_vadc_xmacro
};
const  descriptors_table_t descriptors_table[] =
{
        /*  Table Of Available Devices */
        {.name = "CAN",     .descriptor = &CAN},
        {.name = "DO",      .descriptor = &DO},
        {.name = "PWM",     .descriptor = &PWM},
        {.name = "AI",      .descriptor = &AI},
        {.name = "DI_VADC", .descriptor = &DI_VADC},
        {.name = "DFLASH",  .descriptor = &DFLASH},
        {.name = "CLBRTN",  .descriptor = &CLBRTN},
#if 0
        {.name = "NI",      .descriptor = &NI},
        {.name = "NI_AUX",  .descriptor = &NI_AUX},
        {.name = "EEPROM",  .descriptor = &EEPROM},
        {.name = "UART0",   .descriptor = &UART[0]},
        {.name = "UART1",   .descriptor = &UART[1]},
        {.name = "UART2",   .descriptor = &UART[2]},
        {.name = "UART3",   .descriptor = &UART[3]},
        {.name = "CAN0",    .descriptor = &CAN[0]},
        {.name = "CAN1",    .descriptor = &CAN[1]},
        {.name = "CAN2",    .descriptor = &CAN[2]},
        {.name = "CAN3",    .descriptor = &CAN[3]},
        {.name = "CAN4",    .descriptor = &CAN[4]},
        {.name = "CAN5",    .descriptor = &CAN[5]},
        {.name = "LEDS",    .descriptor = &LEDS},
        {.name = "DI",      .descriptor = &DI},
        {.name = "DI_MUX",  .descriptor = &DI_MUX},
        {.name = "ADC0",    .descriptor = &ADC[0]},
        {.name = "PWM01",   .descriptor = &PWM[PWM_01]},
        {.name = "PWM02",   .descriptor = &PWM[PWM_02]},
        {.name = "NIA",     .descriptor = &NIA},
        {.name = "HMI",     .descriptor = &HMI},
        {.name = "KBD",     .descriptor = &KBD},
#endif
};
const  int size_of_descriptors_table = sizeof(descriptors_table)/sizeof(descriptors_table[0]);
/********************* VADC MUX **************************************/
void bsp_set_vadc_mux(int _mux_step_number)
{
    struct
    {
        int dmux_0;
        int dmux_1;
        int dmux_2;
    }const dmux_scan_table[] =
    {
            {DO_OFF,    DO_OFF,     DO_OFF},
            {DO_ON,     DO_OFF,     DO_OFF},
            {DO_OFF,    DO_ON,      DO_OFF},
            {DO_ON,     DO_ON,      DO_OFF},
            {DO_OFF,    DO_OFF,     DO_ON},
            {DO_ON,     DO_OFF,     DO_ON},
            {DO_OFF,    DO_ON,      DO_ON},
            {DO_ON,     DO_ON,      DO_ON},
    };
    RSM_write(dd_DO,(void*)dmux_scan_table[_mux_step_number].dmux_0,MUX_CTRLA_DO);
    RSM_write(dd_DO,(void*)dmux_scan_table[_mux_step_number].dmux_1,MUX_CTRLB_DO);
    RSM_write(dd_DO,(void*)dmux_scan_table[_mux_step_number].dmux_2,MUX_CTRLC_DO);
}
/********************* CAN **************************************/
#include "FreeRTOS.h"
#include "task.h"
#include "IfxMultican_Can.h"
/*================================================================================================*/
#define BASE_MESSAGE_OBJECT_ID     (IfxMultican_MsgObjId)0     /* Source message object ID                          */
#define NUMBER_OF_EXT_RX_MO         (1)
#define NUMBER_OF_STD_RX_MO         (1)
#define NUMBER_OF_RX_MO             (NUMBER_OF_STD_RX_MO+NUMBER_OF_EXT_RX_MO)
#define NUMBER_OF_EXT_TX_MO         (1)
#define NUMBER_OF_STD_TX_MO         (1)
#define NUMBER_OF_TX_MO             (NUMBER_OF_STD_TX_MO+NUMBER_OF_EXT_TX_MO)
#define MESSAGE_OBJECT_PER_NODE     (NUMBER_OF_RX_MO+NUMBER_OF_TX_MO)
/*================================================================================================*/
#define RX_INTERRUPT_SRC_ID         IfxMultican_SrcId_0         /* Receive interrupt service request ID              */
typedef struct
{
    IfxMultican_Can                 can;                   /* CAN module handle to HW module SFR set                 */
    IfxMultican_Can_Config          canConfig;             /* CAN module configuration structure                     */
    IfxMultican_Can_Node            canSrcNode;            /* CAN source node handle data structure                  */
    IfxMultican_Can_Node            canDstNode;            /* CAN destination node handle data structure             */
    IfxMultican_Can_NodeConfig      canNodeConfig;         /* CAN node configuration structure                       */
    IfxMultican_Can_MsgObj          canSrcMsgObj;          /* CAN source message object handle data structure        */
    IfxMultican_Can_MsgObj          canDstMsgObj;          /* CAN destination message object handle data structure   */
    IfxMultican_Can_MsgObjConfig    canMsgObjConfig;       /* CAN message object configuration structure             */
    IfxMultican_Message             txMsg;                 /* Transmitted CAN message structure                      */
    IfxMultican_Message             rxMsg;                 /* Received CAN message structure                         */
} AppMulticanType;
static AppMulticanType   *g_multican[CAN_TOTAL];            /* Global MULTICAN configuration and control structure   */
/*================================================================================================*/
void canRxISR(int can_ndx);
void can1RxISR(int arg)
{
    canRxISR(CAN_1);
}
void can2RxISR(int arg)
{
    canRxISR(CAN_2);
}
extern QueueHandle_t xcanRxQ[CAN_TOTAL];                      /* can Rx Queue */
void canRxISR(int can_ndx)
{
    BaseType_t ulHigherPriorityTaskWoken = pdFALSE;
    can_message_t can_message;

    /* Read the received CAN message and store the status of the operation */
    IfxMultican_Status readStatus = IfxMultican_Can_MsgObj_readMessage(&g_multican[can_ndx]->canDstMsgObj, &g_multican[can_ndx]->rxMsg);
    Ifx_CAN_MO *hwObj = IfxMultican_MsgObj_getPointer(g_multican[can_ndx]->canDstMsgObj.node->mcan, g_multican[can_ndx]->canDstMsgObj.msgObjId);
    /* If no new data has been received, report an error */
    if( !( readStatus & IfxMultican_Status_newData ) )
    {

    }

    /* If new data has been received but with one message lost, report an error */
    if( readStatus == IfxMultican_Status_newDataButOneLost )
    {

    }
    {
        can_message.canID = g_multican[can_ndx]->rxMsg.id;
        can_message.dlc = g_multican[can_ndx]->rxMsg.lengthCode;
        can_message.data32[0] = g_multican[can_ndx]->rxMsg.data[0];
        can_message.data32[1] = g_multican[can_ndx]->rxMsg.data[1];
        can_message.ext = hwObj->AR.B.IDE;
        xQueueSendFromISR( xcanRxQ[can_ndx], &can_message, &ulHigherPriorityTaskWoken );
    }
    portYIELD_FROM_ISR(ulHigherPriorityTaskWoken);
}
struct can_s
{
    Ifx_CAN *module;
    IfxMultican_NodeId node;
    uint32 baudrate;
    IFX_CONST IfxMultican_Rxd_In *rx;
    IFX_CONST IfxMultican_Txd_Out *tx;
    void(*rxISR)(int);
}const can_config_user[CAN_TOTAL] =
{
#define can_xmacro(_name, _mod, _node, _baudrate, _rx_pin, _tx_pin, _rxISR) {\
                    .module = _mod, \
                    .node = _node, \
                    .baudrate = _baudrate, \
                    .rx = _rx_pin, \
                    .tx = _tx_pin, \
                    .rxISR = _rxISR, \
                    },
    CAN_XLIST(can_xmacro)
#undef can_xmacro
};
/*================================================================================================*/
int ll_can_send(int can_ndx, can_message_t *can_message)
{
    int ret = ERR_SUCCESS;
    /* Initialization of the TX message */
    IfxMultican_Message_init(&g_multican[can_ndx]->txMsg,can_message->canID,can_message->data32[0],can_message->data32[1],can_message->dlc);

    /* Send the CAN message with the previously defined TX message content */
    if( IfxMultican_Status_notSentBusy == IfxMultican_Can_MsgObj_sendMessage(&g_multican[can_ndx]->canSrcMsgObj, &g_multican[can_ndx]->txMsg) )
    {
        ret = ERR_BUSY;
    }
    return ret;
}
/*================================================================================================*/
int ll_can_init(int can_ndx)
{
	static bool module_is_init = FALSE;
    int ret = ERR_SUCCESS;
    g_multican[can_ndx] = (AppMulticanType*)pvPortMalloc(sizeof(AppMulticanType));
    /* ==========================================================================================
      * CAN module configuration and initialization:
      * ==========================================================================================
      *  - load default CAN module configuration into configuration structure
      *
      *  - initialize CAN module with the modified configuration
      * ==========================================================================================
      */
    if(FALSE == module_is_init)
    {
		 IfxMultican_Can_initModuleConfig(&g_multican[can_ndx]->canConfig, can_config_user[can_ndx].module);

		 IfxMultican_Can_initModule(&g_multican[can_ndx]->can, &g_multican[can_ndx]->canConfig);
		 module_is_init = TRUE;
    }
    else
    {
    	g_multican[can_ndx]->can.mcan = can_config_user[can_ndx].module;
    }

     /* ==========================================================================================
      * Source CAN node configuration and initialization:
      * ==========================================================================================
      *  - load default CAN node configuration into configuration structure
      *
      *  - assign source CAN node to CAN node 0
      *
      *  - initialize the source CAN node with the modified configuration
      * ==========================================================================================
      */
     IfxMultican_Can_Node_initConfig(&g_multican[can_ndx]->canNodeConfig, &g_multican[can_ndx]->can);

     g_multican[can_ndx]->canNodeConfig.nodeId            = can_config_user[can_ndx].node;
     g_multican[can_ndx]->canNodeConfig.loopBackMode      = FALSE;
     g_multican[can_ndx]->canNodeConfig.baudrate          = can_config_user[can_ndx].baudrate;
     g_multican[can_ndx]->canNodeConfig.txPin             = can_config_user[can_ndx].tx;
     g_multican[can_ndx]->canNodeConfig.rxPin             = can_config_user[can_ndx].rx;

     IfxMultican_Can_Node_init(&g_multican[can_ndx]->canSrcNode, &g_multican[can_ndx]->canNodeConfig);
     IfxMultican_Can_Node_init(&g_multican[can_ndx]->canDstNode, &g_multican[can_ndx]->canNodeConfig);

     /* ==========================================================================================
      * Source message object configuration and initialization:
      * ==========================================================================================
      *  - load default CAN message object configuration into configuration structure
      *
      *  - define the message object ID
      *  - define the CAN message ID used during arbitration phase
      *  - define the message object as a transmit message object
      *  - enable interrupt generation in case of CAN message transmission
      *  - define interrupt node pointer to be used
      *
      *  - initialize the source CAN message object with the modified configuration
      * ==========================================================================================
      */
     IfxMultican_Can_MsgObj_initConfig(&g_multican[can_ndx]->canMsgObjConfig, &g_multican[can_ndx]->canSrcNode);

     g_multican[can_ndx]->canMsgObjConfig.msgObjId = BASE_MESSAGE_OBJECT_ID + can_ndx * MESSAGE_OBJECT_PER_NODE;
     g_multican[can_ndx]->canMsgObjConfig.messageId = 0;
     g_multican[can_ndx]->canMsgObjConfig.frame = IfxMultican_Frame_transmit;
     g_multican[can_ndx]->canMsgObjConfig.control.extendedFrame = TRUE;
     g_multican[can_ndx]->canMsgObjConfig.control.matchingId = FALSE;

     IfxMultican_Can_MsgObj_init(&g_multican[can_ndx]->canSrcMsgObj, &g_multican[can_ndx]->canMsgObjConfig);

     /* ==========================================================================================
      * Destination message object configuration and initialization:
      * ==========================================================================================
      *  - load default CAN message object configuration into configuration structure
      *
      *  - define the message object ID (different than the ID used for source MO)
      *  - define the CAN message ID used during arbitration phase (same as ID used for source MO)
      *  - define the message object as a receive message object
      *  - enable interrupt generation in case of CAN message transmission
      *  - define interrupt node pointer to be used (different than the one used for source MO)
      *
      *  - initialize the destination CAN message object with the modified configuration
      * ==========================================================================================
      */

     IfxMultican_Can_MsgObj_initConfig(&g_multican[can_ndx]->canMsgObjConfig, &g_multican[can_ndx]->canDstNode);

     g_multican[can_ndx]->canMsgObjConfig.msgObjId = BASE_MESSAGE_OBJECT_ID + can_ndx * MESSAGE_OBJECT_PER_NODE + NUMBER_OF_RX_MO;
     g_multican[can_ndx]->canMsgObjConfig.messageId = 0;
     g_multican[can_ndx]->canMsgObjConfig.acceptanceMask = 0;
     g_multican[can_ndx]->canMsgObjConfig.frame = IfxMultican_Frame_receive;
     g_multican[can_ndx]->canMsgObjConfig.control.extendedFrame = TRUE;
     g_multican[can_ndx]->canMsgObjConfig.control.matchingId = FALSE /*TRUE*/;
     g_multican[can_ndx]->canMsgObjConfig.rxInterrupt.enabled = TRUE;
     g_multican[can_ndx]->canMsgObjConfig.rxInterrupt.srcId = RX_INTERRUPT_SRC_ID+can_ndx;

     IfxMultican_Can_MsgObj_init(&g_multican[can_ndx]->canDstMsgObj, &g_multican[can_ndx]->canMsgObjConfig);
     IfxSrc_init(&MODULE_SRC.CAN.CAN[0].INT[RX_INTERRUPT_SRC_ID+can_ndx], IfxSrc_Tos_cpu0, IFX_INTPRIO_CAN_N0_RX+can_ndx);
     IfxSrc_enable(&MODULE_SRC.CAN.CAN[0].INT[RX_INTERRUPT_SRC_ID+can_ndx]);
     _install_int_handler(IFX_INTPRIO_CAN_N0_RX+can_ndx, can_config_user[can_ndx].rxISR, IFX_INTPRIO_CAN_N0_RX+can_ndx);

    return ret;
}

void Software_reset(void)
{
    uint16 endinitSfty_pw;
    endinitSfty_pw = IfxScuWdt_getSafetyWatchdogPassword();
    IfxScuWdt_clearSafetyEndinit(endinitSfty_pw);
    MODULE_SCU.SWRSTCON.B.SWRSTREQ=1;
}
#include "IfxFlash.h"
/** \brief D-Flash
 *
 * This function is called from the run to  the D-Flash Erase & Program functionality
 */
void DFlash(uint8 SectorNum, uint32 KEYCODE, uint32 crc32)
{
    uint8 errors=0;
    uint16 endinitSfty_pw;
    uint32 flash       = 0;
    uint32 *TargetFlash=0xAF000000;
    uint32 crc_temp=TargetFlash;
    uint32 key_temp=(TargetFlash)+1;

    uint32 sector_addr = IfxFlash_dFlashTableEepLog[SectorNum].start;

    if ((KEYCODE==0)|(KEYCODE==0x5588))
    {
        key_temp=KEYCODE;
    }
    else
    {
        crc_temp=crc32;
    }
    endinitSfty_pw = IfxScuWdt_getSafetyWatchdogPassword();

    /* erase program flash */
    IfxScuWdt_clearSafetyEndinit(endinitSfty_pw);
    IfxFlash_eraseSector(sector_addr);
    IfxScuWdt_setSafetyEndinit(endinitSfty_pw);

    /* wait until unbusy */
    IfxFlash_waitUnbusy(flash, IfxFlash_FlashType_D0);

    /* program the given no of pages */
    uint32 pageAddr = sector_addr;
    errors = IfxFlash_enterPageMode(pageAddr);

    /* wait until unbusy */
    IfxFlash_waitUnbusy(flash, IfxFlash_FlashType_D0);

    IfxFlash_loadPage2X32(TargetFlash, crc_temp, key_temp);
    /* write page */
    IfxScuWdt_clearSafetyEndinit(endinitSfty_pw);
    IfxFlash_writePage(pageAddr);
    IfxScuWdt_setSafetyEndinit(endinitSfty_pw);

    /* wait until unbusy */
    IfxFlash_waitUnbusy(flash, IfxFlash_FlashType_D0);
}
