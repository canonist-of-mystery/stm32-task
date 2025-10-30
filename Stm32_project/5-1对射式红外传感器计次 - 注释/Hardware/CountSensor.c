/*
 * 文件: CountSensor.c
 * 描述: 对射/反射计数传感器驱动（示例）
 * 风格: 按“江协科技教程”风格注释，逐步解释初始化、外部中断与读取接口。
 * 说明: 该模块通过外部中断（EXTI14）检测传感器脉冲并累加到全局变量 CountSensor_Count。
 */

#include "stm32f10x.h"                  // STM32 外设寄存器定义
#include "Delay.h"                      // 简单延时（用于按键/传感器消抖）

/* 全局计数变量
 * short 类型足以应对小型计数项目；若计数可能非常大，请改用 int32_t 或 uint32_t。
 */
short CountSensor_Count;

/*
 * 函数: CountSensor_Init
 * -----------------------
 * 初始化步骤（按顺序说明）：
 *  1) 使能 GPIOB 和 AFIO 时钟。
 *  2) 配置 PB14 为输入下拉（GPIO_Mode_IPD），若传感器为上拉输出则请改为上拉输入。
 *  3) 将 PB14 连接到外部中断线 EXTI_Line14。
 *  4) 配置 EXTI_Line14 为下降沿触发中断（EXTI_Trigger_Falling）。
 *  5) 配置 NVIC 中断组与 EXTI15_10 中断优先级并使能中断。
 *
 * 注意：消抖策略在中断处理函数中以简单延时实现（低成本但占用 CPU），更稳妥的方式是使用定时器或滤波计数。
 */
void CountSensor_Init(void)
{
	/* 1. 使能时钟：GPIOB 与 AFIO（外部中断复用） */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);

	/* 2. 配置 PB14 为输入下拉 */
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD; /* 输入下拉 */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	/* 3. 将 PB14 连接到 EXTI14 */
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource14);

	/* 4. 配置 EXTI14 为下降沿触发的中断 */
	EXTI_InitTypeDef EXTI_InitStructure;
	EXTI_InitStructure.EXTI_Line = EXTI_Line14;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling; /* 下降沿触发 */
	EXTI_Init(&EXTI_InitStructure);

	/* 5. 配置 NVIC：EXTI15_10 中断包含 10~15 号线，这里设置优先级并使能 */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
}


/*
 * 函数: CountSensor_Get
 * ---------------------
 * 返回当前计数值（短整型）。
 * 说明：该函数不做并发保护，如果在中断与主程序间存在数据竞争，建议在读取前临时禁用中断或使用原子变量。
 */
short CountSensor_Get(void)
{
	return CountSensor_Count;
}


/*
 * 中断服务程序：EXTI15_10_IRQHandler
 * ----------------------------------
 * 当 EXTI_Line14 触发时进入该中断。这里使用简单的延时消抖（Delay_ms），然后计数++ 并清楚中断标志。
 * 注意：Delay_ms 会阻塞中断处理，若系统对实时性要求高，请采用去抖定时器或在中断中记录时间戳/标志量，由主循环或定时器处理。
 */
void EXTI15_10_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line14) == SET)
	{
		/* 简单消抖：延时后再确认，此处为 200ms，大幅降低抖动误判但会延长中断占用时间 */
		Delay_ms(200);
		CountSensor_Count++;
		EXTI_ClearITPendingBit(EXTI_Line14);
	}
}


/*
 * 下面保留了若干历史实现注释（不同消抖/判定方法），以便学习对比。生产代码可删除这些注释块。
 */
/*
void EXTI15_10_IRQHandler(void)
{
		if(EXTI_GetITStatus(EXTI_Line14)!=RESET)
	{
		Delay_ms(20);

	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14)==SET)
	{
		Delay_ms(100);
		CountSensor_Count++;
		EXTI_ClearITPendingBit(EXTI_Line14);
	}


}
*/

/*
if(EXTI_GetITStatus(EXTI_Line14)!=RESET)
	{
		Delay_ms(20);

	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14)==0)
	{
		Delay_ms(200);
		CountSensor_Count++;
		EXTI_ClearITPendingBit(EXTI_Line14);
	}

	}
    
*/
