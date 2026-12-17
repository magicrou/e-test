#ifndef __W25Q64_H
#define __W25Q64_H


#include "main.h"



void WQ_WriteEnable() ; //写使能

void WQ_Erase() ; //擦除

void WQ_Write(uint8_t *data, uint16_t len) ; //写入

void WQ_Read(uint8_t *data , uint16_t len) ; // 读取

#endif