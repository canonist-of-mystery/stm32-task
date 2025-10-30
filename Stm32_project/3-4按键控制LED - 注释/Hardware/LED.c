// LED.c
// LED 控制相关代码（江协科技教程风格注释）
// 说明：本例使用 PA1、PA2 作为 LED 输出引脚，推挽输出。
// 根据硬件连线，LED 可能为低电平点亮（常见于共阳/共阴电路），下面的 API 假设按常见接法：
// - GPIO_ResetBits 使 LED 灯亮（对某些板子为低电平点亮）
// - GPIO_SetBits 使 LED 熄灭
// 如果您的板子电路相反，请在注释中调整说明或修改 API 实现。

#include "stm32f10x.h"

// 初始化 LED 引脚：使能 GPIOA 时钟并把 PA1/PA2 配置为推挽输出
void LED_Init(void)
{
	// 使能 GPIOA 时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	// 推挽输出（GPIO_Mode_Out_PP），用于驱动 LED
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	// 使用 PA1 和 PA2
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // 输出速率设置
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	// 将引脚置位为 1（通常为关闭 LED），确保初始状态为熄灭
	GPIO_SetBits(GPIOA, GPIO_Pin_1 | GPIO_Pin_2);
}

// LED1/LED2 的打开/关闭函数（按常见接法，低电平点亮）
void LED1_ON(void)
{
	// 将 PA1 输出拉低，点亮 LED（视电路而定）
	GPIO_ResetBits(GPIOA, GPIO_Pin_1);
}

void LED1_OFF(void)
{
	// 将 PA1 输出拉高，熄灭 LED
	GPIO_SetBits(GPIOA, GPIO_Pin_1);
}

// 翻转 LED1 的输出状态（如果当前为亮就灭，反之亦然）
void LED1_Turn(void)
{
	// 读取当前输出寄存器的位，0 表示当前输出为低电平
	if (GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_1) == 0)
	{
		// 当前为低电平（假设为亮），则置高使其熄灭
		GPIO_SetBits(GPIOA, GPIO_Pin_1);
	}
	else
	{
		// 当前为高电平（假设为熄灭），则置低使其点亮
		GPIO_ResetBits(GPIOA, GPIO_Pin_1);
	}
}

// LED2 同 LED1，结构一致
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
