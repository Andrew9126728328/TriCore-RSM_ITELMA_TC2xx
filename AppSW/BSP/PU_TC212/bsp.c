/*
 * bsp.c
 *
 *  Created on: 14 мар. 2022 г.
 *      Author: 038070
 */
#include "bsp.h"
#include "can_protocol_detect.h"

const unsigned int      rsm_my_address = ADDRESS_PU;
pu_data_t               pu_data;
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
 * X macros for creating a config of DI mux controls
 *
 *                                            Mux          Channel
 */
const DI_mux_conf_t DI_mux_conf[] =
{
#define di_mux_xmacro(_name, _mux, _channel) {.mux = _mux, .chn = _channel},
        DI_MUX_XLIST(di_mux_xmacro)
#undef di_mux_xmacro
};
/***************************************************************************************
 * X macros for creating a config of DMUX controls
 *
 *                                            Mux          Channel
 */
const DMUXconf_t DMUXconf[] =
{
#define dmux_xmacro(_name, _port, _pin) {.port = _port, .pin = _pin},
        DMUX_XLIST(dmux_xmacro)
#undef dmux_xmacro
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
/***************************************************************************************
 * X macros for creating a config of KeyBoard controls
 *
 *                                            Mux          Channel
 */
const KBD_COLconf_t KBD_COLconf[] =
{
#define kbd_column_xmacro(_name, _port, _pin) {.port = _port, .pin = _pin},
        KBD_COLUMN_XLIST(kbd_column_xmacro)
#undef kbd_column_xmacro
};
const KBD_COLconf_t KBD_ROWconf[] =
{
#define kbd_row_xmacro(_name, _port, _pin) {.port = _port, .pin = _pin},
        KBD_ROW_XLIST(kbd_row_xmacro)
#undef kbd_row_xmacro
};
const  descriptors_table_t descriptors_table[] =
{
        /*  Table Of Available Devices */
        {.name = "CAN",     .descriptor = &CAN},
        {.name = "DO",      .descriptor = &DO},
        {.name = "DI_MUX",  .descriptor = &DI_MUX},
        {.name = "DI_VADC", .descriptor = &DI_VADC},
        {.name = "PWM",     .descriptor = &PWM},
        {.name = "AI",      .descriptor = &AI},
        {.name = "KBD",     .descriptor = &KBD},
#if 0
        {.name = "EEPROM",  .descriptor = &EEPROM},
        {.name = "DMA",     .descriptor = &DMA},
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
        {.name = "ADC0",    .descriptor = &ADC[0]},
        {.name = "PWM01",   .descriptor = &PWM[PWM_01]},
        {.name = "PWM02",   .descriptor = &PWM[PWM_02]},
        {.name = "NI",      .descriptor = &NI},
        {.name = "NIA",     .descriptor = &NIA},
        {.name = "HMI",     .descriptor = &HMI},
#endif
};
const  int size_of_descriptors_table = sizeof(descriptors_table)/sizeof(descriptors_table[0]);
/********************* VADC MUX **************************************/
void bsp_set_vadc_mux(int _mux_step_number)
{
#if 0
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
    RSM_write(dd_DO,(void*)dmux_scan_table[_mux_step_number].dmux_0,EMUX0_0);
    RSM_write(dd_DO,(void*)dmux_scan_table[_mux_step_number].dmux_1,EMUX0_1);
    RSM_write(dd_DO,(void*)dmux_scan_table[_mux_step_number].dmux_2,EMUX0_2);
    RSM_write(dd_DO,(void*)dmux_scan_table[_mux_step_number].dmux_0,EMUX1_0);
    RSM_write(dd_DO,(void*)dmux_scan_table[_mux_step_number].dmux_1,EMUX1_1);
    RSM_write(dd_DO,(void*)dmux_scan_table[_mux_step_number].dmux_2,EMUX1_2);
#endif
}
/********************* CAN **************************************/
#include "FreeRTOS.h"
#include "task.h"
#include "IfxMultican_Can.h"
/*================================================================================================*/
#define TX_EXT_MESSAGE_OBJECT_ID    (IfxMultican_MsgObjId)0     /* Source message object ID                          */
#define TX_STD_MESSAGE_OBJECT_ID    (IfxMultican_MsgObjId)1     /* Source message object ID                          */
#define RX_EXT_MESSAGE_OBJECT_ID    (IfxMultican_MsgObjId)2     /* Destination message object ID                     */
#define RX_STD_MESSAGE_OBJECT_ID    (IfxMultican_MsgObjId)3     /* Destination message object ID                     */
#define TX_INTERRUPT_SRC_ID         IfxMultican_SrcId_0         /* Transmit interrupt service request ID             */
#define RX_INTERRUPT_SRC_ID         IfxMultican_SrcId_1         /* Receive interrupt service request ID              */
#define ISR_PRIORITY_CAN_TX         2                           /* Define the CAN TX interrupt priority              */
#define ISR_PRIORITY_CAN_RX         1                           /* Define the CAN RX interrupt priority              */
/*================================================================================================*/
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
static AppMulticanType   *g_multican;                      /* Global MULTICAN configuration and control structure   */
/*================================================================================================*/
void can0RxCallback(void){}
extern QueueHandle_t xcanRxQ;                      /* can Rx Queue */
void can0RxISR(int arg)
{
    BaseType_t ulHigherPriorityTaskWoken = pdFALSE;
    can_message_t can_message;

    /* Read the received CAN message and store the status of the operation */
    IfxMultican_Status readStatus = IfxMultican_Can_MsgObj_readMessage(&g_multican->canDstMsgObj, &g_multican->rxMsg);
    Ifx_CAN_MO *hwObj = IfxMultican_MsgObj_getPointer(g_multican->canDstMsgObj.node->mcan, g_multican->canDstMsgObj.msgObjId);
    /* If no new data has been received, report an error */
    if( !( readStatus & IfxMultican_Status_newData ) )
    {

    }

    /* If new data has been received but with one message lost, report an error */
    if( readStatus == IfxMultican_Status_newDataButOneLost )
    {

    }
    {
        can_message.canID = g_multican->rxMsg.id;
        can_message.dlc = g_multican->rxMsg.lengthCode;
        can_message.data32[0] = g_multican->rxMsg.data[0];
        can_message.data32[1] = g_multican->rxMsg.data[1];
        can_message.ext = hwObj->AR.B.IDE;
        xQueueSendFromISR( xcanRxQ, &can_message, &ulHigherPriorityTaskWoken );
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
    void(*rxCallback)(IfxMultican_Message* msg);
}const can_config_user[CAN_TOTAL] =
{
#define can_xmacro(_name, _mod, _node, _baudrate, _rx_pin, _tx_pin, _rxCallback) {\
                    .module = _mod, \
                    .node = _node, \
                    .baudrate = _baudrate, \
                    .rx = _rx_pin, \
                    .tx = _tx_pin, \
                    .rxCallback = _rxCallback, \
                    },
    CAN_XLIST(can_xmacro)
#undef can_xmacro
};
/*================================================================================================*/
int ll_can_send(can_message_t *can_message)
{
    int ret = ERR_SUCCESS;
    /* Initialization of the TX message */
    IfxMultican_Message_init(&g_multican->txMsg,can_message->canID,can_message->data32[0],can_message->data32[1],can_message->dlc);

    /* Send the CAN message with the previously defined TX message content */
    if( IfxMultican_Status_notSentBusy == IfxMultican_Can_MsgObj_sendMessage(&g_multican->canSrcMsgObj, &g_multican->txMsg) )
    {
        ret = ERR_BUSY;
    }
    return ret;
}
/*================================================================================================*/
int ll_can_init(int can_ndx)
{
    int ret = ERR_SUCCESS;
    g_multican = (AppMulticanType*)pvPortMalloc(sizeof(AppMulticanType));
    /* ==========================================================================================
      * CAN module configuration and initialization:
      * ==========================================================================================
      *  - load default CAN module configuration into configuration structure
      *
      *  - initialize CAN module with the modified configuration
      * ==========================================================================================
      */
     IfxMultican_Can_initModuleConfig(&g_multican->canConfig, can_config_user[can_ndx].module);

     IfxMultican_Can_initModule(&g_multican->can, &g_multican->canConfig);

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
     IfxMultican_Can_Node_initConfig(&g_multican->canNodeConfig, &g_multican->can);

     g_multican->canNodeConfig.nodeId            = can_config_user[can_ndx].node;
     g_multican->canNodeConfig.loopBackMode      = FALSE;
     g_multican->canNodeConfig.baudrate          = can_config_user[can_ndx].baudrate;
     g_multican->canNodeConfig.txPin             = can_config_user[can_ndx].tx;
     g_multican->canNodeConfig.rxPin             = can_config_user[can_ndx].rx;

     IfxMultican_Can_Node_init(&g_multican->canSrcNode, &g_multican->canNodeConfig);
     IfxMultican_Can_Node_init(&g_multican->canDstNode, &g_multican->canNodeConfig);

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
     IfxMultican_Can_MsgObj_initConfig(&g_multican->canMsgObjConfig, &g_multican->canSrcNode);

     g_multican->canMsgObjConfig.msgObjId = TX_EXT_MESSAGE_OBJECT_ID;
     g_multican->canMsgObjConfig.messageId = 0;
     g_multican->canMsgObjConfig.frame = IfxMultican_Frame_transmit;
     g_multican->canMsgObjConfig.control.extendedFrame = TRUE;

     IfxMultican_Can_MsgObj_init(&g_multican->canSrcMsgObj, &g_multican->canMsgObjConfig);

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

     IfxMultican_Can_MsgObj_initConfig(&g_multican->canMsgObjConfig, &g_multican->canDstNode);

     g_multican->canMsgObjConfig.msgObjId = RX_EXT_MESSAGE_OBJECT_ID;
     g_multican->canMsgObjConfig.messageId = 0;
     g_multican->canMsgObjConfig.acceptanceMask = 0;
     g_multican->canMsgObjConfig.frame = IfxMultican_Frame_receive;
     g_multican->canMsgObjConfig.control.extendedFrame = TRUE;
     g_multican->canMsgObjConfig.control.matchingId = TRUE;
     g_multican->canMsgObjConfig.rxInterrupt.enabled = TRUE;
     g_multican->canMsgObjConfig.rxInterrupt.srcId = RX_INTERRUPT_SRC_ID;

     IfxMultican_Can_MsgObj_init(&g_multican->canDstMsgObj, &g_multican->canMsgObjConfig);

     IfxSrc_init(&MODULE_SRC.CAN.CAN[0].INT[RX_INTERRUPT_SRC_ID], IfxSrc_Tos_cpu0, IFX_INTPRIO_CAN_N0_RX);
     IfxSrc_enable(&MODULE_SRC.CAN.CAN[0].INT[RX_INTERRUPT_SRC_ID]);
     _install_int_handler(IFX_INTPRIO_CAN_N0_RX, can0RxISR, IFX_INTPRIO_CAN_N0_RX);

    return ret;
}

