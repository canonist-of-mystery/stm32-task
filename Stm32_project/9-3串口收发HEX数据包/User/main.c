#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"

uint8_t RxData;  
int main(void)
{
	OLED_Init();
	OLED_ShowString(1,1,"RxData:");

	Serial_Init();
	
	while(1)
	{
		// if (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) ==SET) // 检测是否接收到数据
		// {
		// 	RxData = USART_ReceiveData(USART1); // 读取接收到的数据
		// 	OLED_ShowHexNum(1, 1, RxData, 2); // 在OLED上显示接收到的数据
		// }
		if (Serial_GetRxFlag()==1) // 检测是否接收到数据
		{
			RxData = Serial_GetRxData(); // 读取接收到的数据
			Serial_SendByte(RxData); // 回发接收到的数据
			OLED_ShowHexNum(1, 8, RxData, 2); // 在OLED上显示接收到的数据
		}
	}
	
}
