#include "stm32f10x.h"                  // Device header
#include "Key.h"
extern short Num;
void Timer_Init(void)
{

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE); // Enable clock for TIM2
    TIM_InternalClockConfig(TIM2); // Use internal clock
    //set timebase
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_Period=1000-1;
    TIM_TimeBaseInitStructure.TIM_Prescaler=72-1;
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

