#include "stm32f10x.h"                  // Device header
/*
 * 文件: Timer.c
 * 风格: 江协科技 - 详细注释
 * 说明: 配置 TIM2 作为周期性时间基准并使能更新中断，供主程序周期性任务使用。
 *
 * 说明要点：
 *  - TIM_TimeBaseInitStructure.TIM_Prescaler 与 TIM_TimeBaseInitStructure.TIM_Period
 *    一起决定了中断的周期：
 *      中断周期 = (Prescaler + 1) * (Period + 1) / 定时器时钟频率
 *    根据系统时钟与 APB1 配置，定时器时钟频率可能为 PCLK1 或 2*PCLK1，请按系统实际频率计算。
 *  - 在本代码中，Period = 10000-1, Prescaler = 7200-1，组合出一个适合演示的中断周期。
 *  - 本文件不修改 Num 的定义，Num 在其它文件中以 extern 声明并在中断中被累加。
 */

extern short Num;

void Timer_Init(void)
{

    /* 使能 TIM2 时钟 */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    /* 使用内部时钟作为计数时钟（定时器时钟由 APB 时钟决定） */
    TIM_InternalClockConfig(TIM2);

    /* 设置定时器基本时基：时钟分频、计数模式、自动重装载值（ARR）、预分频 */
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;          // 时钟分频
    TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up;     // 向上计数
    TIM_TimeBaseInitStructure.TIM_Period=10000-1;                     // 自动重装载寄存器（ARR）
    TIM_TimeBaseInitStructure.TIM_Prescaler=7200-1;                   // 预分频（PSC）
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter=0;                // 重复计数（高级定时器用）
    TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);

    /* 清除可能残留的更新标志位，确保中断配置干净 */
	TIM_ClearFlag(TIM2,TIM_FLAG_Update);
    /* 使能更新中断（计数到 ARR 后触发） */
    TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);

    /* 配置 NVIC 中断分组与 TIM2 中断的优先级 */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel=TIM2_IRQn;                      // 指定 TIM2 中断通道
    NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;                      // 使能该通道
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;            // 抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority=1;                   // 响应优先级
    NVIC_Init(&NVIC_InitStructure);

    /* 启动定时器计数 */
    TIM_Cmd(TIM2,ENABLE);
}

/*
 * TIM2 更新中断服务程序
 * 说明：此处为示例处理，将全局变量 Num 增加 1，实际项目中可在此执行定时任务（读传感器、更新显示等）。
 * 注意：中断内代码应尽量短小，以减少中断占用时间。
 */
void TIM2_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET)
    {
        /* 示例：定时器每次触发将 Num 自增，用作简单的周期计数器 */
		Num++;
        /* 清除更新中断挂起位，避免重复触发 */
        TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
        /* 若有更复杂操作，请在中断外的主循环或任务中处理，避免在 ISR 中执行耗时操作 */
    }
}
