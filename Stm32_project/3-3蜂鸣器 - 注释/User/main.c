/*
 * 文件: main.c
 * 说明: 这是一个演示如何通过 STM32F10x 的 GPIO 控制一个外设（例如蜂鸣器或 LED）的简单示例。
 *       注释风格参考“江协科技教程”：对每一步都进行解释，便于初学者理解硬件与库函数的关系。
 * 假设: 蜂鸣器或指示灯连接到 PB12 引脚（即 GPIOB 的第 12 针）。如果实际硬件不同，请修改对应的引脚宏。
 * 说明要点:
 *  - 在使用 GPIO 之前必须开启对应的外设时钟 (RCC)
 *  - 通过 GPIO_InitTypeDef 配置引脚模式（推挽输出 / 开漏 / 输入等）和速度
 *  - 使用 GPIO_SetBits / GPIO_ResetBits 对引脚输出高电平或低电平
 *  - 简单延时函数 Delay_ms 用于观察 LED 闪烁或蜂鸣器响停的节奏（注意：Delay_ms 通常为阻塞延时）
 */

#include "stm32f10x.h"                  // 设备外设寄存器和标准外设库的头文件
#include "Delay.h"                      // 延时函数的声明（例如 Delay_ms）

int main(void)
{
	/*
	 * 1) 使能 GPIOB 的外设时钟
	 *    STM32 的外设（包括 GPIO 端口）在使用前必须先打开对应的时钟。
	 *    这里调用 RCC_APB2PeriphClockCmd 打开 APB2 总线上 GPIOB 的时钟，参数 ENABLE 表示打开。
	 */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
	/*
	 * 2) 配置 PB12 为推挽输出，50MHz
	 *    GPIO_InitTypeDef 是库中用于描述 GPIO 配置的结构体，常用成员如下：
	 *      GPIO_Pin   : 选择要配置的引脚，例如 GPIO_Pin_12
	 *      GPIO_Mode  : 引脚的工作模式，例如 GPIO_Mode_Out_PP（推挽输出）
	 *      GPIO_Speed : 输出速率，一般选择 2MHz/10MHz/50MHz，根据需要选取（这里用 50MHz，表示引脚能快速切换）
	 *
	 *    推挽输出（Out_PP）适用于驱动 LED 或通过晶体管驱动小型蜂鸣器的场景。
	 */
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;    // 推挽输出
	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_12;         // 选择 PB12
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;   // 选择输出速率（并不是真正的频率，仅限制驱动能力）
	GPIO_Init(GPIOB, &GPIO_InitStructure);              // 将配置写入 GPIOB 外设

	/*
	 * 注意：下面有一段被注释掉的“流水灯”代码，原作者可能用于演示整组引脚循环点亮。
	 * 我们保留它以便参考，但不启用（通过注释）。如果你想把 PA 全部作为输出并实现流水灯，可启用并将引脚改为实际接线。
	 */
	// 以下为流水灯（示例，已注释）
	/*
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All; // 选择 GPIOA 的所有引脚（演示用途）
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	*/
	// 以上为流水灯示例（保持注释状态）

	/* 如果需要在程序一开始就输出一个电平，可以使用 GPIO_WriteBit 或 GPIO_SetBits/GPIO_ResetBits */
	// GPIO_WriteBit(GPIOA, GPIO_Pin_0, Bit_SET);

	/*
	 * 进入主循环：下面的代码通过切换 PB12 的电平来控制外部设备（例如蜂鸣器或 LED）。
	 * GPIO_ResetBits(GPIOx, Pin) 将引脚拉低（输出 0），GPIO_SetBits(GPIOx, Pin) 将引脚拉高（输出 1）。
	 * Delay_ms(n) 会阻塞程序 n 毫秒，使得我们能看到/听到开/关的节奏。
	 */
	while (1)
	{
		// 以下为流水灯的演示代码（注释掉），用于按位轮流写入 GPIOA
		/*
		GPIO_Write(GPIOA, ~0x0001);
		Delay_ms(100);
		GPIO_Write(GPIOA, ~0x0002);
		Delay_ms(100);
		GPIO_Write(GPIOA, ~0x0004);
		Delay_ms(100);
		GPIO_Write(GPIOA, ~0x0008);
		Delay_ms(100);
		GPIO_Write(GPIOA, ~0x0010);
		Delay_ms(100);
		GPIO_Write(GPIOA, ~0x0020);
		Delay_ms(100);
		GPIO_Write(GPIOA, ~0x0040);
		Delay_ms(100);
		GPIO_Write(GPIOA, ~0x0080);
		Delay_ms(10);
		*/

		/*
		 * 下面是实际运行的蜂鸣器 / LED 控制节拍：
		 *  1) 先拉低 PB12（GPIO_ResetBits）并延时 100ms
		 *  2) 再拉高 PB12（GPIO_SetBits）并延时 100ms
		 *  3) 重复两次短促切换后，进行一次较长的延时（700ms）
		 *
		 *  这段代码形成一个短促两声后停顿的节奏（例如“滴——滴——   ”），便于在没有生成方波频率的情况下演示蜂鸣器响停。
		 *  注意：许多蜂鸣器需要方波驱动（即以特定频率切换电平，通常 2kHz ~ 4kHz）才能发出连续音调；本示例只是简单开/关，适用于带有驱动电路或用于指示的蜂鸣器/LED。
		 */
		GPIO_ResetBits(GPIOB, GPIO_Pin_12);  // 把 PB12 拉低（例如使蜂鸣器接通或断开，视电路而定）
		Delay_ms(100);

		GPIO_SetBits(GPIOB, GPIO_Pin_12);    // 把 PB12 拉高
		Delay_ms(100);

		GPIO_ResetBits(GPIOB, GPIO_Pin_12);
		Delay_ms(100);

		GPIO_SetBits(GPIOB, GPIO_Pin_12);
		Delay_ms(700);                       // 较长的停顿
	}
}
