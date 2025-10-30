/*
 * 文件: main.c
 * 描述: OLED 显示示例程序（注释风格参考：江协科技教程）
 * 功能: 初始化 OLED，并演示显示字符、字符串、十进制/带符号/十六进制/二进制数字
 * 说明: 代码仅用于演示显示函数用法，实际工程中可在 while(1) 中放入动态刷新或按键处理逻辑
 */

#include "stm32f10x.h"    // STM32 标准外设库头文件（包含芯片寄存器和基础类型定义）
#include "Delay.h"        // 延时函数头（如果在显示更新中需要短延时，可使用）
#include "OLED.h"         // OLED 驱动头：提供 OLED_Init / OLED_ShowChar / OLED_ShowString 等接口

/* 全局变量 ---------------------------------------------------------------
 * KeyNum: 示例中声明但未使用的按键计数变量。
 * 说明: 本例以显示函数为主，按键处理在 Key.c/Key.h 中实现（若需要，可在 while 循环中读取并更新 KeyNum）。
 */
short KeyNum;

/*
 * 函数: main
 * 入口: 无（由启动文件调用）
 * 功能: 程序入口 — 初始化 OLED 并在不同坐标显示示例内容
 * 细节说明（按江协科技教程的说明风格）：
 *  - OLED_Init(): 初始化 OLED 硬件、清屏并准备就绪
 *  - OLED_ShowChar(row, col, char): 在指定 (row, col) 位置显示单个 ASCII 字符
 *      · row/col 的具体取值范围取决于 OLED 驱动实现（这里按常见用法，行号/列号从 1 开始）
 *  - OLED_ShowString(row, col, "text"): 从指定位置开始连续显示字符串
 *  - OLED_ShowNum(row, col, num, len): 以十进制显示正数，占位长度为 len（不足时通常左补零或空格，取决于实现）
 *  - OLED_ShowSignedNum(row, col, num, len): 显示带符号的十进制数，len 为显示位数（含符号位或仅数字位视实现而定）
 *  - OLED_ShowHexNum(row, col, value, digits): 以十六进制显示数值，digits 为显示的十六进制位数
 *  - OLED_ShowBinNum(row, col, value, bits): 以二进制显示数值，bits 为显示的二进制位数
 *
 * 注意事项（江协科技教程常提醒的要点）：
 *  - 请确认 OLED 驱动中坐标系的定义（行/列起始索引和最大值），以避免越界访问。
 *  - 显示函数多数不会自动刷新（如果驱动使用缓存，则需显式刷新屏幕），本例假定调用后即可看到结果。
 *  - 在实际使用中，频繁刷新需考虑延时与总线传输开销（如 I2C/SPI）。
 */
int main(void)
{
	/* 初始化 OLED 显示屏 */
	OLED_Init();

	/* 示例 1: 在第 1 行第 1 列显示单个字符 'A' */
	/* 参数说明: (row=1, col=1, 'A') */
	OLED_ShowChar(1, 1, 'A');

	/* 示例 2: 从第 1 行第 3 列开始显示字符串 "HelloWorld" */
	/* 如果列越界，驱动实现可能自动换行或截断，视驱动而定 */
	OLED_ShowString(1, 3, "HelloWorld");

	/* 示例 3: 在第 2 行第 1 列显示无符号十进制数 12345，长度为 5 位 */
	/* 参数 (row, col, number, length)：length 指定显示宽度 */
	OLED_ShowNum(2, 1, 12345, 5);

	/* 示例 4: 在第 2 行第 7 列显示带符号十进制数 -66，显示宽度为 2（视实现是否包含符号） */
	OLED_ShowSignedNum(2, 7, -66, 2);

	/* 示例 5: 在第 3 行第 1 列以十六进制显示 0xAA55，占 4 位十六进制 */
	OLED_ShowHexNum(3, 1, 0xAA55, 4);

	/* 示例 6: 在第 4 行第 1 列以二进制显示 0xAA55，占 16 位二进制 */
	OLED_ShowBinNum(4, 1, 0xAA55, 16);

	/* 主循环: 一般用于处理按键、更新显示或进入低功耗。此处保持空循环，示例静态显示。 */
	while (1)
	{
		/* 若需动态更新：
		 *  - 在此处读取传感器/按键，更新要显示的数值并调用相应的 OLED_Show* 函数
		 *  - 注意避免无谓的频繁刷新，必要时可加入适当延时（例如 Delay_ms(x)）
		 */
	}

}
