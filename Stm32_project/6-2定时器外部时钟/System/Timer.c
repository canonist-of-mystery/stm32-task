#include "stm32f10x.h"                  // Device header

void Timer_Init(void)
{

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);// Enable clock for TIM2
    RCC_APB1PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // PA0 as input
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;           
    GPIO_Init(GPIOA, &GPIO_InitStructure);


    TIM_ETRClockMode2Config(TIM2,TIM_ExtTRGPSC_OFF,TIM_ExtTRGPolarity_NonInverted,0x00); 
    //set timebase
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_Period=10-1;
    TIM_TimeBaseInitStructure.TIM_Prescaler=1-1;
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter=0;
    TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);

	TIM_ClearFlag(TIM2,TIM_FLAG_Update);
    TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE); // Enable update interrupt

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); // Set priority grouping

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel=TIM2_IRQn; // TIM2 interrupt
    NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE; // Enable interrupt
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2; // Preemption priority
    NVIC_InitStructure.NVIC_IRQChannelSubPriority=1; // Subpriority
    NVIC_Init(&NVIC_InitStructure);         

    TIM_Cmd(TIM2,ENABLE); // Start TIM2
}

short Timer_GetCounter(void)
{
    return TIM_GetCounter(TIM2);    
}

/*void TIM2_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET) // Check if update interrupt flag is set
    {
		Num++;
        TIM_ClearITPendingBit(TIM2,TIM_IT_Update); // Clear interrupt flag
        // Your code here, e.g., toggle an LED or increment a counter
    }
}*/
