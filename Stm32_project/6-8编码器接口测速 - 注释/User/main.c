#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "Encoder.h"

/*
 * 文件: main.c
 * 风格: 江协科技 - 详细易懂注释
 *
 * 功能概述：
 *  本程序作为演示示例，用 TIM3 做编码器接口采集脉冲，使用 TIM2 定时中断周期性
 *  读取编码器计数并将结果显示在 OLED 屏上。
 *
 * 运行要点：
 *  - 主函数只负责初始化外设并在主循环中显示 Speed（由中断更新）。
 *  - TIM2 中断函数负责读取编码器计数（Encoder_Get），并清除中断标志位。
 *
 * 设计提醒（供维护人员参考）：
 *  - Speed 为 int16_t，编码器脉冲数若超过范围需调整采样周期或使用更大数据类型。
 *  - 如果发现抖动或抖动较大，可在硬件上加滤波或在 Encoder.c 调整输入捕获滤波器。
 */

int16_t Speed;
int main(void)
{
	/* 初始化 OLED 显示模块 */
	OLED_Init();
	/* 初始化编码器接口（TIM3），配置计数方向/滤波等 */
	Encoder_Init();
	/* 初始化定时器（TIM2），使能周期中断用于读取速度/计数 */
	Timer_Init();

	/* 在屏幕上显示固定标签，数值在主循环中实时刷新 */
	OLED_ShowString(1,7,"Speed:");

	/* 主循环：持续刷新 Speed 的显示
	 * 注意：主循环不要在这里做耗时阻塞操作，否则可能影响显示刷新响应。
	 */
	while(1)
	{
		OLED_ShowSignedNum(1,5,Speed,5);
	}
}

/*
 * TIM2 更新中断服务函数：
 * - 在定时器到期时（例如每 100ms）被调用
 * - 从编码器读取计数（Encoder_Get 返回并清零计数以便下个周期累加）
 * - 将读取到的计数赋给全局变量 Speed，供主循环显示
 */
void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET)
	{
		/* 读取编码器的脉冲计数（单位周期内的脉冲数） */
		Speed=Encoder_Get();
		/* 清除更新中断挂起位，允许下一次中断触发 */
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}
}
