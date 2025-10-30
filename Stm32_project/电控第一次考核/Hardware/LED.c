#include "stm32f10x.h"
//初始化LED
short LED_Count;
void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	
	GPIO_SetBits(GPIOB,GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15);
}

void LED1_ON(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_12);
}

void LED1_OFF(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_12);
}

void LED1_Turn(void)
{
	if(GPIO_ReadOutputDataBit(GPIOB,GPIO_Pin_12)==0)
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_12);
	}
	else
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_12);
	}
}

void LED2_ON(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_13);
}

void LED2_OFF(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_13);
}

void LED2_Turn(void)
{
	if(GPIO_ReadOutputDataBit(GPIOB,GPIO_Pin_13)==0)
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_13);
	}
	else
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_13);
	}
}

void LED3_ON(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_14);
}

void LED3_OFF(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_14);
}

void LED3_Turn(void)
{
	if(GPIO_ReadOutputDataBit(GPIOB,GPIO_Pin_14)==0)
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_14);
	}
	else
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_14);
	}
}


void LED4_ON(void)
{
	GPIO_ResetBits(GPIOB,GPIO_Pin_15);
}

void LED4_OFF(void)
{
	GPIO_SetBits(GPIOB,GPIO_Pin_15);
}

void LED4_Turn(void)
{
	if(GPIO_ReadOutputDataBit(GPIOB,GPIO_Pin_15)==0)
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_15);
	}
	else
	{
		GPIO_ResetBits(GPIOB,GPIO_Pin_15);
	}
}

void LED_Tick_500(void)
{
	LED_Count++;
	if(LED_Count>1999)
	LED_Count=0;
	if(LED_Count<500)
	{
		LED4_OFF();
		LED1_ON();
	}
	if(LED_Count<1000&&LED_Count>=500)
	{
		LED1_OFF();
		LED2_ON();
	}
	if(LED_Count<1500&&LED_Count>=1000)
	{
		LED2_OFF();
		LED3_ON();
	}
	if(LED_Count<1999&&LED_Count>=1500)
	{
		LED3_OFF();
		LED4_ON();
	}
}

void LED_Tick_1000(void)
{
	LED_Count++;
	if(LED_Count>3999)
	LED_Count=0;
	if(LED_Count<1000)
	{
		LED4_OFF();
		LED1_ON();
	}
	if(LED_Count<2000&&LED_Count>=1000)
	{
		LED1_OFF();
		LED2_ON();
	}
	if(LED_Count<3000&&LED_Count>=2000)
	{
		LED2_OFF();
		LED3_ON();
	}
	if(LED_Count<3999&&LED_Count>=3000)
	{
		LED3_OFF();
		LED4_ON();
	}
}
void LED_Tick_200(void)
{
	LED_Count++;
	if(LED_Count>799)
	LED_Count=0;
	if(LED_Count<200)
	{
		LED4_OFF();
		LED1_ON();
	}
	if(LED_Count<400&&LED_Count>=200)
	{
		LED1_OFF();
		LED2_ON();
	}
	if(LED_Count<600&&LED_Count>=400)
	{
		LED2_OFF();
		LED3_ON();
	}
	if(LED_Count<799&&LED_Count>=600)
	{
		LED3_OFF();
		LED4_ON();
	}
}
	
void LED_Tick_500F(void)
{
	LED_Count++;
	if(LED_Count>1999)
	LED_Count=0;
	if(LED_Count<500)
	{
		LED4_ON();
		LED1_OFF();
	}
	if(LED_Count<1000&&LED_Count>=500)
	{
		LED4_OFF();
		LED3_ON();
	}
	if(LED_Count<1500&&LED_Count>=1000)
	{
		LED3_OFF();
		LED2_ON();
	}
	if(LED_Count<1999&&LED_Count>=1500)
	{
		LED2_OFF();
		LED1_ON();
	}
}

void LED_Tick_1000F(void)
{
	LED_Count++;
	if(LED_Count>3999)
	LED_Count=0;
	if(LED_Count<1000)
	{
		LED4_ON();
		LED1_OFF();
	}
	if(LED_Count<2000&&LED_Count>=1000)
	{
		LED4_OFF();
		LED3_ON();
	}
	if(LED_Count<3000&&LED_Count>=2000)
	{
		LED3_OFF();
		LED2_ON();
	}
	if(LED_Count<3999&&LED_Count>=3000)
	{
		LED2_OFF();
		LED1_ON();
	}
}
void LED_Tick_200F(void)
{
	LED_Count++;
	if(LED_Count>799)
	LED_Count=0;
	if(LED_Count<200)
	{
		LED4_ON();
		LED1_OFF();
	}
	if(LED_Count<400&&LED_Count>=200)
	{
		LED4_OFF();
		LED3_ON();
	}
	if(LED_Count<600&&LED_Count>=400)
	{
		LED3_OFF();
		LED2_ON();
	}
	if(LED_Count<799&&LED_Count>=600)
	{
		LED2_OFF();
		LED1_ON();
	}
}


