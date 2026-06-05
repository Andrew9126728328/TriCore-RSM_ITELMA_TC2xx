#include "j1939_tp_cb.h"

extern uint8_t *J1939_SW_ID_X_str;
extern const uint32_t J1939_SW_ID_X_str_size;

int tp_test_cb(uint32_t pgn, uint8_t da)
{
	const uint8_t test_rs[] = "TEST STRING FOR REQUEST!!!!";

	return CAN_j1939_transport_protocol_dt_transmit_request(da, pgn, (uint8_t*)test_rs, sizeof(test_rs));
}

int tp_J1939_SW_ID_X_cb(uint32_t pgn, uint8_t da)
{
    return CAN_j1939_transport_protocol_dt_transmit_request(da, pgn, J1939_SW_ID_X_str, J1939_SW_ID_X_str_size);
}
