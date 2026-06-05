//------------------------------------------------------------------------------
// Harvester ACROS-585
// Functions of link between application and low layers
//------------------------------------------------------------------------------
#ifndef TCU_GST_MIDDLEWARE_H
#define TCU_GST_MIDDLEWARE_H
//------------------------------------------------------------------------------
#include <stdint.h>
//------------------------------------------------------------------------------
#include "GST.h"
//------------------------------------------------------------------------------
// InData function - prepare data for next STEP in application layer
void InData(void);
// Generate Errors to J1939
void ErrorsGenerate(void);
// OutDebugData function - prepare data after STEP for DEBUG information
void OutDebugData(void);
// OutData function - prepare data after STEP in application layer
void OutData(void);
// send can mess
//int MiddleWareCANSend(const can_message_t *can_message);
//------------------------------------------------------------------------------
#else
//------------------------------------------------------------------------------
extern void MiddleWareInital(void);
extern void InData(void);
extern void OutDebugData(void);
extern void OutData(void);
extern int MiddleWareCANSend(const can_message_t *can_message);
//------------------------------------------------------------------------------
#endif
//------------------------------------------------------------------------------
