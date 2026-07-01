/*
 * bridge.h
 *
 *  Created on: Jun 30, 2026
 *      Author: e.maksimov
 */

#ifndef APP_APP_H_
#define APP_APP_H_

#include "main.h"
#include "usbd_cdc_if.h"
#include "comio.h"

void app();
void USB_Receive_IT(uint8_t *buff, uint32_t *len);

bool ExecuteMessage(uint8_t* data, maxssau::COMIO_COMMAND command);
bool Transmit_Function(uint8_t* data, unsigned int length);

#endif /* APP_APP_H_ */
