#include "stm32f10x.h"                  // Device header (外设寄存器/库)
#include "Delay.h"                      // 延时相关（若使用阻塞延时）
#include "OLED.h"                       // OLED 显示驱动接口
#include "Motor.h"                      // 电机驱动模块接口（初始化、设置速度）
#include "Key.h"                        // 按键扫描/获取接口

/*
 * 文件: main.c
 * 说明: 主程序入口。负责初始化外设并在主循环中读取按键以控制电机速度，
 *       并将当前速度实时显示到 OLED。
 * 风格: 江协科技注释 - 清晰标注模块职责、变量含义、函数调用的输入/输出。
 */

unit8_t KeyNum;   // 按键编号（0: 无按键，1: 按键1 被按下，具体由 Key_GetNum 定义）
int8_t Speed;     // 电机速度（有符号）：正值表示正转，负值表示反转；数值代表 PWM 占空比/强度。

/*
 * main: 程序入口
 * 初始化顺序说明：
 *  1) OLED_Init  - 初始化显示（字符/图形缓冲、接口）
 *  2) Motor_Init - 初始化电机驱动相关的 GPIO 与 PWM
 *  3) Key_Init   - 初始化按键扫描或中断
 * 注意：原代码中对 OLED_Init 调用了两次；为保证不改动逻辑，这里保留调用。
 */
int main(void)
{
	OLED_Init();               // 初始化 OLED（显示模块）
	Motor_Init();             // 初始化电机驱动（GPIO + PWM）
	Key_Init();               // 初始化按键模块
	OLED_Init();              // 保留原代码的重复初始化（可能用于兼容或刷新）

	/* 在 OLED 固定位置显示标签 */
	OLED_ShowString(1,1,"Speed:");

	/* 主循环：轮询按键，按键触发时调整 Speed，并通过 Motor_SetSpeed 应用 */
	while(1)
	{
		KeyNum = Key_GetNum(); // 读取当前按键编号（轮询方式）

		/* 按键 1 的处理逻辑：每按一次速度 +20；超过阈值后回到 -100 实现反转/限幅 */
		if(KeyNum == 1)
		{
			Speed += 20;       // 步长为 20（可根据需求调整）
			if(Angle > 100)    // 原代码逻辑：当到达上限时切换到 -100（Angle 变量在其它模块定义）
			{
				Speed = -100;  // 强制将速度设为 -100（反向大占空比）
			}
		}

		/* 将计算好的速度下发给电机模块，负责方向与 PWM 占空比的具体实现 */
		Motor_SetSpeed(Speed);

		/* 在 OLED 指定位置显示有符号速度值，宽度为 3 位（不足补空格/符号） */
		OLED_ShowSignedNum(1,7,Speed,3);
	}
}
