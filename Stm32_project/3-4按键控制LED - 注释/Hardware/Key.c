// Key.c
// 按键相关代码（江协科技教程风格注释）
// 功能：配置按键 GPIO（PB1、PB11），并提供按键扫描函数 Key_GetNum()
// 按键电路假设为接到 GPIOB，并使用上拉输入（按下时输入为 0）。

#include "stm32f10x.h"     // STM32 设备外设寄存器和类型定义
#include "Delay.h"         // 延时函数声明（Delay_ms）

// Key_Init：配置按键对应的 GPIO
void Key_Init(void)
{
	// 使能 GPIOB 时钟，否则无法对 GPIOB 寄存器写入配置
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	// 上拉输入模式（GPIO_Mode_IPU），按键按下时拉低为 0
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	// 使用 PB1 和 PB11 两个引脚作为按键输入
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_11;
	// 速度设置对输入没有影响，但库要求填充该字段
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

// Key_GetNum：扫描按键并返回按键编号
// 返回值说明：0 = 无按键按下，1 = 按键1（PB1），2 = 按键2（PB11）
// 实现细节（入门要点）：
// - 先读取输入电平（按键按下时为 0）
// - 使用 Delay_ms(20) 做简单的消抖（硬件/软件消抖均可）
// - 等待按键松开（while 循环），保证一次按下只触发一次动作
// - 最后再短延时一次，进一步避免抖动
short Key_GetNum(void)
{
	short KeyNum = 0; // 默认无按键

	// 检测 PB1（按键1）是否被按下
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)
	{
		Delay_ms(20); // 简单消抖：延时后再次确认
		while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0); // 等待按键松开
		Delay_ms(20); // 松开后再稳一段时间
		KeyNum = 1;    // 设置按键编号
	}

	// 检测 PB11（按键2）是否被按下，处理方式同上
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0)
	{
		Delay_ms(20);
		while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0);
		Delay_ms(20);
		KeyNum = 2;
	}

	return KeyNum;
}