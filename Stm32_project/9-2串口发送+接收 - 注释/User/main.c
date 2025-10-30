#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h" // 串口封装头文件，包含初始化与收发函数声明

/*
 * 文件: main.c
 * 描述: 演示串口接收并在 OLED 上显示的示例程序
 * 风格: 江协科技注释风格 - 详细、易懂、面向维护者
 * 说明:
 *  - 程序初始化 OLED 与串口（USART1），在主循环中查询串口接收标志。
 *  - 当有数据到来时，读取数据、回发并在 OLED 上以十六进制显示。
 *  - 采用非阻塞轮询方式（通过 Serial_GetRxFlag 读取并清除接收标志），
 *    因此主循环可以扩展为处理更多任务而不会被串口阻塞。
 */

/* 全局变量: 用于保存从串口接收到的单字节数据 */
uint8_t RxData;

int main(void)
{
	/* 初始化 OLED 显示模块并显示标签提示 */
	OLED_Init();
	OLED_ShowString(1,1,"RxData:");

	/* 初始化串口（USART1）。具体波特率与引脚配置在 Hardware/Serial.c 中实现 */
	Serial_Init();

	/* 主循环：非阻塞方式处理串口接收 */
	while(1)
	{
		/*
		 * 这里使用 Serial 模块提供的接口判断是否有新数据到达。
		 * Serial_GetRxFlag() 返回 1 表示此前中断已将数据存入缓冲并置位。
		 * 该函数会在读取时清除标志，防止重复处理。
		 */
		if (Serial_GetRxFlag() == 1)
		{
			/* 读取串口接收到的数据（单字节） */
			RxData = Serial_GetRxData();

			/* 回发接收到的数据，常用于通信回显或串口调试 */
			Serial_SendByte(RxData);

			/* 在 OLED 上以 2 位十六进制显示接收到的字节值，便于观察 */
			OLED_ShowHexNum(1, 8, RxData, 2);
		}

		/*
		 * 注意：目前是简单轮询方式。如果后续需要更复杂的任务调度，
		 * 建议将接收数据入队或设置更完善的任务状态机来处理。
		 */
	}

}
