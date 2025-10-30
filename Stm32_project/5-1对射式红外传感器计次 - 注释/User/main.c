/*
 * 文件: main.c
 * 描述: 主程序入口（示例）
 * 风格: 注释按“江协科技教程”风格撰写，力求逐步、清晰、易懂。
 * 说明: 该示例展示如何初始化 OLED 与计数传感器，并在屏幕上实时显示计数值。
 * 小贴士: 本文件只含示例主循环逻辑，实际项目中请在 Init 函数内配置必要的中断和时钟。
 */

#include "stm32f10x.h"    // STM32 外设寄存器定义（由 ST 官方固件库提供）
#include "Delay.h"        // 延时函数（若使用阻塞延时请注意影响实时性）
#include "OLED.h"         // OLED 显示驱动（封装了 OLED_Init / OLED_ShowString / OLED_ShowNum 等）
#include "CountSensor.h"  // 计数传感器接口（封装了 CountSensor_Init / CountSensor_Get 等）


/*
 * 函数: main
 * -----------------
 * 程序入口。
 * 步骤说明（江协科技风格：按步骤讲解）:
 *  1) 调用 OLED_Init() 初始化 OLED 显示模块（包括 SPI/I2C、GPIO、屏幕清屏等）。
 *  2) 调用 CountSensor_Init() 初始化计数传感器（配置外部中断或定时器输入捕获，视实现而定）。
 *  3) 在屏幕固定位置显示标签 "Count:"，随后在主循环中不断读取计数并更新显示位置。
 *
 * 注意事项:
 *  - 本示例的主循环使用阻塞式显示更新（OLED_ShowNum），如果 CountSensor_Get() 是实时中断更新的
 *    计数读取函数，此方案是可行的；但若要实现更复杂的任务，应使用 RTOS 或定时刷新机制避免占用过多 CPU。
 *  - OLED_ShowNum 的参数含义（以本项目驱动为例）:
 *      OLED_ShowNum(row, col, number, length)
 *      row   : 行（以 1 为起始）
 *      col   : 列（以 1 为起始），这里表示字符起始列
 *      number: 要显示的数值
 *      length: 固定显示位数（不足时通常左侧补 0 或空格，取决于驱动实现）
 */
int main(void)
{
	/* 1. OLED 初始化：配置显示控制接口并清屏 */
	OLED_Init();

	/* 2. 计数传感器初始化：通常配置外部中断/定时器以检测传感器脉冲 */
	CountSensor_Init();

	/* 在屏幕固定位置写入标签，提示后续数字是计数值 */
	OLED_ShowString(1, 1, "Count:");

	/* 主循环：简单示例中不断刷新计数值到屏幕。
	 * 请注意：如果显示操作较慢或 CountSensor_Get() 有阻塞，界面刷新频率会受影响。
	 */
	while (1)
	{
		/* 读取当前计数并显示。
		 * 这里示例用 5 位宽度显示计数，超出范围时显示效果取决于 OLED_ShowNum 实现（可能截断）。
		 */
		OLED_ShowNum(1, 7, CountSensor_Get(), 5);
	}

	/* 虽然 main 在嵌入式通常不会返回，但保持规范写法 */
	// return 0; // not reached
}
