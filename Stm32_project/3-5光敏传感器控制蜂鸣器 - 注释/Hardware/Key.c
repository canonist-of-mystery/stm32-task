/**
 * 文件：Key.c
 * 功能：按键初始化与读取（按钮消抖）
 * 说明（按江协科技教程风格）：
 *  - 使用 GPIOB 的 PB1 和 PB11 两个引脚作为按键输入，配置为上拉输入（GPIO_Mode_IPU）。
 *  - 提供 Key_Init() 进行引脚初始化，Key_GetNum() 用于轮询读取按键值并作简单消抖处理。
 *  - Key_GetNum() 返回按键编号：1 表示 PB1 被按下并释放，2 表示 PB11 被按下并释放，未按下返回 0。
 *  - 消抖策略：在检测到按下（读为 0）后延时 20ms 再确认，并等待按键释放后再延时 20ms，避免抖动导致的误判。
 * 注意事项：
 *  - 本实现为阻塞式轮询，适用于简单工程；在高实时性或低功耗场景建议使用外部中断并在中断中做去抖或使用计时器。
 *  - 按键电路应确保与 CPU 的上拉/下拉配置一致（此处使用上拉，按下时应将信号拉低）。
 */

#include "stm32f10x.h"     // STM32 外设寄存器与类型定义
#include "Delay.h"         // 提供 Delay_ms() 等延时函数，用于简单消抖

/**
 * Key_Init: 配置按键引脚为上拉输入
 *  - 使能 GPIOB 时钟
 *  - 将 PB1 和 PB11 配置为上拉输入（GPIO_Mode_IPU），确保空闲时为高电平
 */
void Key_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;                     // 上拉输入
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_11;           // PB1, PB11
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;                 // 结构体字段，输入时速度无实际意义
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

/**
 * Key_GetNum: 轮询读取按键并返回按键编号
 *  - 返回 0: 无按键按下
 *  - 返回 1: PB1 按键按下并释放
 *  - 返回 2: PB11 按键按下并释放
 *
 * 去抖流程（实现细节）：
 *  1) 检测到某键被拉低（GPIO_ReadInputDataBit == 0）
 *  2) 延时 20ms（粗略去抖），再次判断按键保持按下
 *  3) 等待按键释放（阻塞直到读为 1）
 *  4) 再延时 20ms 稳定后返回对应按键编号
 *
 * 该函数为阻塞式实现：在按键按下并等待释放期间会阻塞调用线程/主循环。
 */
short Key_GetNum(void)
{
	short KeyNum = 0;

	/* 检查 PB1 */
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)
	{
		Delay_ms(20);                                   // 等待 20ms 进行简单去抖
		while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0); // 阻塞等待按键释放
		Delay_ms(20);                                   // 释放后再稳定延时
		KeyNum = 1;
	}

	/* 检查 PB11 */
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0)
	{
		Delay_ms(20);
		while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0);
		Delay_ms(20);
		KeyNum = 2;
	}

	return KeyNum;
}
