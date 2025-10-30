#include "stm32f10x.h"     // Device header
#include "Delay.h"
#include "OLED.h"

#define KEY_PRESSED 1
#define KEY_UNPRESSED 0

#define KEY_HOLD         0x01
#define KEY_DOWN         0x02
#define KEY_UP           0x04
#define KEY_SINGLE       0x08
#define KEY_DOUBLE       0x10
#define KEY_LONG         0x20
#define KEY_REPEAT       0x40

#define KEY_TIME_DOUBLE 200
#define KEY_TIME_LONG 2000
#define KEY_TIME_REPEAT 100

#define KEY_COUNT  6
#define KEY_1        0
#define KEY_2        1
#define KEY_3        2//up
#define KEY_4        3//down
#define KEY_5        4//enter
#define KEY_6        5//back


extern short Key_Num;
char i;
short Key1_Count;
char Key1_Mode;
char Key_Flag[KEY_COUNT];
short Num1,Num2;

void Key_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	//RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_2|GPIO_Pin_4;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	//GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;
	//GPIO_InitStructure.GPIO_Pin=GPIO_Pin_0|GPIO_Pin_1;
	//GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	//GPIO_Init(GPIOB,&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_14;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOC,&GPIO_InitStructure);
}


short Key_GetNum(void)
{
	short Temp;
	if(Key_Num)
	{
		Temp=Key_Num;
		Key_Num=0;
		return Temp;
	}
	return 0;
}

/*short Key_GetState(void)
{
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4)==0)
	{
		return 1;
	}
	else if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_2)==0)
	{
		return 2;
	}
	else
		return 0;
}*/


char Key_GetState(char n)
	{
		if(n==KEY_1)
		{
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==0)
		{
			return KEY_PRESSED;
		}
		return KEY_UNPRESSED;
		}
		if(n==KEY_2)
		{
			if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)==0)
		{
			return KEY_PRESSED;
		}
		return KEY_UNPRESSED;
		}
		if(n==KEY_3)
		{
			if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4)==0)
		{
			return KEY_PRESSED;
		}
		return KEY_UNPRESSED;
		}
		if(n==KEY_4)
		{
			if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_2)==0)
		{
			return KEY_PRESSED;
		}
		return KEY_UNPRESSED;
		}
		if(n==KEY_5)
		{
			if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)==0)
		{
			return KEY_PRESSED;
		}
		return KEY_UNPRESSED;
		}
		if(n==KEY_6)
		{
			if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_14)==0)
		{
			return KEY_PRESSED;
		}
		return KEY_UNPRESSED;
		}
	}
	
	char Key_Check(char n,char Flag)
{
	
	if((Key_Flag[n]&Flag)!=0)
	{
		if(Flag!=KEY_HOLD)
		Key_Flag[n]&=~Flag;
		return 1;
	}
	return 0;
}

	
void Key_Tick(void)
	{
	static short Count;
	static short CurrentState[KEY_COUNT],PrevState[KEY_COUNT];
	static char S[KEY_COUNT];
	static short Time[KEY_COUNT];
	for(i=0;i<KEY_COUNT;i++)
	{
		if(Time>0)
		{
		Time[i]--;
		}
	}
	Count++;	
	if(Count>=20){
	Count=0;
	for(i=0;i<KEY_COUNT;i++)
	{
			PrevState[i]=CurrentState[i];
		CurrentState[i]=Key_GetState(i);
		if(CurrentState[i]==KEY_PRESSED)
		{
			Key_Flag[i]|=KEY_HOLD;
		}else{
			Key_Flag[i]&=~KEY_HOLD;
		}
		if(CurrentState[i]==KEY_PRESSED&&PrevState[i]==KEY_UNPRESSED)
		{
			Key_Flag[i]|=KEY_DOWN;
		}
		if(CurrentState[i]==KEY_UNPRESSED&&PrevState[i]==KEY_PRESSED)
			{
				Key_Flag[i]|=KEY_UP;
			}
			
		if(S[i]==0)
		{
			if(CurrentState[i]==KEY_PRESSED)
			{
				Time[i]=KEY_TIME_LONG;
				S[i]=1;
			}
		}
		else if(S[i]==1)
		{
			if(CurrentState[i]==KEY_UNPRESSED)
			{
				Time[i]=KEY_TIME_DOUBLE;
				S[i]=2;
			}else if(Time[i]==0)
			{
				Time[i]=KEY_TIME_REPEAT;
				Key_Flag[i]|=KEY_LONG;
				S[i]=4;
			}
		}
		else if(S[i]==2)
		{
			if(CurrentState[i]==KEY_PRESSED)
			{
				Key_Flag[i]|=KEY_DOUBLE;
				S[i]=3;
			}else if(Time[i]==0)
			{
				Key_Flag[i]|=KEY_SINGLE;
				S[i]=0;
			}
		}
		else if(S[i]==3)
		{
			if(CurrentState[i]==KEY_UNPRESSED)
			{
				S[i]=0;
			}
		}
		else if(S[i]==4)
		{
			if(CurrentState[i]==KEY_UNPRESSED)
			{
				S[i]=0;
			}
			else if(Time[i]==0)
			{
				Time[i]=KEY_TIME_REPEAT;
				Key_Flag[i]|=KEY_REPEAT;
				S[i]=4;
			}
	    }
		
	}	
	}
		
}

