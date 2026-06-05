/*
 * can_j1939_protocol.c
 *
 *  Created on: 18 апр. 2022 г.
 *      Author: 038070
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "can_j1939_protocol.h"
#include "can_j1939_transport_protocol.h"
#include "can_j1939_protocol_data.h"
#include "bsp.h"
#include "harvester.h"


static int CAN_j1939_dm1_lamp_ctrl(int,int,int);
static int CAN_j1939_dm1_dtc_add(int,int,int,int);
static int CAN_j1939_dm1_dtc_clr(int,int);
j1939_dm_t j1939_dm =
{
        .ls = 0,
        .number = 0,
        .j1939_dtc = {0},
        .lamp = CAN_j1939_dm1_lamp_ctrl,
        .dtc_add = CAN_j1939_dm1_dtc_add,
        .dtc_clr = CAN_j1939_dm1_dtc_clr,
};

/*
 * Disassemble the can message for the j1939 pgn in the j1939 protocol rules
 */
static int disassemble_j1939_id(const can_message_t *can_message);
/*
 * Assemble the can message for the j1939 pgn in the j1939 protocol rules
 */
static int request_j1939(const can_message_t *can_message);
/*
 * CAN Rx j1939 protocol parser
 * search for a can_message among pgn
 */
int CAN_j1939_protocol_process(const can_message_t *can_message)
{
    int ret = ERR_NOT_FOUND;
    switch((can_message->canID >> 16) & 0xFF)
    {
        case CAN_J1939_REQUEST:
        	ret = request_j1939(can_message);
            break;
        case CAN_J1939_ACNOWLEDG:
            break;
        case CAN_J1939_TP_BAM_RTS_CTS:
            ret = CAN_j1939_transport_protocol_ct_receive(can_message);
            break;
        case CAN_J1939_TP_DAT:
            ret = CAN_j1939_transport_protocol_dt_receive(can_message);
            break;
        default:
            ret = disassemble_j1939_id(can_message);    /* j1939 pgn parse */
            break;
    }
    return ret;
}
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/*
 * Disassemble the can message for the j1939 pgn in the j1939 protocol rules
 */
static int disassemble_j1939_id(const can_message_t *can_message)
{
    int ret = ERR_NOT_FOUND;
    uint32_t    pgn = can_message->canID & 0xFFFFFF;
    for(uint32_t i=0;i<(sizeof(j1939_rx_pgn_list)/sizeof(j1939_rx_pgn_list[0]));++i)                /* Processing the table */
    {
        if(pgn == j1939_rx_pgn_list[i].pgn)                                                         /* Looking for PGN */
        {
            uint64_t tmp64 = can_message->data64[0];
            for(int j=0;j1939_rx_pgn_list[i].j1939_spn_list[j];++j)
            {
                switch(j1939_rx_pgn_list[i].j1939_spn_list[j]->size_of_value)
                {
                    case sizeof(uint8_t):
                    {
                        uint8_t tmp = (uint8_t)(tmp64 >> j1939_rx_pgn_list[i].j1939_spn_list[j]->pos_in_pgn);                  /* Prepare data */
                        uint8_t mask = (0xff >> (8*sizeof(uint8_t)-j1939_rx_pgn_list[i].j1939_spn_list[j]->size_in_pgn));      /* And mask */
                        *((uint8_t*)j1939_rx_pgn_list[i].j1939_spn_list[j]->value) = tmp & mask;                               /* Write data to value */
                        break;
                    }
                    case sizeof(uint16_t):
                    {
                        uint16_t tmp = (uint16_t)(tmp64 >> j1939_rx_pgn_list[i].j1939_spn_list[j]->pos_in_pgn);                /* Prepare data */
                        uint16_t mask = (0xffff >> (8*sizeof(uint16_t)-j1939_rx_pgn_list[i].j1939_spn_list[j]->size_in_pgn));  /* And mask */
                        *((uint16_t*)j1939_rx_pgn_list[i].j1939_spn_list[j]->value) = tmp & mask;                              /* Write data to value */
                        break;
                    }
                    case sizeof(uint32_t):
                    {
                        uint32_t tmp = (uint32_t)(tmp64 >> j1939_rx_pgn_list[i].j1939_spn_list[j]->pos_in_pgn);                     /* Prepare data */
                        uint32_t mask = (0xffffffff >> (8*sizeof(uint32_t)-j1939_rx_pgn_list[i].j1939_spn_list[j]->size_in_pgn));   /* And mask */
                        *((uint32_t*)j1939_rx_pgn_list[i].j1939_spn_list[j]->value) = tmp & mask;                                   /* Write data to value */
                        break;
                    }
                    default:
                        break;
                }
            }
            ret = ERR_SUCCESS;
            send_signal(j1939_rx_pgn_list[i].signal);
            break;
        }
    }
    return ret;
}
/*---------------------------------------------------------------------------------------------------------------------------------------*/
/*
 * Assemble the can message for the j1939 pgn in the j1939 protocol rules
 */
int assemble_j1939_id(uint32_t pgn,can_message_t *can_message)
{
    int ret = ERR_NOT_FOUND;
    for(uint32_t i=0;i<(sizeof(j1939_tx_pgn_list)/sizeof(j1939_tx_pgn_list[0]));++i)                /* Processing the table */
    {
    	 if(pgn == j1939_tx_pgn_list[i].pgn)                                                         /* Looking for PGN */
    	 {
            can_message->canID = pgn;
            uint64_t tmp64 = 0 ;
            for(int j=0;j1939_tx_pgn_list[i].j1939_spn_list[j];++j)
            {
                switch(j1939_tx_pgn_list[i].j1939_spn_list[j]->size_of_value)
                {
                    case sizeof(uint8_t):
                    {
                        uint8_t mask = (0xff >> (8*sizeof(uint8_t)-j1939_tx_pgn_list[i].j1939_spn_list[j]->size_in_pgn));           /* And mask */
                        uint8_t tmp = *((uint8_t*)j1939_tx_pgn_list[i].j1939_spn_list[j]->value) & mask;                            /* Prepare data */
                        tmp64 |= (uint64_t)tmp << j1939_tx_pgn_list[i].j1939_spn_list[j]->pos_in_pgn;                               /* Store to PGN */
                        ret = ERR_SUCCESS;
                        break;
                    }
                    case sizeof(uint16_t):
                    {
                        uint16_t mask = (0xffff >> (8*sizeof(uint16_t)-j1939_tx_pgn_list[i].j1939_spn_list[j]->size_in_pgn));        /* And mask */
                        uint16_t tmp = *((uint16_t*)j1939_tx_pgn_list[i].j1939_spn_list[j]->value) & mask;                           /* Prepare data */
                        tmp64 |= (uint64_t)tmp << j1939_tx_pgn_list[i].j1939_spn_list[j]->pos_in_pgn;                                /* Store to PGN */
                        ret = ERR_SUCCESS;
                        break;
                    }
                    case sizeof(uint32_t):
                    {
                        uint32_t mask = (0xffffffff >> (8*sizeof(uint32_t)-j1939_tx_pgn_list[i].j1939_spn_list[j]->size_in_pgn));    /* And mask */
                        uint32_t tmp = *((uint32_t*)j1939_tx_pgn_list[i].j1939_spn_list[j]->value) & mask;                           /* Prepare data */
                        tmp64 |= (uint64_t)tmp << j1939_tx_pgn_list[i].j1939_spn_list[j]->pos_in_pgn;                                /* Store to PGN */
                        ret = ERR_SUCCESS;
                        break;
                    }
                    default:
                        break;
                }
            }
            can_message->data64[0] = (ret == ERR_SUCCESS)? tmp64 : 0;                  /* Create CAN Message */
            can_message->dlc = 8;
            can_message->ext = TRUE;
        }
    }
    return ret;
}
/*---------------------------------------------------------------------------------------------------------------------------------------*/
int request_j1939(const can_message_t *can_message)
{
	int ret = ERR_NOT_FOUND;
	uint32_t pgn = 0;
	can_message_t tx_can_message;
	if(/*rsm_my_address == ((can_message->canID >>8) & 0xFF)||*/(0xFF == ((can_message->canID >>8) & 0xFF)))    //  check address
    {
		//extract pgn
		pgn = can_message->data8[0] | (can_message->data8[1] << 8) | ((can_message->data8[2] & 0x03) << 16);
		//
		ret = assemble_j1939_id(pgn, &tx_can_message);

		if(ERR_NOT_FOUND == ret)
		{
			for(uint32_t i=0; i<(sizeof(tx_j1939_tp_list)/sizeof(tx_j1939_tp_list[0])); i++)
			{
				if((pgn == tx_j1939_tp_list[i].pgn)&&(NULL != tx_j1939_tp_list[i].tx_callback))                                                         /* Looking for PGN */
				{
					tx_j1939_tp_list[i].tx_callback(tx_j1939_tp_list[i].pgn , tx_j1939_tp_list[i].dest_address);
					ret = ERR_SUCCESS;
				}
			}
		}
		else
		{
			tx_can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_6);
			RSM_write(dd_CAN, (void*)&tx_can_message, CAN_TP_PORT);
		}
    }
	return ret;
}

/*---------------------------------------------------------------------------------------------------------------------------------------*/
static uint8_t rx_connections_counter = 0;
static uint8_t rx_buffer[1785];
static uint8_t tx_buffer[1785];
void CAN_j1939_transtopr_protocol_rx_acknowledge(rx_tp_j1939_pgn_t* pgn)
{
    can_message_t tx_cmd_buffer;

    tx_cmd_buffer.dlc = 8;
    tx_cmd_buffer.ext = TRUE;
    tx_cmd_buffer.rtr = FALSE;
    tx_cmd_buffer.canID = rsm_my_address;
    tx_cmd_buffer.canID |= pgn->source_address << 8;
    tx_cmd_buffer.canID |= CAN_J1939_CCP_DTO << 16;
    tx_cmd_buffer.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_7);\

    tx_cmd_buffer.data8[5] = (pgn->pgn & 0xFF0000) >> 16;
    tx_cmd_buffer.data8[6] = (pgn->pgn & 0x00FF00) >> 8;
    tx_cmd_buffer.data8[7] = (pgn->pgn & 0x0000FF);

    switch(pgn->state.state)
    {
        case TP_STATE_IDLE:
            break;
        case TP_STATE_RTS:  //
            tx_cmd_buffer.data8[0] = TP_CLEAR_TO_SEND;
            tx_cmd_buffer.data8[1] = 1;
            tx_cmd_buffer.data8[2] = 1;
            tx_cmd_buffer.data8[3] = 0xFF;
            tx_cmd_buffer.data8[4] = 0xFF;
            RSM_write(dd_CAN, &tx_cmd_buffer, CAN_TP_PORT);
            break;
        case TP_STATE_CTS:
            break;
        case TP_STATE_CTS_WAIT_HOLD:
            break;
        case TP_STATE_CTS_WAIT:
            break;
        case TP_STATE_EOM:
            break;
        case TP_STATE_ABORT:    //
            tx_cmd_buffer.data8[0] = TP_ABORT;
            tx_cmd_buffer.data8[1] = TP_ABORT_ALREADY;
            tx_cmd_buffer.data16[1] = 0xFFFF;
            tx_cmd_buffer.data8[4] = 0xFF;
            RSM_write(dd_CAN, &tx_cmd_buffer, CAN_TP_PORT);
            break;
        case TP_STATE_BAM:
            break;
        case TP_STATE_CONNECTED:
            break;
        case TP_STATE_B_CONNECTED:
            break;
        default:
            break;
    }
}

int CAN_j1939_transport_protocol_ct_receive(const can_message_t *can_message)
{
    int ret = ERR_NOT_FOUND;
    uint32_t tmp;
    if(rsm_my_address == ((can_message->canID >>8) & 0xFF)||(0xFF == ((can_message->canID >>8) & 0xFF)))    //  check address
    {
        tmp = can_message->data8[7] | ((can_message->data8[6] << 8)) | ((can_message->data8[5] << 16));     //unity pgn bytes

        //  for receiver mode
        for(uint32_t i = 0; i < (sizeof(rx_j1939_tp_list)/sizeof(rx_j1939_tp_list[0])); i++) // check pgn list
        {
            if(rx_j1939_tp_list[i].pgn == tmp)  //  check png
            {
                if((TP_REQUEST_TO_SEND == can_message->data8[0])||(TP_BROADCAST == can_message->data8[0]))
                {
                    if(rx_connections_counter < TP_MAX_CONNECTIONS) //  send Clear to send if connection allowed
                    {
                        rx_connections_counter++;
                        rx_j1939_tp_list[i].source_address = can_message->canID & 0xff;
                        rx_j1939_tp_list[i].state.size_of_bytes = (can_message->data8[1]<<8)|(can_message->data8[2]);
                        rx_j1939_tp_list[i].state.max_pack_cts = can_message->data8[4];
                        rx_j1939_tp_list[i].state.bytes_counter = 0;
                        rx_j1939_tp_list[i].state.pack_cts_counter = 1;
                        if(TP_REQUEST_TO_SEND == can_message->data8[0]) //send cts
                        {
                            rx_j1939_tp_list[i].state.state = TP_STATE_RTS;
                            CAN_j1939_transtopr_protocol_rx_acknowledge(&rx_j1939_tp_list[i]);
                            rx_j1939_tp_list[i].state.state = TP_STATE_CONNECTED;
                        }
                        else    // broadcast message
                        {
                            rx_j1939_tp_list[i].state.state = TP_STATE_BAM;
                        }
                        ret = ERR_SUCCESS;
                    }
                    else
                    {
                        if(TP_REQUEST_TO_SEND == can_message->data8[0]) //  send Abort, if not broadcast
                        {
                            rx_j1939_tp_list[i].state.state = TP_STATE_ABORT;
                            CAN_j1939_transtopr_protocol_rx_acknowledge(&rx_j1939_tp_list[i]);
                            rx_j1939_tp_list[i].state.state = TP_STATE_IDLE;
                        }
                        ret = ERR_BUSY;
                    }
                }
            }
        }
        // for transmit mode
        for(uint32_t i = 0; i < (sizeof(tx_j1939_tp_list)/sizeof(tx_j1939_tp_list[0])); i++)
        {
            if(tx_j1939_tp_list[i].pgn == (can_message->data32[1] & 0x00FFFFFF))    //  check png
            {
                switch(can_message->data8[0]){
                    case TP_CLEAR_TO_SEND:
                        switch(tx_j1939_tp_list[i].state.state){
                            case TP_STATE_RTS://wait clear to send for connection chanel
                            case TP_STATE_CTS_WAIT_HOLD:
                            case TP_STATE_CTS_WAIT:
                                if(0 == can_message->data8[1])
                                {//connection extension
                                    tx_j1939_tp_list[i].state.state = TP_STATE_CTS_WAIT;
                                }
                                else
                                {//configure for transaction
                                    tx_j1939_tp_list[i].state.max_pack_cts = can_message->data8[1];
                                    tx_j1939_tp_list[i].state.pack_cts_counter = 0;
                                    tx_j1939_tp_list[i].state.bytes_counter = (can_message->data8[2]-1)*7;
                                    tx_j1939_tp_list[i].state.state = TP_STATE_CONNECTED;
                                }
                                ret = ERR_SUCCESS;
                                break;
//                          case TP_STATE_ABORT://Abort connection
//                              tx_j1939_tp_list[i].state.state = TP_STATE_IDLE;
//                              ret = ERR_SUCCESS;
//                              break;
                            default:
                                break;
                        }
                        break;
                    case TP_END_OF_MESSAGE: //  end of connection
                        tx_j1939_tp_list[i].state.state = TP_STATE_IDLE;
                        ret = ERR_SUCCESS;
                        break;
                    case TP_ABORT:      //
                        tx_j1939_tp_list[i].state.state = TP_STATE_IDLE;
                        ret = ERR_SUCCESS;
                        break;
                    default:
                        ret = ERR_REQUEST;
                        break;
                }
            }
        }
    }
    return ret;
}
int CAN_j1939_transport_protocol_dt_receive(const can_message_t *can_message)
{
    int ret = ERR_NOT_FOUND;
    uint8_t byte_for_copy_counter = 0;
    for(uint32_t i = 0; i < (sizeof(rx_j1939_tp_list)/sizeof(rx_j1939_tp_list[0])); i++)
    {
        if(rx_j1939_tp_list[i].source_address == (can_message->canID & 0xFF))   // check source address
            {
                if( (rx_j1939_tp_list[i].state.bytes_counter != rx_j1939_tp_list[i].state.size_of_bytes) && \
                    (TP_STATE_IDLE != rx_j1939_tp_list[i].state.state)  )   //  check state
                {
                    if(can_message->data8[0] == ((rx_j1939_tp_list[i].state.bytes_counter / 7)+1))  //  check error
                    {
                        //copy data
                        for(uint16_t j = rx_j1939_tp_list[i].state.bytes_counter; j < (rx_j1939_tp_list[i].state.bytes_counter+7); j++)
                        {
                            if(j < rx_j1939_tp_list[i].state.size_of_bytes)
                            {
                                byte_for_copy_counter ++;
                                rx_buffer[j] = can_message->data8[byte_for_copy_counter];
                            }
                        }
                        //change state
                        rx_j1939_tp_list[i].state.bytes_counter += byte_for_copy_counter;
                        if(rx_j1939_tp_list[i].state.bytes_counter >= rx_j1939_tp_list[i].state.size_of_bytes)// receive complete
                        {
                            //callback
                            //if not bam -> eom
                            if(TP_STATE_BAM != rx_j1939_tp_list[i].state.state)
                            {
                                rx_j1939_tp_list[i].state.state = TP_STATE_EOM;
                                CAN_j1939_transtopr_protocol_rx_acknowledge(&rx_j1939_tp_list[i]);
                            }
                            rx_j1939_tp_list[i].state.state = TP_STATE_IDLE;
                        }
                        else    //receive continue
                        {
                            //if not bam -> eom
                            if(TP_STATE_BAM != rx_j1939_tp_list[i].state.state)
                            {
                                rx_j1939_tp_list[i].state.state = TP_STATE_CTS_WAIT_HOLD;
                                CAN_j1939_transtopr_protocol_rx_acknowledge(&rx_j1939_tp_list[i]);
                                rx_j1939_tp_list[i].state.state = TP_STATE_CTS;
                                CAN_j1939_transtopr_protocol_rx_acknowledge(&rx_j1939_tp_list[i]);
                            }
                        }
                    }
                    else
                    {   // error detected
                        //send clear to send for repeat
                    }
                }
            }
    }
    return ret;
}

/**********************************************************************************************************/
#define TRANSPORT_PROTOCOL_QUEUE_LENGTH  4
QueueHandle_t xTransportProtocolQ;

int CAN_j1939_transport_protocol_dt_transmit_request(uint8_t dest_address, uint32_t pgn, uint8_t* data, uint16_t data_length)//ok
{
    int ret = ERR_NOT_FOUND;
    static tp_queue_data tmp_data;
    for(uint32_t i = 0; i< (sizeof(tx_j1939_tp_list)/sizeof(tx_j1939_tp_list[0]));i++)
    {
        if(tx_j1939_tp_list[i].pgn == pgn)
        {
        	if(TP_STATE_IDLE != tx_j1939_tp_list[i].state.state)
        	{
        		ret = ERR_BUSY;
        	}
        	else
        	{
        		tmp_data.dest_address = dest_address;
        		tmp_data.pgn = pgn;
        		tmp_data.data_length = data_length;
        		memcpy(tmp_data.data, data, data_length);
        		if(NULL != xTransportProtocolQ)
        		{
        			xQueueSend( xTransportProtocolQ, &tmp_data, 0 );
        		}
        		ret = ERR_SUCCESS;
        		return ret;
        	}
        }
    }
    return ret;
}

void vTransportProtocolTask(void *pvParameters)
{
	tp_queue_data data;
	uint8_t tmp_pkg;
	can_message_t can_message;
	uint8_t tx_message_comlite = 0;

	can_message.dlc = 8;
	can_message.ext = TRUE;
	can_message.rtr = FALSE;
	//set self address
	can_message.canID = rsm_my_address;
	//set format pdu
	can_message.canID |= CAN_J1939_TP_DAT << 16;
	can_message.canID |= SET_CAN_J1939_PRIO(CAN_J1939_PRIO_7);

	xTransportProtocolQ = xQueueCreate(TRANSPORT_PROTOCOL_QUEUE_LENGTH, sizeof(tp_queue_data));
	if(NULL != xTransportProtocolQ)
	{
		while(1)
		{
			if(xQueueReceive( xTransportProtocolQ, &data, 10) == pdTRUE)         /* data Received */
			{
				for(uint32_t i = 0; i< (sizeof(tx_j1939_tp_list)/sizeof(tx_j1939_tp_list[0]));i++)
				{
					if(tx_j1939_tp_list[i].pgn == data.pgn)
					{
//*******************
						tx_j1939_tp_list[i].dest_address =  data.dest_address;
						tx_j1939_tp_list[i].state.pack_cts_counter = 0;
						tx_j1939_tp_list[i].state.bytes_counter = 0;
						tx_j1939_tp_list[i].state.size_of_bytes = data.data_length;
						memcpy(tx_buffer, data.data, data.data_length);
						if(0xFF == data.dest_address)//broadcast announce message
						{
							tx_j1939_tp_list[i].state.state = TP_STATE_BAM;
						}
						else    //    request to send
						{
							tx_j1939_tp_list[i].state.state = TP_STATE_RTS;
						}
//pgn transmit action
						tx_message_comlite = 0;
						can_message.canID |= tx_j1939_tp_list[i].dest_address << 8;
						do{
							switch (tx_j1939_tp_list[i].state.state)
							{
								case TP_STATE_IDLE:
									break;
								case TP_STATE_CTS:
									break;
								case TP_STATE_EOM:
									tx_j1939_tp_list[i].state.state = TP_STATE_IDLE;
									break;
								case TP_STATE_ABORT:
									//reset list item
									break;
								case TP_STATE_B_CONNECTED:
									if(tx_j1939_tp_list[i].state.bytes_counter < tx_j1939_tp_list[i].state.size_of_bytes)
									{   //  transmit new pkg
										tmp_pkg = (tx_j1939_tp_list[i].state.bytes_counter/7)+1;
										can_message.data8[0] = tmp_pkg;
										//copy data
										for(uint8_t j = 1; j < 8; j++)
										{
											if(tx_j1939_tp_list[i].state.bytes_counter < tx_j1939_tp_list[i].state.size_of_bytes)
											{
												can_message.data8[j] = tx_buffer[tx_j1939_tp_list[i].state.bytes_counter];
												tx_j1939_tp_list[i].state.bytes_counter++;
											}
											else
											{
												can_message.data8[j] = 0xFF;
											}
										}
										RSM_write(dd_CAN, &can_message, CAN_TP_PORT);
									}
									else
									{   //  terminate broadcast msg
										tx_j1939_tp_list[i].state.state = TP_STATE_IDLE;
										tx_message_comlite = 1;
										vTaskDelay(10);
									}
									break;
								case TP_STATE_BAM:
									can_message.data8[0] = TP_BROADCAST;
									can_message.data8[1] = tx_j1939_tp_list[i].state.size_of_bytes & 0x00FF;
									can_message.data8[2] = (tx_j1939_tp_list[i].state.size_of_bytes & 0xFF00) >> 8;
									can_message.data8[3] = tx_j1939_tp_list[i].state.size_of_bytes / 7;
									if(0 != tx_j1939_tp_list[i].state.size_of_bytes % 7)
									{
										can_message.data8[3]++;
									}
									can_message.data8[4] = 0xFF;
									can_message.data8[5] = (tx_j1939_tp_list[i].pgn & 0x0000FF);
									can_message.data8[6] = (tx_j1939_tp_list[i].pgn & 0x00FF00) >> 8;
									can_message.data8[7] = (tx_j1939_tp_list[i].pgn & 0xFF0000) >> 16;
									RSM_write(dd_CAN, &can_message, CAN_TP_PORT);
									tx_j1939_tp_list[i].state.state = TP_STATE_B_CONNECTED;
									break;
								case TP_STATE_CONNECTED:    // FIXME
									if(tx_j1939_tp_list[i].state.bytes_counter < tx_j1939_tp_list[i].state.size_of_bytes)
									{
										//  transmit new pkg
										for(uint8_t pkg_cts = 0; pkg_cts < tx_j1939_tp_list[i].state.max_pack_cts; pkg_cts++)
										{
											tmp_pkg = (tx_j1939_tp_list[i].state.bytes_counter/7)+1;
											can_message.data8[0] = tmp_pkg;
											for(uint8_t j = 1; j < 8; j++)
											{
												if(tx_j1939_tp_list[i].state.bytes_counter < tx_j1939_tp_list[i].state.size_of_bytes)
												{
													can_message.data8[j] = tx_buffer[tx_j1939_tp_list[i].state.bytes_counter];
													tx_j1939_tp_list[i].state.bytes_counter++;
												}
												else
												{
													can_message.data8[j] = 0xFF;
												}
											}
											RSM_write(dd_CAN, &can_message, CAN_TP_PORT);
										}
										tx_j1939_tp_list[i].state.state = TP_STATE_CTS_WAIT;
									}
									else
									{   //  terminate msg
										tx_j1939_tp_list[i].state.state = TP_STATE_EOM;
										vTaskDelay(10);
									}
									break;
								case TP_STATE_RTS:
				//              	can_message.data8[0] = TP_REQUEST_TO_SEND;
				//		            can_message.data8[4] = 2;
									break;
								default:
									break;
							}
							if(0 == tx_message_comlite)vTaskDelay(10);
						}while(!tx_message_comlite);
					}
				}
			}
		}
	}
	else
	{
		vTaskSuspend( NULL); /* This task is no longer needed */
	}
}

/*---------------------------------------------------------------------------------------------------------------------------------------*/
static int CAN_j1939_dm1_lamp_ctrl(int _lamp,int _onoff,int _flash)
{
    int ret = ERR_FAIL;
    j1939_dm.ls &= ~(0x0303<<_lamp);
    j1939_dm.ls |= _onoff <<_lamp;
    j1939_dm.ls |= _flash<<(_lamp+8);
    ret = ERR_SUCCESS;
    return ret;
}
static int CAN_j1939_dm1_dtc_add(int _spn,int _fmi,int _cm,int _oc)
{
    int ret = ERR_NOT_FOUND;
    if(j1939_dm.number >= (J1939_DTC_NUMB_MAX-1))
    {
        ret = ERR_END_OF_MEMORY;
    }
    else
    {
        j1939_dm.j1939_dtc[j1939_dm.number] = (uint16_t)_spn;
        j1939_dm.j1939_dtc[j1939_dm.number] |= ((_fmi & 0x1F) << 16);
        j1939_dm.j1939_dtc[j1939_dm.number] |= ((_spn >> 16) & 0x07) << 21;
        j1939_dm.j1939_dtc[j1939_dm.number] |= ((_cm & 1) << 31);
        j1939_dm.j1939_dtc[j1939_dm.number] |= ((_oc & 0x7F) << 24);
        ++j1939_dm.number;
        ret = ERR_SUCCESS;
    }
    return ret;
}
static int CAN_j1939_dm1_dtc_clr(int _spn,int _fmi)
{
    int ret = ERR_NOT_FOUND;
    uint32      j1939_dtc[J1939_DTC_NUMB_MAX] = {0};
    int j=0;
    for(int i=0;i<j1939_dm.number;++i)
    {
        if(((j1939_dm.j1939_dtc[i] && 0xFFFF) != (uint32_t)_spn) || (((j1939_dm.j1939_dtc[i]>>16) && 0x1F) != (uint32_t)_fmi))
        {
            j1939_dtc[j++] = j1939_dm.j1939_dtc[i];
        }
        j1939_dm.j1939_dtc[i] = 0;
    }
    j1939_dm.number = j;
    for(int i=0;i<j1939_dm.number;++i)
    {
        j1939_dm.j1939_dtc[i] = j1939_dtc[i];
    }
    return ret;
}
