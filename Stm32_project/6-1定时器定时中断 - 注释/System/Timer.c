#include "stm32f10x.h"                  // Device header

/* ============================================================================
 * 文件：Timer.c
 * 说明：定时器 TIM2 初始化和中断服务程序。
 *      - 本例把 TIM2 配置为内部时钟源，预分频和自动重装值组合后产生 1 秒周期的更新中断。
 *      - 全局变量 `Num` 在此中断中递增（在 main.c 中定义为 short）。
 * 注意：为了在主循环中可靠读取中断更新的变量，建议把 `Num` 声明为 volatile（此处保留 extern 不改代码）。
 * ============================================================================ */

/* 在 main.c 中定义：定时器中断每次发生时对该变量 +1 */
extern short Num;

/*
 * 函数：Timer_Init
 * 目的：初始化 TIM2，使其以 1 秒为周期产生更新中断。
 * 详细说明：
 *  - 系统主频假设为 72MHz（标准 STM32F103 常见时钟），
 *    Prescaler = 7200 - 1 -> 72MHz / 7200 = 10000 Hz（即 0.1 ms 一个计数）
 *    Period    = 10000 - 1 -> 10000 个计数 => 1 秒产生一次更新事件（10000 * 0.1ms = 1000ms）
 *  - TIM_InternalClockConfig: 使用定时器内部时钟源（APB1 定时器时钟）。
 *  - TIM_ITConfig: 使能更新中断（TIM_IT_Update）。
 *  - NVIC 配置：设置中断优先级并使能 TIM2 中断通道。
 */
void Timer_Init(void)
{

    /* 1) 使能 TIM2 时钟 */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    /* 2) 使用定时器内部时钟 */
    TIM_InternalClockConfig(TIM2);

    /* 3) 配置时基：分频、计数模式、自动重装值等 */
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;          // 时钟分频
    TIM_TimeBaseInitStructure.TIM_CounterMode   = TIM_CounterMode_Up;    // 向上计数模式
    TIM_TimeBaseInitStructure.TIM_Period        = 10000 - 1;             // 自动重装值（ARR）
    TIM_TimeBaseInitStructure.TIM_Prescaler     = 7200 - 1;              // 预分频
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;                 // 重复计数（仅高级定时器有效）
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);

    /* 4) 清除更新标志并使能更新中断 */
    TIM_ClearFlag(TIM2, TIM_FLAG_Update);
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

    /* 5) 配置 NVIC 优先级分组与 TIM2 中断优先级
     *    - NVIC_PriorityGroup_2: 分组方式（2 位抢占优先级，2 位子优先级）
     *    - PreemptionPriority/SubPriority: 根据项目需要设置，数值越小优先级越高
     */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2; // 抢占优先级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;        // 子优先级
    NVIC_Init(&NVIC_InitStructure);

    /* 6) 启动定时器 */
    TIM_Cmd(TIM2, ENABLE);
}


/*
 * 中断服务函数：TIM2 更新中断
 * 作用：当 TIM2 到达自动重装值并产生更新事件时，该函数被触发。
 * 说明：先判断中断标志，再执行用户代码，最后清除中断挂起位。
 */
void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)    /* 判断是否为更新中断 */
    {
        /* 增加计数：供主循环在 OLED 上显示 */
        Num++;

        /* 清除中断挂起位，防止重复触发 */
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);

        /* 扩展说明：在这里可以加入更多与时间相关的处理逻辑（如翻转 LED、采样等），
         * 但要注意中断处理函数应尽量短小以降低对系统延迟的影响。
         */
    }
}
