/**
 * 文件：Buzzer.c
 * 功能：蜂鸣器驱动（GPIO 输出控制）
 * 说明（按江协科技教程风格）：
 *  - 使用 GPIOB 的 PB12 引脚控制蜂鸣器（驱动方式通常是直接驱动或通过三极管）
 *  - 本模块提供初始化、开启、关闭和翻转（切换）函数
 *  - 注意：本硬件设计中，PB12 逻辑为低电平时蜂鸣器响（主动低），因此
 *    Buzzer_ON() 使用复位（Reset）操作使引脚输出低电平；Buzzer_OFF() 则
 *    将引脚置高以关闭蜂鸣器。
 * 硬件/软件契约：
 *  - 输入：无（除初始化参数外）
 *  - 输出：PB12 输出电平，影响蜂鸣器物理状态
 *  - 成功判定：调用 Buzzer_ON() 后蜂鸣器有声音（如硬件连接正确）
 *  - 错误模式：如果 PB12 未连接或驱动不足，蜂鸣器可能无响应；建议硬件
 *    使用驱动管或继电器以保证电流需求。
 */

#include "stm32f10x.h"                  // STM32 外设寄存器与类型定义

/**
 * Buzzer_Init: 初始化蜂鸣器控制 GPIO
 *  - 使能 GPIOB 时钟
 *  - 配置 PB12 为推挽输出，速度 50MHz（足够驱动蜂鸣器控制信号）
 *  - 将 PB12 置位（高电平），保证初始化后蜂鸣器处于关闭状态（根据电路为主动低）
 */
void Buzzer_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;     // 推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;           // 使用 PB12
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;    // 输出速度
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	/* 将 PB12 置高，确保蜂鸣器初始为关闭（本板为低电平有效） */
	GPIO_SetBits(GPIOB, GPIO_Pin_12);
}

/**
 * Buzzer_ON: 打开蜂鸣器
 * 说明：本设计蜂鸣器为低电平有效，因此写 0（复位）使其响起。
 */
void Buzzer_ON(void)
{
	GPIO_ResetBits(GPIOB, GPIO_Pin_12);  // 输出低电平 -> 蜂鸣器响
}

/**
 * Buzzer_OFF: 关闭蜂鸣器
 * 说明：将 PB12 置高关闭蜂鸣器（高电平为不激活状态）
 */
void Buzzer_OFF(void)
{
	GPIO_SetBits(GPIOB, GPIO_Pin_12);   // 输出高电平 -> 蜂鸣器关
}

/**
 * Buzzer_Turn: 翻转蜂鸣器当前状态
 *  - 读取 PB12 的输出状态，若当前为低（0）则置高，反之置低
 *  - 注意：GPIO_ReadOutputDataBit 读取的是端口的输出寄存器值，而非引脚电平
 */
void Buzzer_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_12) == 0)
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_12);
	}
	else
	{
		GPIO_ResetBits(GPIOB, GPIO_Pin_12);
	}
}

