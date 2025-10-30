/**
 * 文件：LightSensor.c
 * 功能：光敏传感器接口实现（数字输入）
 * 说明（按江协科技教程风格）：
 *  - 将光敏传感器的数字/开集电极输出接入 PB13，引脚配置为上拉输入
 *  - 提供初始化函数和读取函数。读取函数返回数字电平（0/1），在上层
 *    main 中根据返回值决定是否驱动蜂鸣器。
 * 注意：如果你的光敏传感器输出为模拟（模拟电压），应改用 ADC 采集并
 *       在软件中比较阈值；当前实现仅适用于传感器已在硬件端或外部电路
 *       做过比较输出数字信号的情况。
 */

#include "stm32f10x.h"                  // STM32 外设寄存器与类型定义

/**
 * LightSensor_Init: 配置光敏传感器输入引脚
 *  - 使能 GPIOB 时钟
 *  - 配置 PB13 为上拉输入（GPIO_Mode_IPU），上拉保证空闲时为高电平，
 *    传感器有效时拉低（或相反，取决于传感器硬件）
 *  - 注意：GPIO_Speed 对输入引脚无实际影响，但结构体字段需正确设置
 */
void LightSensor_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;      // 上拉输入
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;         // 使用 PB13 作为光敏传感器输入
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;  // 结构体字段，输入时速度无实际意义
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	/* 可选：清除或设置相关引脚的默认状态。如果使用 PB12 做其他指示，请按需处理 */
	GPIO_SetBits(GPIOB, GPIO_Pin_12);
}

/**
 * LightSensor_Get: 读取传感器当前数字状态
 * 返回值说明（本项目约定）：
 *  - 返回 1 表示检测到“亮”或未被拉低（取决于电路），
 *  - 返回 0 表示检测到“暗”或被拉低。
 * 上层代码（例如 main.c）应根据具体电路解释 0/1 的含义并采取相应动作。
 */
short LightSensor_Get(void)
{
	return GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13);
}
