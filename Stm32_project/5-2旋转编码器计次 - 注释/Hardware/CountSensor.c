/*
 * CountSensor.c
 * 计数传感器（按钮/开关）示例驱动，江协科技教程风格注释：
 * - 使用 PB14 作为外部中断输入（上拉输入）
 * - 在中断中对事件进行计数，并提供 CountSensor_Get() 读取计数结果
 *
 * 注意：本文件为教学示例，某些做法（如在中断中长延时）仅用于示范消抖，实际工程中应避免。
 */

#include "stm32f10x.h"                  // Device header
#include "Delay.h"                     // 提供 Delay_ms，用于此示例的简易消抖（注意：ISR 中使用延时不推荐）

/* 全局计数器，记录传感器触发次数，初始化为 0 以避免未定义行为 */
short CountSensor_Count = 0;

/* CountSensor_Init
 * - 配置 PB14 为上拉输入
 * - 将 PB14 映射到 EXTI14，并使能上、下沿触发（Rising_Falling）
 * - 配置 NVIC 中断通道 EXTI15_10_IRQn（负责 EXTI10~15）
 *
 * 说明与建议：
 * - 使用上拉输入适合开关接地的场景；若开关接 VCC，改为下拉输入。
 * - EXTI_Trigger_Rising_Falling 对于边沿都感兴趣的场景适用，但更容易受到抖动干扰。
 * - 更稳健的消抖应使用定时器或在主循环中做状态机去抖；在 ISR 内使用较长延时会阻塞其他中断。
 */
void CountSensor_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;       // 上拉输入
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	/* 将 PB14 映射到 EXTI_Line14 */
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource14);
        
	EXTI_InitTypeDef EXTI_InitStructure;
	EXTI_InitStructure.EXTI_Line = EXTI_Line14;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; // 上升/下降沿触发
	EXTI_Init(&EXTI_InitStructure);
    
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn; // EXTI10~15 共用中断向量
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
}

/* CountSensor_Get
 * 返回当前计数值，不会清零（如需增量读取可在读取后清零）
 */
short CountSensor_Get(void)
{
	return CountSensor_Count;
}
    
/* EXTI15_10_IRQHandler
 * 简易的中断处理：检测 EXTI14 触发，延时消抖后增加计数并清中断标志
 * 强烈建议：避免在 ISR 中执行长延时（如 Delay_ms(200)），这会阻塞其他中断或任务。
 * 更好的做法：在 ISR 记录触发时间/状态，然后在主循环或定时器回调中执行消抖逻辑。
 */
void EXTI15_10_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line14) == SET)
	{
		/* 下面的 Delay_ms 用作示例的粗略去抖；生产环境应替换为非阻塞方法 */
		Delay_ms(200);
		CountSensor_Count++;
		EXTI_ClearITPendingBit(EXTI_Line14);
	}

}


