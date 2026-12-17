#ifndef INC_LM75A_H_
#define INC_LM75A_H_

#include "i2c.h"

void LM75A_Init() ; //初始化函数


void LM75A_Read(float *Temperature); //读取温度函数

#endif /* INC_LM75A_H_ */