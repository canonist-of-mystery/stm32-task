#include "stm32f10x.h"                  // Device header

/*
 * 文件: Encoder.c
 * 风格: 江协科技 - 详细注释
 * 说明: 配置 TIM3 为编码器接口（使用 TI1/TI2），并提供读取计数的接口。
 *
 * 硬件连接说明（常见）：
 *  - 编码器 A 相/ B 相 连接到 GPIOA Pin6 (TIM3_CH1) 和 Pin7 (TIM3_CH2)
 *  - 引脚配置为上拉输入（GPIO_Mode_IPU），以确保无信号时电平稳定
 *
 * 设计要点：
 *  - 采用 TIM 的编码器接口模式（TIM_EncoderMode_TI12），利用硬件直接对相位进行计数
 *  - 使用输入捕获滤波器（TIM_ICFilter=0xF）以减小抖动对计数的影响，过滤毛刺
 *  - 计数器为 16 位（ARR = 65536-1），当读取计数后调用 Encoder_Get 会清零计数器，方便做相对计数/速度计算
 */

void Encoder_Init(void)
{
    /* 使能 TIM3 与 GPIOA 时钟（编码器使用 TIM3_CH1/CH2 -> PA6/PA7） */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);

    /* 配置 GPIO：PA6 和 PA7 为上拉输入以接收编码器信号 */
    GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;                      // 上拉输入
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_7;                // PA6 (CH1) & PA7 (CH2)
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);

    /* 设置定时器时基：16 位计数器，预分频设为 0（不分频），ARR = 65535（满量程）
     * 这样可以充分利用 16 位计数器的量程，避免太快溢出。
     */
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_Period=65536-1; // ARR: 65535，即 16 位满量程
    TIM_TimeBaseInitStructure.TIM_Prescaler=1-1;  // PSC: 0（不分频）
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter=0;
    TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStructure);

    /* 配置输入捕获通道并设置滤波器，减少毛刺带来的误触发 */
    TIM_ICInitTypeDef TIM_ICInitStructure;
    TIM_ICStructInit(&TIM_ICInitStructure);
    TIM_ICInitStructure.TIM_Channel=TIM_Channel_1;
    TIM_ICInitStructure.TIM_ICFilter=0xF; // 采样滤波器：较高过滤值（按需调整）
    TIM_ICInit(TIM3,&TIM_ICInitStructure);
    TIM_ICInitStructure.TIM_Channel=TIM_Channel_2;
    TIM_ICInitStructure.TIM_ICFilter=0xF;
    TIM_ICInit(TIM3,&TIM_ICInitStructure);

    /* 将 TIM3 设置为编码器接口模式，使用 TI1 和 TI2 作为相位输入，检测上升沿（可按需调整极性） */
    TIM_EncoderInterfaceConfig(TIM3,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Rising);

    /* 启动 TIM3 计数，使能硬件编码器接口 */
    TIM_Cmd(TIM3,ENABLE);
}

/*
 * Encoder_Get
 * 功能：读取 TIM3 的当前计数并将计数器清零，返回读取到的计数（带符号的 16 位整数）
 * 说明：
 *  - 本函数实现了相对计数读取：调用者在每个采样周期调用此函数，即可得到对应周期内的脉冲数。
 *  - 返回值为 int16_t，若单周期内脉冲数可能超过 32767，请改用更大类型或缩短采样周期。
 */
int16_t Encoder_Get(void)
{
    int16_t Temp;
    /* 读取当前计数值（TIM3->CNT） */
    Temp = TIM_GetCounter(TIM3);
    /* 清零计数器，为下个周期重新累加 */
    TIM_SetCounter(TIM3,0);
    return Temp;
}