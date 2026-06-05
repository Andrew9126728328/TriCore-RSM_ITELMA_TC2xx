#ifndef CCP_H
#define CCP_H

//**************************************************************************************************
// Project Includes
//**************************************************************************************************

#include "stdint.h"
#include "stdbool.h"

#include "CCP_cfg.h"  // Get configuration of CCP
#include "can_protocol_detect.h"

//**************************************************************************************************
// Declarations of global (public) variables
//**************************************************************************************************

extern volatile uint8 osCCPENABLE;
extern uint8 osCOPYWPTORP;

extern const unsigned ID_CRO;           // CRO (Command Receive Object) receive message
extern const unsigned ID_CRM;             //CRM (Command Return Message) transmit message
extern const unsigned ID_EVT;
extern const unsigned ID_ISO_IN;           // CRO (Command Receive Object) receive message
extern const unsigned ID_ISO_OUT;           // CRO (Command Receive Object) receive message
//**************************************************************************************************
// Prototypes of global (public) functions
//**************************************************************************************************

extern void _InitCCPMonitor(void);

uint8_t vCCPCmdProcessor(const can_message_t *can_message);
void _DAQprocessor(void);

void CCP_vSaveCalibrationData(const bool forceSave);

#endif // #ifndef CCP_MONITOR_H

//****************************************** end of file *******************************************
