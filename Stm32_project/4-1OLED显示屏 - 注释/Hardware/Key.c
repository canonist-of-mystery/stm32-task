#include "stm32f10x.h"     // Device header
#include "Delay.h"

/*
 * 文件: Key.c
 * 描述: 按键驱动（上拉输入）
 * 功能:
 *  - Key_Init(): 配置按键引脚为上拉输入
 *  - Key_GetNum(): 读取按键状态并做简单的去抖处理，返回按键编号
 *
 * 说明/注意事项（江协科技教程风格）:
 *  - 按键使用上拉输入(GPIO_Mode_IPU)，按下时引脚为低电平(0)
 *  - 简单去抖：检测到低电平后延时 20ms，再等待按键释放
 *  - Key_GetNum 返回值: 0 表示无按键, 1 表示按键1, 2 表示按键2
 *  - 若需要支持多键同时按下或连续按键事件，应改进去抖和事件处理逻辑
 */

/**
  * @brief  按键引脚初始化
  * @param  无
  * @retval 无
  * 细节:
  *  - 使能 GPIOB 时钟
  *  - 将 PB1 和 PB11 配置为上拉输入（外部或内部上拉）
  */
void Key_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
    
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; /* 上拉输入 */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}


/**
  * @brief  读取按键编号（含简单去抖）
  * @param  无
  * @retval short 返回按键编号: 0=无按键, 1=按键1(PB1), 2=按键2(PB11)
  * 细节/示例:
  *  - 检测到 PB1 为低电平时，延时 20ms 作为去抖，然后等待按键释放，再延时 20ms，最终返回 1
  *  - PB11 同理返回 2
  *  - 若两个按键同时按下，后检测到的按键会覆盖前者（函数返回值以最后检测到的为准）
  */
short Key_GetNum(void)
{
	short KeyNum = 0;
	/* 按键按下为低电平 */
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)
	{
		Delay_ms(20);                          /* 消抖 */
		while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0); /* 等待释放 */
		Delay_ms(20);
		KeyNum = 1;
	}
	if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0)
	{
		Delay_ms(20);                          /* 消抖 */
		while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0); /* 等待释放 */
		Delay_ms(20);
		KeyNum = 2;
	}
	return KeyNum;
}