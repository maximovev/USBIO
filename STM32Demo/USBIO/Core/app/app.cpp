/*
 * app.cpp
 *
 *  Created on: Jun 30, 2026
 *      Author: e.maksimov
 */

#include "app.h"


maxssau::COMIO com_bridge;

void init_app()
{
	com_bridge.ExecuteMessage=&ExecuteMessage;
	com_bridge.Transmit_Function=&Transmit_Function;
}

void app()
{
	while(1);
}

void USB_Receive_IT(uint8_t *buff, uint32_t *len)
{
	com_bridge.ParsePack(buff, *len);
}

bool ExecuteMessage(uint8_t* data, maxssau::COMIO_COMMAND command)
{
	return false;
}
bool Transmit_Function(uint8_t* data, unsigned int length)
{
	return false;
}
