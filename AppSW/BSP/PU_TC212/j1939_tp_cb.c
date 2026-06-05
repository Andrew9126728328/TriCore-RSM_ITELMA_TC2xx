#include "j1939_tp_cb.h"

int tp_test_cb(uint32_t pgn, uint8_t da)
{
	const uint8_t test_rs[] = "TEST STRING FOR REQUEST!!!!";

	CAN_j1939_transport_protocol_dt_transmit_request(da, pgn, test_rs, sizeof(test_rs));
}
