#include "mycan.h"

void Mycan_init()
{

		CAN_FilterTypeDef CAN_FilterInitStructure = {0}; 

		CAN_FilterInitStructure.FilterBank = 0;                         
		CAN_FilterInitStructure.FilterIdHigh = 0x0000;                   
		CAN_FilterInitStructure.FilterIdLow = 0x0000;                   
		CAN_FilterInitStructure.FilterMaskIdHigh = 0x0000;               
		CAN_FilterInitStructure.FilterMaskIdLow = 0x0000;                
		CAN_FilterInitStructure.FilterScale = CAN_FILTERSCALE_32BIT;     
		CAN_FilterInitStructure.FilterMode = CAN_FILTERMODE_IDMASK;      
		CAN_FilterInitStructure.FilterFIFOAssignment = CAN_FILTER_FIFO0; 
		CAN_FilterInitStructure.FilterActivation = ENABLE;               

		
		if (HAL_CAN_ConfigFilter(&hcan, &CAN_FilterInitStructure) != HAL_OK)
		{
				Error_Handler();
		}
		
		
		HAL_CAN_Start(&hcan);
		


}


void Mycan_transmit(uint32_t id, uint8_t *data, uint8_t len)
{
	uint32_t tx_mailbox;
	CAN_TxHeaderTypeDef tx_header = {0};

	tx_header.StdId = id;                  // 标准帧 ID 
	tx_header.ExtId = 0x00;                // 拓展帧
	tx_header.IDE = CAN_ID_STD;            // 标准帧 
	tx_header.RTR = CAN_RTR_DATA;          // 数据帧 
	tx_header.DLC = len;                   // 数据长度 
	tx_header.TransmitGlobalTime = DISABLE;// 关闭时间戳 
	
	if (HAL_CAN_GetTxMailboxesFreeLevel(&hcan) > 0)
    {
        HAL_CAN_AddTxMessage(&hcan, &tx_header , data , &tx_mailbox) ;
       
    }
	
	
	
}


uint8_t MyCAN_ReceiveFlag(void)
{
    if (HAL_CAN_GetRxFifoFillLevel(&hcan, CAN_RX_FIFO0) > 0)
    {
        return 1;
    }
    return 0;
}

void Mycan_Receive (uint32_t *id, uint8_t *data, uint8_t *len)
{

		CAN_RxHeaderTypeDef rx_header = {0} ;
		uint8_t rx_buf[8] = {0} ; //用来放临时的读取结果

		if (HAL_CAN_GetRxMessage(&hcan , CAN_RX_FIFO0 , &rx_header , rx_buf) == HAL_OK)
		{

				*id = rx_header.StdId ;
				*len = rx_header.DLC ;
			
				for (uint8_t i = 0 ; i < *len ; i++)
			  {
						data[i] = rx_buf[i] ;			
				}
		}

}