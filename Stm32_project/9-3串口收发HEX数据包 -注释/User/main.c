/*
 * 文件: User/main.c
 * 描述: 演示串口接收并在 OLED 上显示十六进制数据的主程序
 * 风格: 江协科技风格注释 — 清晰说明每一步的用途与可替代实现
 * 硬件连接说明:
 *   - OLED: 按项目中 OLED 驱动使用的引脚连接
 *   - 串口: 使用 Serial.c 中配置的 USART1 (PA9 TX, PA10 RX)
 * 程序行为:
 *   - 初始化 OLED 并在屏幕显示 "RxData:"
 *   - 初始化串口（中断方式接收）
 *   - 主循环中轮询 Serial_GetRxFlag，若有数据则：
 *       1) 读取数据（Serial_GetRxData）
 *       2) 原样回发（Serial_SendByte）作为回显
 *       3) 在 OLED 上以十六进制显示接收到的字节
 */

#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"

/* 说明: 存放接收到的字节，值域 0-255 */
uint8_t RxData;

int main(void)
{
	/* 初始化 OLED 显示模块并打印固定提示 */
	OLED_Init();
	OLED_ShowString(1,1,"RxData:");

	/* 初始化串口（使用 Hardware/Serial.c 中的 Serial_Init）
	 * Serial_Init 已启用 USART1 的接收中断，接收的数据会由中断写入 Serial_RxData 并设置标志
	 */
	Serial_Init();

	while(1)
	{
		/* 可选的轮询实现（注释掉的是直接轮询 USART 标志位）
		 * 如果不使用中断，可以开启下面的代码块来直接轮询硬件寄存器。
		 * 推荐使用中断方式（当前实现），因为它更节能且不会阻塞主循环。
		 */
		// if (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) ==SET) // 检测是否接收到数据
		// {
		//     RxData = USART_ReceiveData(USART1); // 读取接收到的数据
		//     OLED_ShowHexNum(1, 1, RxData, 2); // 在OLED上显示接收到的数据
		// }

		/* 中断驱动式接收：通过 Serial_GetRxFlag 判断是否有新数据
		 * Serial_GetRxFlag 返回 1 时会自动清除内部标志（避免重复读）
		 */
		if (Serial_GetRxFlag()==1) // 检测是否接收到数据
		{
			RxData = Serial_GetRxData(); // 读取接收到的数据（最近一次接收的字节）
			Serial_SendByte(RxData); // 回发接收到的数据（串口回显，便于上位机查看）
			OLED_ShowHexNum(1, 8, RxData, 2); // 在OLED上显示接收到的数据（十六进制，宽度 2）
		}
	}
}
