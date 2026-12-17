#ifndef __MYCAN_H
#define __MYCAN_H

#include "main.h"
#include "can.h"


void Mycan_transmit(uint32_t id, uint8_t *data, uint8_t len);
void Mycan_init(void);
void Mycan_Receive (uint32_t *id, uint8_t *data, uint8_t *len) ;
uint8_t MyCAN_ReceiveFlag(void) ;

#endif
