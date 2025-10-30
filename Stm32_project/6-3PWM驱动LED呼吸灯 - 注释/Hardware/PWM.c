#include "stm32f10x.h"                  // Device header: 包含 STM32F10x 外设库类型和函数

/*
 * PWM_Init
 * - 配置 TIM2 的通道 1（PA0）为 PWM 输出（推挽复用输出）
 * - 说明（基于常见的 72MHz 系统时钟假设）：
 *     Prescaler = 720 - 1 => 计数器时钟 = 72MHz / 720 = 100kHz
 *     Period    = 100 - 1 => ARR = 99，PWM 频率 = 100kHz / 100 = 1kHz
 *   因此占空比步进为 1/100（即 1%），方便使用 0..100 的直观占空比数值。
 * - 注意：实际时钟来源可能不同，若系统时钟不是 72MHz，请按实际时钟重新计算 Prescaler 和 Period。
 */
void PWM_Init(void)
{
    /* 1) 打开时钟 */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE); // 使能 TIM2 时钟（定时器外设）
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE); // 使能 GPIOA 时钟（用于 PA0 引脚）

    /* 2) 配置 PA0 为复用推挽输出（TIM2_CH1） */
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF_PP;      // 复用推挽：由定时器驱动输出
    GPIO_InitStructure.GPIO_Pin=GPIO_Pin_0;            // 使用 PA0（TIM2_CH1）
    GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;    // 引脚驱动速度设置
    GPIO_Init(GPIOA,&GPIO_InitStructure);


    /* 3) 配置定时器基准（时间基准） */
    TIM_InternalClockConfig(TIM2); // 使用内部时钟作为定时器时钟源
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;        // 不分频
    TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up;    // 向上计数
    TIM_TimeBaseInitStructure.TIM_Period=100-1;                     // 自动重装值 ARR = 99，计数 0..99
    TIM_TimeBaseInitStructure.TIM_Prescaler=720-1;                  // 预分频器 PSC = 719
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter=0;              // 高端定时器才有意义，普通定时器置 0
    TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStructure);

    /* 4) 配置输出比较（OC）为 PWM 模式 */
    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCStructInit(&TIM_OCInitStructure); // 先初始化结构体为默认值
    TIM_OCInitStructure.TIM_OCMode=TIM_OCMode_PWM1;                // PWM 模式 1
    TIM_OCInitStructure.TIM_OCPolarity=TIM_OCPolarity_High;        // 输出为高电平有效
    TIM_OCInitStructure.TIM_OutputState=TIM_OutputState_Enable;    // 使能输出
    TIM_OCInitStructure.TIM_Pulse=0;         // 初始比较值为 0（占空比 0%）
    TIM_OC1Init(TIM2,&TIM_OCInitStructure);  // 初始化 TIM2 通道 1 的 OC
     

    /* 5) 启动定时器 */
    TIM_Cmd(TIM2,ENABLE); // 启动 TIM2

}

/*
 * PWM_SetCompare1
 * - 将比较值写入 TIM2 的通道 1 比较寄存器（CCR1），从而改变占空比
 * - 参数 Compare 的范围与 TIM 的 ARR 有关（本例 ARR = 99），传入 0 => 0%，传入 99 => 100%（接近）
 * - 上层代码使用 0..100 的直观范围；当传入 100 时会被计时器当作最大值处理（请注意边界）。
 */
void PWM_SetCompare1(uint16_t Compare)
{
    TIM_SetCompare1(TIM2,Compare);
}
