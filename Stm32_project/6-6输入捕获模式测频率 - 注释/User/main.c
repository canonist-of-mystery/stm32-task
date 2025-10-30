#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "PWM.h"
#include "IC.h"

/*
 * 文件: main.c
 * 说明: 演示使用输入捕获测频并在 OLED 上显示的示例程序 — 江协科技注释风格
 * 功能要点:
 *  - 初始化 OLED、PWM、输入捕获(IC)
 *  - 在 OLED 的首行显示字符串模板 "Freq:00000Hz"
 *  - 通过 PWM_SetPrescaler 和 PWM_SetCompare1 配置用于测试的方波（便于验证输入捕获）
 *  - 主循环中不断读取 IC_GetFreq() 并把频率写入 OLED 显示
 * 注意事项:
 *  - 示例中使用的数值（如 720-1）基于常见的 72MHz 系统时钟假设，实际工程中请根据 SystemCoreClock 与 APB 时钟配置调整
 *  - IC_GetFreq() 内部使用了一个常数（见 Hardware/IC.c），该常数应与定时器计数器时钟一致，否则会导致显示频率偏差
 * 作者: 江协科技 注释版（仅注释，未改动功能代码）
 */


int main(void)
{
	/* 初始化外设顺序：先显示/串口/IO 等，再开启测量相关定时器，保证测量稳定 */
	OLED_Init();    // 初始化 OLED 显示器
	PWM_Init();     // 初始化 PWM（用于产生被测信号或作为示例信号）
	IC_Init();      // 初始化输入捕获模块（TIM3_CH1 -> PA6）

	/* 在 OLED 上显示固定前缀，后续只更新数值区域 */
	OLED_ShowString(0,0,"Freq:00000Hz");

	/*
	 * 配置用于测试的 PWM：
	 * - PWM_SetPrescaler(720-1) 的含义：如果系统时钟为 72MHz，预分频 720 后得到 100kHz 的定时器时钟（72MHz/720 = 100kHz）
	 *   注：不同平台/时钟树下该值需调整。
	 * - PWM_SetCompare1(50) 将占空比设为 50%（根据 PWM 模块的计数范围）
	 */
	PWM_SetPrescaler(720-1); // Set frequency（示例值，按系统时钟设定）
	PWM_SetCompare1(50);     // Set duty cycle to 50%

	/* 主循环：读取输入捕获得到的频率并显示
	 * OLED_ShowNum(1,6,IC_GetFreq(),5) 在第 2 行第 7 列开始显示 5 位数字
	 */
	while(1)
	{
		OLED_ShowNum(1,6,IC_GetFreq(),5);
	}
}
