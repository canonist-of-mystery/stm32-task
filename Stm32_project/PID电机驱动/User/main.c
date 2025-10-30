#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "LED.h"
#include "Timer.h"
#include "Key.h"

/*OLED测试*/
// int main(void)
// {
// 	OLED_Init();
	
// 	OLED_ShowString(0,0,"Hello 世界。",OLED_8X16);
// 	OLED_ShowFloatNum(0,16,12.345,2,3,OLED_8X16);
// 	OLED_Printf(0,32,OLED_8X16,"Num=%d",666);

// 	OLED_Update();
	
	
// 	while(1)
// 	{
		
// 	}
	
// }

/*LED测试*/
// int main(void)
// {
// 	LED_Init();
	
// 	while(1)
// 	{
// 		LED_ON();
// 		Delay_ms(500);
// 		LED_OFF();
// 		Delay_ms(500);
// 		LED_Turn();
// 		Delay_ms(500);
// 		LED_Turn();
// 		Delay_ms(500);
// 	}
	
// }

/*定时中断和非阻塞式按键测试*/
short i;
short j;
char KeyNum;
int main(void)	
{
	Key_Init();
	OLED_Init();

	Timer_Init();
	
	while(1)
	{
		KeyNum = Key_GetNum();
		if (KeyNum==1)
		{
			j++;
		}
		if (KeyNum==2)
		{
			j--;
		}
		if (KeyNum==3)
		{
			j+=10;
		}
		if (KeyNum==4)
		{
			j-=10;
		}
		OLED_Printf(0,0,OLED_8X16,"i:%05d",i);
		OLED_Printf(0,16,OLED_8X16,"j:%05d",j);

		OLED_Update();
	}
	
}

void TIM1_UP_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		i++;

		Key_Tick();//按键扫描函数，检测按键状态

		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}