/*
 * 文件: Key.c
 * 描述: 简单按键扫描驱动（GPIO 拉高输入，短按检测）
 * 风格: 使用江协科技教程注释风格，逐步说明初始化、消抖与返回值约定。
 * 说明: 该驱动不使用中断，采用轮询检测按键按下并在检测到按下后等待释放以避免连按误判。
 */

#include "stm32f10x.h"     // STM32 外设定义
#include "Delay.h"        // 简单延时函数，用于消抖（阻塞式）

/*
 * 函数: Key_Init
 * ----------------
 * 初始化步骤：
 *  1) 使能 GPIOB 时钟
 *  2) 将 PB1、PB11 配置为上拉输入（GPIO_Mode_IPU）
 */
void Key_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; /* 上拉输入 */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}


/*
 * 函数: Key_GetNum
 * -----------------
 * 简单轮询按键函数，返回值约定：
 *   0 -> 无按键
 *   1 -> 按键 PB1 被按下
 *   2 -> 按键 PB11 被按下
 *
 * 实现说明：
 *  - 采用阻塞消抖：检测到按下后 Delay_ms(20) 再确认，然后等待按键释放（while 循环），再延时 20ms 确认释放后返回。
 *  - 该方法实现简单、适合低频操作；如果按键需要非阻塞或多任务并发，请改用中断或在定时器回调中扫描。
 */
short Key_GetNum(void)
{
	short KeyNum = 0;
	/* 检测 PB1 */
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)
	{
		Delay_ms(20);                          /* 消抖：短延时 */
		while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0); /* 等待释放 */
		Delay_ms(20);
		KeyNum = 1;
	}
	/* 检测 PB11 */
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0)
	{
		Delay_ms(20);
		while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0);
		Delay_ms(20);
		KeyNum = 2;
	}
	return KeyNum;
}