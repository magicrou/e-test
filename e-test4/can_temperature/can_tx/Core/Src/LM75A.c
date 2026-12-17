#include "LM75A.h"


#define LM75A_ADDRESS  (0x48 << 1) //将七位码左移一位

void LM75A_Init()
{

		HAL_Delay(100) ;


}

void LM75A_Read(float *Temperature)
{
    uint8_t readBuffer[2] = {0};
	
	
	  int16_t data = 0 ;
   
    HAL_I2C_Master_Receive(&hi2c2 , LM75A_ADDRESS, readBuffer, 2, HAL_MAX_DELAY);

    
    data = (int16_t)((uint16_t)readBuffer[0] << 8 |(uint16_t)readBuffer[1] );
    
    data >>= 5;
	                                   
    *Temperature = (float)data * 0.125f;  
	
}       