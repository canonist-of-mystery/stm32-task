// 包含芯片相关的头文件：定义外设寄存器、数据结构和库函数的声明
// stm32f10x.h 是 ST 官方标准外设库的顶层头文件（对 STM32F1 系列）
#include "stm32f10x.h"                  // 设备头文件，包含外设寄存器定义与库声明

// 主函数：程序从这里开始执行
int main(void)
{
	// 第一步：开启 GPIOC 的时钟。STM32 的外设在使用前必须先打开对应时钟。
	// RCC_APB2PeriphClockCmd 是库函数，用于使能或失能 APB2 总线上某个外设的时钟。
	// 这里使能 GPIOC（RCC_APB2Periph_GPIOC），ENABLE 表示打开时钟。
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE); // 开启 GPIOC 时钟

	// 第二步：定义并配置 GPIO 初始化结构体。
	// GPIO_InitTypeDef 是库中用于设置 GPIO 模式、引脚和速率的结构体类型。
	GPIO_InitTypeDef GPIO_Initstructure; // 声明一个 GPIO 初始化结构体变量

	// 配置 GPIOC 引脚的工作模式：推挽输出 (Push-Pull)
	// GPIO_Mode_Out_PP 表示普通推挽输出，适用于驱动 LED 或外部负载。
	GPIO_Initstructure.GPIO_Mode=GPIO_Mode_Out_PP; // 设置为推挽输出

	// 选择要配置的引脚，这里是 PC13（通常蓝色/绿色板子上的用户 LED 在 PC13）
	GPIO_Initstructure.GPIO_Pin=GPIO_Pin_13; // 选择引脚：GPIOC pin 13

	// 设置输出速率为 50MHz。注意：速率并不是 CPU 主频，而是 GPIO 驱动能力选项。
	// 对 LED 这类慢速设备，50MHz 是常用的默认值；也可设置为 10MHz 或 2MHz 来降低功耗。
	GPIO_Initstructure.GPIO_Speed=GPIO_Speed_50MHz; // 输出速率选择

	// 调用初始化函数，将上面填写的参数应用到 GPIOC
	// 第一个参数是端口 (GPIOC)，第二个参数是结构体的地址
	GPIO_Init(GPIOC,&GPIO_Initstructure); // 初始化 GPIOC 的 pin13

	// 将 PC13 输出置位（逻辑 1）
	// 注意：很多 STM32 开发板的 LED 是低电平点亮（接到 VCC 通过电阻，LED 到 MCU），
	// 所以写 1 时 LED 可能是熄灭，写 0 时 LED 可能点亮。具体取决于硬件连接方式。
	GPIO_SetBits(GPIOC,GPIO_Pin_13); // 将 PC13 拉高

	// 如果想把 PC13 拉低可以使用下面的函数（被注释掉）
	// GPIO_ResetBits(GPIOC,GPIO_Pin_13); // 将 PC13 拉低（把注释去掉即可使用）

	// 主循环：嵌入式程序通常在这里循环运行，等待中断或执行任务。
	// 当前示例将保持空循环，用户可以在这里加入翻转 LED、延时或其他逻辑。
	while(1)
	{
		// 在这里放用户代码，例如：
		// GPIO_ResetBits(GPIOC,GPIO_Pin_13); // 点亮 LED（如果 LED 是低电平点亮）
		// delay_ms(500);
		// GPIO_SetBits(GPIOC,GPIO_Pin_13); // 熄灭 LED
		// delay_ms(500);
		
		// 当前示例保持空循环，避免跑到主函数外
	}

}
