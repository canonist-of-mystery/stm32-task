#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"

short Num;
int main(void)
{
	OLED_Init();
	Timer_Init();
	
	

	OLED_ShowString(1,1,"Num:");
	OLED_ShowString(1,1,"CNT:");

	
                                          
	while(1)
	{
		OLED_ShowNum(1,5,Num,5);
		OLED_ShowNum(2,5,TIM_GetCounter(TIM2),5);
	}
	
}
void TIM2_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET) // Check if update interrupt flag is set
    {
		Num++;
        TIM_ClearITPendingBit(TIM2,TIM_IT_Update); // Clear interrupt flag
        // Your code here, e.g., toggle an LED or increment a counter
    }
}
