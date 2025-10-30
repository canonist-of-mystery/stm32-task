/*
 * 文件: main.c
 * 说明: 一个非常简单的 STM32F1 示例程序 — 3-2 LED 流水灯
 *       注释风格参考江协科技（面向新手）：每一步都说明目的、原理与注意事项。
 * 硬件连接（示例）：
 *   - 假设 LED 分别连接到 GPIOB 的 PB12、PB13、PB14、PB15
 *   - 注意：LED 的接法决定是否为低电平点亮（下拉导通）或高电平点亮（上拉导通）
 *     本例中代码使用取反 (~0x1000 等)，通常意味着 LED 为共阳（接 VCC），
 *     单端通过拉低（写 0）来点亮；具体请参考你的开发板原理图。
 * 依赖库：使用 ST 的标准外设库（StdPeriph），头文件为 "stm32f10x.h" 等。
 */

#include "stm32f10x.h"    // STM32F10x 外设库主头文件，定义寄存器/外设类型和函数原型
#include "LED.h"         // 用户可能的 LED 封装（本文件未直接调用其中函数，但保留以供扩展）
#include "Delay.h"       // 延时函数头，提供 Delay_ms() 等（软件延时或基于定时器）


int main(void)
{
	/* 1) 打开 GPIOB 的时钟
	 *    STM32 的外设在使用前必须使能对应总线的时钟，否则对寄存器写入无效。
	 *    GPIOB 属于 APB2 总线，所以使用 RCC_APB2PeriphClockCmd。
	 */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
	/* 2) 配置 PBx 为推挽输出，输出速度 50MHz
	 *    - GPIO_Mode_Out_PP: 推挽输出（Push-Pull），常用于驱动 LED 或其他数字输出
	 *    - GPIO_Pin_All: 这里把整个端口都配置为输出（可以按位选择具体引脚）
	 *    - GPIO_Speed_50MHz: 输出切换速率，与上升/下降沿驱动能力相关
	 * 说明：如果你只用 PB12-PB15，可以将 GPIO_Pin 改为 GPIO_Pin_12 | GPIO_Pin_13 | ...
	 */
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_All;      // 建议新手只打开需要的引脚，避免影响其它外设
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
    
	/* 3) 主循环：按顺序点亮 PB12->PB13->PB14->PB15
	 *    原代码使用 GPIO_Write(GPIOB, ~0x1000) 之类的方式直接写整端口输出寄存器（ODR），
	 *    这里逐行说明位掩码含义与 ~ 取反的原因：
	 *      - 0x1000 表示二进制的第 12 位（对应 PB12），依次 0x2000->PB13, 0x4000->PB14, 0x8000->PB15
	 *      - ~0x1000 是对整 16/32 位取反（取决于寄存器宽度），这样其他位会被设置为 1
	 *    推荐做法（更安全、可读）：使用 GPIO_SetBits / GPIO_ResetBits 或按位写入，而不是覆盖整端口，
	 *    但为了保持与原代码行为一致，这里仅添加注释说明其意图和潜在风险。
	 */

	while (1)
	{
		/* 点亮 PB12：写入 ~0x1000
		 * 解释：如果 LED 为低电平点亮（共阳），则把对应位写 0 即可点亮。
		 * GPIO_Write 会直接把 ODR (输出数据寄存器) 整个值设置为传入值，
		 * 因此使用 ~0x1000 会把 PB12 位置 0（点亮），而其它位置 1（不一定是安全的——可能影响其他引脚）。
		 */
		GPIO_Write(GPIOB, ~0x1000);
		Delay_ms(500);   // 延时 500 毫秒，保持当前 LED 状态

		/* 点亮 PB13 */
		GPIO_Write(GPIOB, ~0x2000);
		Delay_ms(500);

		/* 点亮 PB14 */
		GPIO_Write(GPIOB, ~0x4000);
		Delay_ms(500);

		/* 点亮 PB15，速度稍短，模仿教程中的一个小变化 */
		GPIO_Write(GPIOB, ~0x8000);
		Delay_ms(100);
	}
}

/* 额外说明（给新手的提示）
 * - 推荐修改：将 GPIO_Write 替换成按位操作，例如：
 *     GPIO_ResetBits(GPIOB, GPIO_Pin_12); // 把 PB12 拉低
 *     GPIO_SetBits(GPIOB, GPIO_Pin_12);   // 把 PB12 拉高
 *   这样不会影响端口上的其它引脚，也更安全。
 * - Delay_ms 的实现若是基于循环空转（软件延时），在不同优化等级下不精确；
 *   建议用定时器中断或 SysTick 来做更精确的延时/节拍。
 * - 编写前请确认开发板上 LED 的实际接法（共阳/共阴），以确定电平意义。
 */
