#include "stm32f10x.h"                  // Device header

/* ============================================================================
 * 文件：Buzzer.c
 * 说明：蜂鸣器驱动（GPIO 简单控制）
 * 公司风格注释（江协科技）：文件头、函数说明、用法、注意事项
 *
 * 硬件约定：
 *  - 蜂鸣器连接在 GPIOB Pin12（推挽输出配置）。
 *  - 代码中使用的驱动采用"低电平使能"方式（即 Buzzer_ON 时拉低引脚）。
 *    这是通过 Buzzer_ON 调用 GPIO_ResetBits 实现的，说明蜂鸣器模块可能
 *    与 Vcc 之间串接了一个开路端或驱动电路，需要低电平才能导通。
 * 注意事项：
 *  - 如果硬件为高电平使能，请将 Buzzer_ON/Buzzer_OFF 的实现与硬件保持一致，
 *    但本文件遵循不改动功能代码的要求，仅在注释中标明。
 * ============================================================================ */

/* 初始化蜂鸣器引脚：GPIOB Pin12，推挽输出，默认置高（关闭蜂鸣器） */
void Buzzer_Init(void)
{
	/* 1) 使能 GPIOB 时钟 */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

	/* 2) 配置 GPIOB.12 为推挽输出（50MHz） */
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   /* 推挽输出 */
	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	/* 默认置高：大部分模块高电平为断开（具体视硬件而定） */
	GPIO_SetBits(GPIOB, GPIO_Pin_12);
}

/* 使能蜂鸣器（低电平使能） */
void Buzzer_ON(void)
{
	GPIO_ResetBits(GPIOB, GPIO_Pin_12); /* 拉低引脚，驱动蜂鸣器发声（若硬件为低电平使能） */
}

/* 关闭蜂鸣器（拉高） */
void Buzzer_OFF(void)
{
	GPIO_SetBits(GPIOB, GPIO_Pin_12); /* 置高引脚，蜂鸣器停止 */
}

/* 翻转蜂鸣器当前状态（方便在中断或测试中快速切换） */
void Buzzer_Turn(void)
{
	/* 读取当前输出状态并取反：如果当前为低电平（ON），则置高；反之置低 */
	if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_12) == 0)
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_12);
	}
	else
	{
		GPIO_ResetBits(GPIOB, GPIO_Pin_12);
	}
}
