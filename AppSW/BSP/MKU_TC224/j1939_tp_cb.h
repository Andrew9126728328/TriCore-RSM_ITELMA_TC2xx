#ifndef _J1939_TP_CB_H_
#define  _J1939_TP_CB_H_

#include "can_j1939_transport_protocol.h"

int tp_test_cb(uint32_t pgn, uint8_t da);
int tp_J1939_SW_ID_X_cb(uint32_t pgn, uint8_t da);

#endif
