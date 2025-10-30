/*
 * Encoder.c
 * 旋转编码器驱动（简明注释，江协科技教程风格）
 * 功能概要：
 * - 初始化用于读取编码器的 GPIO 与外部中断（EXTI）
 * - 在中断中根据相位关系更新全局计数 Encoder_Count
 * - 提供 Encoder_Get() 接口返回自上次读取以来的增量并清零计数
 */

#include "stm32f10x.h"                  // 器件头：寄存器、外设库类型定义

/* 全局计数变量说明：
 * - Encoder_Count 保存自上次读取后中断累计的增量（可正可负）
 * - 在读取后由 Encoder_Get 清零，以便实现增量式读取
 * - 这里初始化为 0，避免未定义的初值问题
 * - 若期望长期累计位置，可改用 int32_t 并提供不清零的读取接口
 */
short Encoder_Count = 0;

/* Encoder_Init
 * 作用：配置 PB0/PB1 为上拉输入，并把它们映射为外部中断线（EXTI0 / EXTI1）
 * 要点说明（逐步解释，便于初学者理解）：
 * 1. 开时钟：先使能 GPIOB 与 AFIO 时钟，AFIO 用于引脚到 EXTI 的映射
 * 2. 配置 GPIO：将 PB0、PB1 设置为上拉输入（GPIO_Mode_IPU），这对于无源编码器常用
 * 3. 连接 EXTI：GPIO_EXTILineConfig 将 GPIOB 的引脚映射到 EXTI0/EXTI1
 * 4. 配置 EXTI：设置触发为下降沿（Falling），使能 EXTI 线路
 * 5. 配置 NVIC：为 EXTI0 和 EXTI1 注册中断并设置优先级
 *
 * 注意与改进：
 * - 本示例使用下降沿触发，实际编码器的相位与接线决定方向判定逻辑；
 * - 若编码器有接地反弹或噪声，应在中断或硬件层加入消抖措施；
 * - EXTI_InitStructure.EXTI_Line 可以单独配置每条线（示例将两条线同时设置，具体库实现允许这样做）。
 */
void Encoder_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;                 // 上拉输入
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;        // PB0, PB1
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;             // 速度设置（输入时影响不大）
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	/* 将 PB0 -> EXTI_Line0, PB1 -> EXTI_Line1 */
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource0);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource1);

	/* EXTI 配置：本例把两条线都启用为下降沿中断 */
	EXTI_InitTypeDef EXTI_InitStructure;
	EXTI_InitStructure.EXTI_Line = EXTI_Line0 | EXTI_Line1;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init(&EXTI_InitStructure);

	/* NVIC 配置：设置中断优先级并使能中断 */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = EXTI0_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);

	NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&NVIC_InitStructure);
}


/* Encoder_Get
 * 返回值：short 型，表示自上次调用以来的累计增量
 * 行为：把当前的 Encoder_Count 值读出并清零，适合在主循环中以增量方式处理编码器事件
 * 教学提示：如果需要持续累计位置，请改用读取而不清零的接口，或提供两个接口：GetDelta 和 GetPosition
 */
short Encoder_Get(void)
{
	short Temp;
	Temp = Encoder_Count;    // 读取当前累计值
	Encoder_Count = 0;      // 读取后清零，交给调用者处理增量
	return Temp;
}


/* EXTI0_IRQHandler 与 EXTI1_IRQHandler
 * 这是外部中断服务函数：当 PB0 或 PB1 出现下降沿时触发。
 * 计数逻辑（常见简单实现）：通过读取另一个相位引脚的电平来判断方向（A/B 相位判定法）
 * - 在 EXTI0 中，若 PB1 为低电平则认为方向为 -1（逆时针），反之可为 +1（此处只使用下降沿+相位判断）
 * - 在 EXTI1 中，若 PB0 为低电平则认为方向为 +1（顺时针）
 *
 * 注意事项与改进建议：
 * - 该方法简单易懂，但对毛刺敏感，建议在中断内简单去抖或在硬件上增加 RC 滤波；
 * - 另一个更稳健的解决方案是使用定时器捕获或专用编码器接口（如果硬件支持）；
 * - 中断处理要尽量短小，避免在中断中做复杂计算或大量显示操作。
 */
void EXTI0_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line0) == SET)
	{
		/* PB1 的状态决定方向：如果 PB1 为低，认为方向为 -1 */
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0)
		{
			Encoder_Count--;
		}
		/* 清除中断挂起位，结束中断 */
		EXTI_ClearITPendingBit(EXTI_Line0);
	}
}

void EXTI1_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line1) == SET)
	{
		/* PB0 的状态决定方向：如果 PB0 为低，认为方向为 +1 */
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) == 0)
		{
			Encoder_Count++;
		}

		EXTI_ClearITPendingBit(EXTI_Line1);
	}
}

