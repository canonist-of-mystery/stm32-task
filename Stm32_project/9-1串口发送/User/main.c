#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"

short KeyNum;  
int main(void)
{
	OLED_Init();
	Serial_Init();
	Serial_SendByte(0x41);

	/*使每个串口都能打印*/
	char String[100];
	sprintf(String,"Hello World! %d",123);
	Serial_SendString(String);

	while(1)
	{
		
	}
	
}
