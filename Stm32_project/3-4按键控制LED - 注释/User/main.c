// main.c
// 本程序为最小按键控制 LED 示例，基于 STM32F10x 标准库。
// 功能说明（按江协科技教程的说明风格）：
// - 初始化 LED 所在的 GPIO（PA1、PA2）为推挽输出
// - 初始化按键所在的 GPIO（PB1、PB11）为上拉输入
// - 在主循环中扫描按键按下事件，按键 1 切换 LED1，按键 2 切换 LED2
// 注：按键函数包含简单防抖（Delay_ms）和按键松开等待，避免连发。

#include "stm32f10x.h"                  // STM32 设备外设寄存器和类型定义
#include "Delay.h"                      // 延时函数声明（Delay_ms）
#include "LED.h"                        // LED 控制函数声明
#include "Key.h"                        // 按键扫描函数声明

// 存放按键编号的全局变量，Key_GetNum 返回值：0=无按键，1=按键1，2=按键2
// 使用 short 节省空间；在此程序中仅作简单标识使用
short KeyNum;

// 程序入口
int main(void)
{
	// 先初始化硬件外设：LED 与按键
	// LED_Init() 负责配置 GPIOA 的 PA1、PA2 为推挽输出并默认置位（LED 熄灭，视电路而定）
	// Key_Init() 负责配置 GPIOB 的 PB1、PB11 为上拉输入，供按键检测使用
	LED_Init();
	Key_Init();

	// 主循环：轮询按键状态并做对应处理（按键触发后进行切换）
	// 这是最简单的程序架构，适合入门理解（中断方式可提高效率，适用于更复杂场景）
	while(1)
	{
		// 读取按键编号（含防抖和按键释放等待）
		KeyNum = Key_GetNum();

		// 根据按键编号调用相应的 LED 切换函数
		// 注意：LED1_Turn/LED2_Turn 内部通过读取输出电平实现翻转操作
		if (KeyNum == 1)
		{
			LED1_Turn();
		}
		if (KeyNum == 2)
		{
			LED2_Turn();
		}
	}
}
