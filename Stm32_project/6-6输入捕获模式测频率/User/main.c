#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "PWM.h"
#include "IC.h"


int main(void)
{
	OLED_Init();
	PWM_Init();
	IC_Init();

	OLED_ShowString(0,0,"Freq:00000Hz");

	PWM_SetPrescaler(720-1); // Set frequency
	PWM_SetCompare1(50);     // Set duty cycle to 50%

	while(1)
	{
		OLED_ShowNum(1,6,IC_GetFreq(),5);
	}
}
