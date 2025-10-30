#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Servo.h"
#include "Key.h"

/*
 * main.c - 演示程序（江协科技风格注释）
 * 说明：
 * - 本例展示了按键控制舵机角度并在 OLED 上显示角度的最小示例。
 * - 代码尽量保持简洁，真实项目中应添加按键去抖、错误处理和边界检查。
 *
 * 关键点速览：
 * - `Key_GetNum()`：读取按键状态，返回值为按键编号（本工程按键模块约定按键按下时返回 1）。
 * - 每次检测到按键编号为 1 时，将角度增加 30°，超出 180° 时回到 0°（形成 0,30,60,...,180,0 的循环）。
 * - 使用 `Servo_SetAngle(Angle)` 将角度发送到舵机；`OLED_ShowNum` 在显示屏上显示当前角度。
 *
 * 注意（源码未修改，仅在此注释中说明）：
 * - 代码中声明了 `unit8_t KeyNum;`，这看起来像是 `uint8_t` 的笔误；若编译器未定义 `unit8_t` 会报错。
 *   本次按要求不修改源码，仅添加注释；建议后续把它改为标准的 `uint8_t`。
 * - 变量 `Angle` 在声明处未显式初始化，第一次进入主循环前其值是未定义的。
 *   建议初始化为 0.0f（例如：float Angle = 0;），这里为了保持原代码不变仅作说明。
 * - 按键读取函数 `Key_GetNum()` 的实现未知，可能已经包含去抖与按键状态机。如果没有，需要自行在 `Key.c` 中实现。
 */

unit8_t KeyNum; // 按键编号（建议将来改为 uint8_t）
float Angle;    // 当前目标角度（单位：度），建议初始化为 0

int main(void)
{
	// OLED 初始化：用于显示文字和数值
	OLED_Init();

	// 舵机 PWM 初始化（在 Servo_Init 内部调用 PWM_Init）
	Servo_Init(); // 初始化舵机使用的 PWM 硬件

	// 按键模块初始化，准备读取按键事件
	Key_Init();

	// 重新初始化 OLED（有时驱动需要重复初始化，这里保留原调用顺序）
	OLED_Init();

	// 在 OLED 上显示标签，(1,1) 是文本起始坐标（行,列）
	OLED_ShowString(1,1,"Angle:");

	// 主循环：读取按键 -> 更新角度 -> 输出到舵机 -> 在 OLED 更新显示
	while(1)
	{
		// 读取按键编号
		KeyNum = Key_GetNum();
		// 如果按键编号为 1（代表某个按键被按下），则角度增加 30°
		if(KeyNum == 1)
		{
			Angle += 30; // 步进 30 度
			// 到达或超过 180° 后回到 0°，形成循环轨迹
			if(Angle > 180) // 到 180 变回 0
			{
				Angle = 0;
			}
		}
		// 将目标角度传给舵机驱动
		Servo_SetAngle(Angle); // 输入角度即可，底层会转换为脉宽

		// 在 OLED 指定位置显示角度数值：(1,7) 是坐标, 3 表示显示宽度/位数
		// 注意：OLED_ShowNum 接口的参数含义以具体实现为准（整数/浮点显示差异）
		OLED_ShowNum(1,7,Angle,3); // OLED 屏幕显示
	}
}
