#include "W25Q64.h"
#include "spi.h" 

static uint8_t WriteEnable_cmd[] = {0x06} ;
static uint8_t Erase_cmd[] = {0x20} ;
static uint8_t Write_cmd[] = {0x02} ;
static uint8_t Read_cmd[] = {0x03} ;

static uint8_t address0[] = {0x00 , 0x00 , 0x00} ;
 
void WQ_WriteEnable()
{
	
		HAL_GPIO_WritePin(GPIOA  , GPIO_PIN_4 , GPIO_PIN_RESET) ;
		
		HAL_SPI_Transmit (&hspi1 , WriteEnable_cmd , 1 , HAL_MAX_DELAY) ;

		HAL_GPIO_WritePin(GPIOA  , GPIO_PIN_4 , GPIO_PIN_SET) ;
	
}

void WQ_Erase() // 只删除第一扇区
{
	
		
		WQ_WriteEnable(); 
	
	
		HAL_GPIO_WritePin(GPIOA  , GPIO_PIN_4 , GPIO_PIN_RESET) ;
		
		HAL_SPI_Transmit (&hspi1 , Erase_cmd , 1 , HAL_MAX_DELAY) ;
		HAL_SPI_Transmit (&hspi1 , address0 , 3 , HAL_MAX_DELAY) ;

		HAL_GPIO_WritePin(GPIOA  , GPIO_PIN_4 , GPIO_PIN_SET) ;
	
	
		HAL_Delay(200) ;
	
}

void WQ_Write(uint8_t *data, uint16_t len)
{
		
		WQ_WriteEnable(); 
		
	
		HAL_GPIO_WritePin(GPIOA  , GPIO_PIN_4 , GPIO_PIN_RESET) ;
		
	
	
		HAL_SPI_Transmit (&hspi1 , Write_cmd , 1 , HAL_MAX_DELAY) ;
		HAL_SPI_Transmit (&hspi1 , address0 , 3 , HAL_MAX_DELAY) ;
	
	
		HAL_SPI_Transmit (&hspi1 , data , len , HAL_MAX_DELAY) ;
	
		
		
		HAL_GPIO_WritePin(GPIOA  , GPIO_PIN_4 , GPIO_PIN_SET) ;
	
	
		HAL_Delay(20) ;
}


void WQ_Read( uint8_t *data , uint16_t len )
{

		HAL_GPIO_WritePin(GPIOA  , GPIO_PIN_4 , GPIO_PIN_RESET) ;
		
	
	
		HAL_SPI_Transmit (&hspi1 , Read_cmd , 1 , HAL_MAX_DELAY) ;
		HAL_SPI_Transmit (&hspi1 , address0 , 3 , HAL_MAX_DELAY) ;
	
	
		HAL_SPI_Receive(&hspi1, data , len , HAL_MAX_DELAY);
	
		
		
		HAL_GPIO_WritePin(GPIOA  , GPIO_PIN_4 , GPIO_PIN_SET) ;



}