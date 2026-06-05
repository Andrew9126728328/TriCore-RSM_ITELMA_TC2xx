#ifndef CCP_CFG_H
#define CCP_CFG_H

#include "applicationconfig.h"

//**************************************************************************************************
// Definitions of global (public) constants
//**************************************************************************************************

// User can enable/disable CCP on initialization
#define CCP_ON_INIT_ENABLED  (ON)


// User can choose type of CCP Master device from the following:
// 0 - CCP Master is INCA v5.3 through ETAS PCMCIA (default)
// 1 - CCP Master is INCA v5.4 through ETAS PCMCIA
// 2 - CCP Master is INCA through ELCAR USB
#define CCP_FOR_MASTER  (2)

// User can specify the Identifier of CCP Slave device:
#define CCP_SLAVE_DEV_ID  PROJ_NAME

#if appConfBOARD == BRD_MKU_TC224

#define CAN_CCP CAN_1

// User can specify Message Object (MO) numbers used by CCP
#define CCP_CRO_MO_NUM    (0U)  // MO is used for CRO, receive
#define CCP_CRM_MO_NUM    (8U)  // MO is used for CRM, transmit
#define CCP_EVM_MO_NUM    (9U)  // MO is used for Event Message, transmit
#define CCP_DAQ_0_MO_NUM  (10U) // MO is used for DAQ list 0, transmit
#define CCP_DAQ_1_MO_NUM  (11U) // MO is used for DAQ list 1, transmit
#define CCP_DAQ_2_MO_NUM  (12U) // MO is used for DAQ list 2, transmit
#define CCP_DAQ_3_MO_NUM  (13U) // MO is used for DAQ list 3, transmit
#define CCP_EMU_4_MO_NUM  (14U) // MO is used for DAQ list 4 (emulation), transmit

// User can specify address ranges for debugging via CCP
#define CCP_DBGMEM1_LOW_LIM  (0x80000000) // Lower limit of available memory1 for debugging
#define CCP_DBGMEM1_UPP_LIM  (0x800fffff) // Upper limit of available memory1 for debugging

#define CCP_DBGMEM2_LOW_LIM  (0xaf000000) // Lower limit of available memory2 for debugging
#define CCP_DBGMEM2_UPP_LIM  (0xaf017fff) // Upper limit of available memory2 for debugging

#define CCP_DBGMEM3_LOW_LIM  (0xc0000000) // Lower limit of available memory3 for debugging
#define CCP_DBGMEM3_UPP_LIM  (0xc0001fff) // Upper limit of available memory3 for debugging

#define CCP_DBGMEM4_LOW_LIM  (0xd0000000) // Lower limit of available memory3 for debugging
#define CCP_DBGMEM4_UPP_LIM  (0xd0015fff) // Upper limit of available memory3 for debuggin

#elif appConfBOARD == BRD_PU_TC212

#define CAN_CCP CAN_0

// User can specify Message Object (MO) numbers used by CCP
#define CCP_CRO_MO_NUM    (0U)  // MO is used for CRO, receive
#define CCP_CRM_MO_NUM    (8U)  // MO is used for CRM, transmit
#define CCP_EVM_MO_NUM    (9U)  // MO is used for Event Message, transmit
#define CCP_DAQ_0_MO_NUM  (10U) // MO is used for DAQ list 0, transmit
#define CCP_DAQ_1_MO_NUM  (11U) // MO is used for DAQ list 1, transmit
#define CCP_DAQ_2_MO_NUM  (12U) // MO is used for DAQ list 2, transmit
#define CCP_DAQ_3_MO_NUM  (13U) // MO is used for DAQ list 3, transmit
#define CCP_EMU_4_MO_NUM  (14U) // MO is used for DAQ list 4 (emulation), transmit

// User can specify address ranges for debugging via CCP
#define CCP_DBGMEM1_LOW_LIM  (0x80000000) // Lower limit of available memory1 for debugging
#define CCP_DBGMEM1_UPP_LIM  (0x800fffff) // Upper limit of available memory1 for debugging

#define CCP_DBGMEM2_LOW_LIM  (0xaf000000) // Lower limit of available memory2 for debugging
#define CCP_DBGMEM2_UPP_LIM  (0xaf017fff) // Upper limit of available memory2 for debugging

#define CCP_DBGMEM3_LOW_LIM  (0xc0000000) // Lower limit of available memory3 for debugging
#define CCP_DBGMEM3_UPP_LIM  (0xc0001fff) // Upper limit of available memory3 for debugging

#define CCP_DBGMEM4_LOW_LIM  (0xd0000000) // Lower limit of available memory3 for debugging
#define CCP_DBGMEM4_UPP_LIM  (0xd0015fff) // Upper limit of available memory3 for debuggin

#elif appConfBOARD == BRD_TCU_TC224

#define CAN_CCP CAN_1

// User can specify Message Object (MO) numbers used by CCP
#define CCP_CRO_MO_NUM    (0U)  // MO is used for CRO, receive
#define CCP_CRM_MO_NUM    (8U)  // MO is used for CRM, transmit
#define CCP_EVM_MO_NUM    (9U)  // MO is used for Event Message, transmit
#define CCP_DAQ_0_MO_NUM  (10U) // MO is used for DAQ list 0, transmit
#define CCP_DAQ_1_MO_NUM  (11U) // MO is used for DAQ list 1, transmit
#define CCP_DAQ_2_MO_NUM  (12U) // MO is used for DAQ list 2, transmit
#define CCP_DAQ_3_MO_NUM  (13U) // MO is used for DAQ list 3, transmit
#define CCP_EMU_4_MO_NUM  (14U) // MO is used for DAQ list 4 (emulation), transmit

// User can specify address ranges for debugging via CCP
#define CCP_DBGMEM1_LOW_LIM  (0x80000000) // Lower limit of available memory1 for debugging
#define CCP_DBGMEM1_UPP_LIM  (0x800fffff) // Upper limit of available memory1 for debugging

#define CCP_DBGMEM2_LOW_LIM  (0xaf000000) // Lower limit of available memory2 for debugging
#define CCP_DBGMEM2_UPP_LIM  (0xaf017fff) // Upper limit of available memory2 for debugging

#define CCP_DBGMEM3_LOW_LIM  (0xc0000000) // Lower limit of available memory3 for debugging
#define CCP_DBGMEM3_UPP_LIM  (0xc0001fff) // Upper limit of available memory3 for debugging

#define CCP_DBGMEM4_LOW_LIM  (0xd0000000) // Lower limit of available memory3 for debugging
#define CCP_DBGMEM4_UPP_LIM  (0xd0015fff) // Upper limit of available memory3 for debuggin

#endif

// Null pointer
#define P_NULL          ((void*)(0))
#ifndef NULL_PTR
#define NULL_PTR        (0)
#endif

#endif // #ifndef CCP_CFG_H

//****************************************** end of file *******************************************
