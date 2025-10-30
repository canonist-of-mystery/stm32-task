/*
 * 文件: LED.c
 * 描述: 板载 LED 驱动（GPIO 推挽输出）
 * 功能:
 *  - LED_Init() : 初始化 LED 对应的 GPIO 引脚
 *  - LED1_ON/LED1_OFF/LED1_Turn : 控制 LED1
 *  - LED2_ON/LED2_OFF/LED2_Turn : 控制 LED2
 *
 * 说明 (江协科技教程风格):
 *  - 该驱动假定 LED 为低电平点亮（驱动电路为低电平有效），因此通过 ResetBits 点亮 LED
 *  - 初始化时将引脚设置为推挽输出（GPIO_Mode_Out_PP）并置位（关闭 LED）
 *  - Turn 函数读取当前输出状态并取反，实现翻转功能
 */

#include "stm32f10x.h"

/**
  * @brief  初始化 LED 引脚
  * @param  无
  * @retval 无
  * 细节:
  *  - 使能 GPIOA 时钟
  *  - 将 PA1 和 PA2 配置为推挽输出，速度 50MHz
  *  - 初始化为置位状态（GPIO_SetBits）通常表示关闭 LED（低电平点亮时）
  */
void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
    
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; /* 推挽输出 */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
    
	/* 初始置位（根据硬件，置位通常为关闭 LED，如果电路为低电平点亮） */
	GPIO_SetBits(GPIOA, GPIO_Pin_1 | GPIO_Pin_2);
}

/**
  * @brief  点亮 LED1
  * @param  无
  * @retval 无
  */
void LED1_ON(void)
{
	/* 低电平点亮 */
	GPIO_ResetBits(GPIOA, GPIO_Pin_1);
}

/**
  * @brief  关闭 LED1
  * @param  无
  * @retval 无
  */
void LED1_OFF(void)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_1);
}

/**
  * @brief  翻转 LED1 状态
  * @param  无
  * @retval 无
  * 说明: 通过读取输出数据位判断当前状态，再取反
  */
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
  * @brief  点亮 LED2
  */
void LED2_ON(void)
{
	GPIO_ResetBits(GPIOA, GPIO_Pin_2);
}

/**
  * @brief  关闭 LED2
  */
void LED2_OFF(void)
{
	GPIO_SetBits(GPIOA, GPIO_Pin_2);
}

/**
  * @brief  翻转 LED2 状态
  */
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
