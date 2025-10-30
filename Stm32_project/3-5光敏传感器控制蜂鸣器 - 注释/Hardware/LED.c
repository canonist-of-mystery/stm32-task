/**
 * 文件：LED.c
 * 功能：LED 指示灯驱动（GPIO 输出）
 * 说明（按江协科技教程风格）：
 *  - 使用 GPIOA 的 PA1 和 PA2 控制两个 LED，提供初始化、开、关和翻转操作。
 *  - 本板中 LED 为低电平点亮（常见于共阳或通过驱动管的电路），因此函数
 *    LEDx_ON() 使用复位（Reset）将引脚拉低以点亮 LED；LEDx_OFF() 则将引脚置高。
 *  - 该模块为教学/示例风格，若电路为高电平点亮请对应调整逻辑或注释。
 */

#include "stm32f10x.h"

/**
 * LED_Init: 初始化 LED 所在的 GPIO
 *  - 使能 GPIOA 时钟
 *  - 将 PA1 和 PA2 配置为推挽输出（GPIO_Mode_Out_PP），速度 50MHz
 *  - 初始化时将引脚置高，确保 LED 在上电时处于熄灭状态（本板为低电平点亮）
 */
void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;             // 推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2;       // PA1, PA2
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;            // 输出速度
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	/* 将 PA1/PA2 置高，保证 LED 初始为熄灭（低电平点亮时） */
	GPIO_SetBits(GPIOA, GPIO_Pin_1 | GPIO_Pin_2);
}

/**
 * LED1_ON/LED1_OFF/LED1_Turn: 控制第一个 LED（PA1）
 *  - LED1_ON(): 将 PA1 置低，点亮 LED1
 *  - LED1_OFF(): 将 PA1 置高，熄灭 LED1
 *  - LED1_Turn(): 读取当前输出寄存器的值并翻转（注意读取的是输出寄存器）
 */
void LED1_ON(void)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_1);   // 低电平点亮
}

void LED1_OFF(void)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_1);     // 高电平熄灭
}

void LED1_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_1) == 0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_1);
	}
	else
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_1);
	}
}

/**
 * LED2_ON/LED2_OFF/LED2_Turn: 控制第二个 LED（PA2），逻辑同 LED1
 */
void LED2_ON(void)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_2);
}

void LED2_OFF(void)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_2);
}

void LED2_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_2) == 0)
	{
		GPIO_SetBits(GPIOA, GPIO_Pin_2);
	}
	else
	{
		GPIO_ResetBits(GPIOA, GPIO_Pin_2);
	}
}

