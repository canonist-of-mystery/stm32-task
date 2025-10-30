#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Servo.h"
#include "Key.h"
 
unit8_t KeyNum;
float Angle;

int main(void)
{
	OLED_Init();
	Servo_Init();//初始化
	Key_Init();
	OLED_Init();

	OLED_ShowString(1,1,"Angle:");

	while(1)
	{
		KeyNum=Key_GetNum();
		if(KeyNum==1)
		{
			Angle += 30;
			if(Angle>180)//到180变回0
			{
				Angle=0;
			}
		}
		Servo_SetAngle(Angle);//输入角度即可
		OLED_ShowNum(1,7,Angle,3);//OLED屏幕显示
	}
}
