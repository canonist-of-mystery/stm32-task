#include "stm32f10x.h"

/*
 * 文件: IC.c
 * 说明: 输入捕获 (Input Capture) 驱动 — 江协科技风格注释
 * 设计要点:
 *  - 使用 TIM3 的通道1（PA6）作为输入捕获，用于测量输入信号的周期/频率
 *  - 通过定时器预分频（PSC）和捕获计数值计算实际输入信号频率
 *  - IC_GetFreq() 中使用的常量（例如 10000000）依赖于定时器计数器的实际时钟频率
 *    频率计算通用公式：freq(Hz) = timer_clock_Hz / (capture_value + 1)
 *    如果系统时钟或预分频器设置不同，请根据实际情况修改该常量
 */

void IC_Init(void)
{
    /* 初始化步骤说明：
     * 1) 使能 TIM3 与 GPIOA 时钟
     * 2) 配置 PA6 为上拉输入（TIM3_CH1 通道对应引脚）
     * 3) 配置 TIM3 基本定时器：计数模式、自动重装载（ARR）、预分频（PSC）
     * 4) 配置 TIM3 通道 1 为输入捕获：选择极性、滤波器、分频
     * 5) 配置触发源与从模式（Reset on trigger），使计数器在捕获事件时重置，方便周期测量
     * 6) 启动定时器
     */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE); // 使能 TIM3 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE); // 使能 GPIOA 时钟

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;     // 上拉输入（Input Pull-Up），当没有输入时保持高电平
    GPIO_InitStructure.GPIO_Pin=GPIO_Pin_6;         // PA6 -> TIM3_CH1
    GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz; // 速度配置对输入捕获无明显影响，保留常用设置
    GPIO_Init(GPIOA,&GPIO_InitStructure);

    /* 使用内部时钟作为定时器时钟源（TIM3） */
    TIM_InternalClockConfig(TIM3);

    /* 配置定时器时基：
     * - TIM_Period 设置为 65535（16 位计数器满量程）
     * - TIM_Prescaler 设置为 720-1（示例值，配合系统时钟使用）
     * 注意：实际计数器时钟 = Timer_Input_Clock / (Prescaler + 1)
     */
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_Period=65536-1; // ARR：16 位计数器可计数到 65535
    TIM_TimeBaseInitStructure.TIM_Prescaler=720-1; // PSC：预分频器
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter=0;
    TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStructure);

    /* 配置输入捕获通道（TIM3_CH1） */
    TIM_ICInitTypeDef TIM_ICInitStructure;
    TIM_ICInitStructure.TIM_Channel=TIM_Channel_1;
    TIM_ICInitStructure.TIM_ICFilter=0xF;                      // 滤波器，抖动滤除，值越大滤波越强（可能影响响应速度）
    TIM_ICInitStructure.TIM_ICPolarity=TIM_ICPolarity_Rising;   // 在上升沿捕获
    TIM_ICInitStructure.TIM_ICPrescaler=TIM_ICPSC_DIV1;         // 输入捕获不做额外分频
    TIM_ICInitStructure.TIM_ICSelection=TIM_ICSelection_DirectTI; // 直接映射到 TI 引脚
    TIM_ICInit(TIM3,&TIM_ICInitStructure);
    TIM_ICStructInit(&TIM_ICInitStructure); // 结构体复位/默认化（保持兼容性）

    /*
     * 将 TIM3 设置为 Slave Reset 模式并选择 TI1 作为触发源：
     * - 每次检测到 TI1 的上升沿时，计数器会被复位，从而测量两次上升沿之间的计数值
     * - 通过读取捕获寄存器的值可得到输入信号周期对应的计数器周期数
     */
    TIM_SelectInputTrigger(TIM3,TIM_TS_TI1FP1); // 选择触发源为 TI1 的捕获/比较输出
    TIM_SelectSlaveMode(TIM3,TIM_SlaveMode_Reset); // 从模式：Reset（在触发时复位计数器）

    TIM_Cmd(TIM3,ENABLE); // 启动 TIM3
}

/**
 * @brief  获取输入捕获测得的频率（Hz）
 * @note   计算原理：freq = timer_clock_Hz / (capture + 1)
 *         这里使用常量 10000000 表示计数器时钟为 10MHz（示例假设），
 *         若你的定时器计数器时钟不是 10MHz，请将常量替换为实际的 timer_clock_Hz。
 * @return 测得的频率，单位 Hz。若无信号或捕获值异常，返回值可能不合理，建议在上层添加检测逻辑。
 */
uint32_t IC_GetFreq(void)
{
    uint32_t cap = TIM_GetCapture1(TIM3); // 读取 TIM3_CH1 的捕获计数值
    // cap 为两个触发事件之间计数器的计数次数（以计数器时钟为单位）
    // 返回频率：timer_clock_Hz / (cap + 1)
    // 这里的 10000000 为示例常量，表示 timer_clock_Hz = 10,000,000 Hz
    return 10000000/(cap+1); // 返回频率值（单位：Hz）
}