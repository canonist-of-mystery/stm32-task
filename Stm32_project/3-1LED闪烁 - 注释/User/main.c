#include "stm32f10x.h"                  // 设备头文件，包含对 STM32 标准外设库的类型和函数声明
#include "Delay.h"                      // Delay_ms 等延时函数声明（通常由教程提供的延时模块实现）

/*
 * main.c
 * 说明（面向新手）：
 *  这个例程实现最简单的 LED 闪烁（占空比 50%）：
 *  - 使用 GPIOA 的 Pin 0（PA0）作为输出口，驱动一个 LED（板上或外接）。
 *  - 通过开启 GPIOA 的外设时钟、配置 GPIO 引脚为推挽输出并设置速度，最后在主循环中交替置位/复位引脚。
 *
 *  学习要点：
 *  - 必须先开启对应外设的时钟（RCC），否则对该外设的寄存器写操作没有效果。
 *  - GPIO 的模式（推挽/开漏/输入）决定了引脚的行为特性。
 *  - GPIO 的速度设置影响引脚切换的驱动能力（通常对 LED 来说影响不大，但对高速信号很重要）。
 */

int main(void)
{
	/*
	 * 1) 打开 GPIOA 的外设时钟
	 *   - STM32 的外设（GPIO、USART、TIM 等）都有对应的时钟线，默认是关闭的。
	 *   - 这里调用标准库函数 RCC_APB2PeriphClockCmd 打开 APB2 总线上 GPIOA 的时钟。
	 *   - 参数说明：RCC_APB2Periph_GPIOA 表示 GPIOA；ENABLE 表示使能（打开）时钟。
	 *
	 *   如果不打开时钟，后续对 GPIOA 的寄存器配置（如 MODER、OTYPER 等）将不起作用。
	 */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	/*
	 * 2) 配置 GPIO 引脚参数
	 *    STM32 标准外设库使用一个结构体 GPIO_InitTypeDef 来描述同一次初始化中要设置的属性。
	 *    常用字段：
	 *      - GPIO_Pin: 要配置的引脚（可以按位或，例如 GPIO_Pin_0 | GPIO_Pin_1）
	 *      - GPIO_Mode: 引脚模式（输入/输出/复用/模拟等）
	 *      - GPIO_Speed: 输出速度（2MHz/10MHz/50MHz），这里选 50MHz 表示最高驱动能力。
	 *
	 *    本例中我们把 PA0 设为通用推挽输出（GPIO_Mode_Out_PP），适合直接驱动 LED。
	 */
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   // 推挽输出（Push-Pull）
	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_0;         // 选择 PA0
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;  // 输出速度（影响上升/下降时间和驱动能力）
	GPIO_Init(GPIOA, &GPIO_InitStructure);             // 应用配置到 GPIOA

	/*
	 * 可选：先把引脚置为 1（高电平）或 0（低电平）作为初始状态。下面这一行是示例（被注释掉）。
	 * 通常建议使用库中定义好的常量 Bit_SET / Bit_RESET，而不是直接用 (BitAction)0/1。
	 */
	// GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_SET); // 将 PA0 设置为高电平（LED 亮或灭取决于接法）

	/*
	 * 主循环：交替写入引脚高/低并延时
	 * - GPIO_WriteBit 第一个参数是端口（GPIOA），第二个参数是引脚（GPIO_Pin_0），第三个参数是动作 (BitAction)
	 *   常用的动作为 Bit_SET（置位，引脚输出高电平）和 Bit_RESET（复位，输出低电平）。
	 * - 本例中代码写成 (BitAction)0 和 (BitAction)1，功能上等同于 Bit_RESET/Bit_SET，但可读性较差，
	 *   建议使用 Bit_RESET/Bit_SET 常量以便初学者更容易理解。
	 * - Delay_ms(500) 会等待 500 毫秒；Delay 模块的实现可能使用了定时器或简单空循环，取决于 Delay.c 的实现。
	 */
	while (1)
	{
	/* 将 PA0 拉低（Bit_RESET），通常会根据 LED 的接法使 LED 亮或灭，请根据硬件连接判断 */
	GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_RESET); // 使用库常量，清晰可读
		Delay_ms(500); // 延时 500 毫秒

		/* 将 PA0 拉高（Bit_SET） */
	GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_SET); // 使用库常量，清晰可读
		Delay_ms(500); // 延时 500 毫秒
	}
}
