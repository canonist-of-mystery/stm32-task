#include "stm32f10x.h"

#include "stm32f10x.h"

/*
 * Delay.c 详细注释（面向新手）
 * 实现说明：
 *  - 使用 Cortex-M3 的系统滴答定时器 SysTick 来实现微秒级延时。
 *  - 假设系统核心时钟 HCLK = 72 MHz（与常见的 STM32F103 系列开发板一致），
 *    因此 1 微秒 对应 72 个时钟周期，LOAD = 72 * xus。
 *  - SysTick 的 LOAD 寄存器是 24 位（最大值 0xFFFFFF = 16,777,215），
 *    所以单次 Delay_us 最大支持约 16,777,215 / 72 ≈ 233015 微秒（≈233 ms），
 *    这是为什么 Delay_us 的有效范围是 0 ~ 233015。
 *
 * 重要位说明（SysTick->CTRL）：
 *  - bit0 ENABLE: 使能计数器（1=启动，0=停止）
 *  - bit1 TICKINT: SysTick 中断使能（1=使能中断，0=不产生中断）
 *  - bit2 CLKSOURCE: 时钟选择（1=处理器时钟 HCLK；0=外部时钟）
 *  - bit16 COUNTFLAG: 计数到 0 时被置位，可以通过读取该位判断是否到时。
 *
 * 本例用法说明：
 *  - 设置 LOAD 值（重装载计数值）后清空 VAL（当前计数），启动计数器，等待 COUNTFLAG 置位，
 *    然后关闭计数器。我们没有使能 SysTick 中断（TICKINT=0），只是轮询等待，属于阻塞式实现。
 *  - 这种实现简单直接，适合教学与低频率延时；但对于精确长时间延时或在有实时要求
 *    的系统中，应使用定时器中断或根据需要启用中断/使用 RTOS。
 */

/**
  * @brief  微秒级延时
  * @param  xus 延时时长，范围：0~233015
  * @retval 无
  */
void Delay_us(uint32_t xus)
{
	/* 根据 72MHz 的 HCLK 计算重装载值：72 个时钟周期约等于 1 微秒 */
	SysTick->LOAD = 72 * xus;              // 设置定时器重装值（24 位）
	SysTick->VAL = 0x00;					//清空当前计数值
	SysTick->CTRL = 0x00000005;				//设置时钟源为HCLK，启动定时器

	/* 等待 COUNTFLAG（bit16）置位，表示计数到 0；这是轮询方式（阻塞） */
	while(!(SysTick->CTRL & 0x00010000));	//等待计数到0
	SysTick->CTRL = 0x00000004;				//关闭定时器
}

/**
  * @brief  毫秒级延时
  * @param  xms 延时时长，范围：0~4294967295
  * @retval 无
  */
void Delay_ms(uint32_t xms)
{
	while(xms--)
	{
		Delay_us(1000);
	}
}
 
/**
  * @brief  秒级延时
  * @param  xs 延时时长，范围：0~4294967295
  * @retval 无
  */
void Delay_s(uint32_t xs)
{
	while(xs--)
	{
		Delay_ms(1000);
	}
} 
