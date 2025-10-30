#ifndef __DELAY_H
#define __DELAY_H

/*
 * Delay.h
 * 延时函数声明（面向新手的说明）
 *  - Delay_us/Delay_ms/Delay_s 提供微秒/毫秒/秒级别的阻塞式延时。
 *  - 这些函数会占用 CPU（阻塞），适合简单的调试、LED 闪烁演示。
 *  - 对于精确或非阻塞延时，请使用定时器中断或 RTOS 的延时 API。
 */

/* 注意：这里使用了 uint32_t 类型，通常在包含本头文件前会先包含设备头文件
 *（例如在源文件里包含了 stm32f10x.h），因此不在本头重复包含。
 */
void Delay_us(uint32_t us);
void Delay_ms(uint32_t ms);
void Delay_s(uint32_t s);

#endif
