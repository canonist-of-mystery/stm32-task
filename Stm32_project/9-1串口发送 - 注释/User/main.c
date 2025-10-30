#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
/*
 * 文件: main.c
 * 说明: 演示串口发送的最小示例（江协科技风格注释）
 * 主要流程:
 *  1. 初始化显示设备（OLED，示例中并未在此演示显示输出）
 *  2. 初始化串口（Serial_Init），此处实现仅启用了 USART1 的发送
 *  3. 使用 Serial_SendByte / Serial_SendString 演示发送数据；同样 printf 已被重定向
 */

short KeyNum;  // 全局按键计数（项目示例中的占位符）

int main(void)
{
	/* OLED 初始化，通常用于调试信息显示（本例未调用显示函数） */
	OLED_Init();

	/* 串口初始化：配置 PA9 为 TX 并启用 USART1 */
	Serial_Init();

	/* 发送单字节示例：发送 ASCII 'A'（0x41） */
	Serial_SendByte(0x41);

	/*
	 * 发送字符串示例：
	 * - 这里演示先用 sprintf 格式化到本地缓冲区再调用 Serial_SendString 发送。
	 * - 项目中也可以直接使用 printf 进行输出，因为 fputc 已经被重定向到串口。
	 */
	char String[100];
	sprintf(String,"Hello World! %d",123); // 把格式化字符串写入缓冲区
	Serial_SendString(String);               // 逐字节发送缓冲区内的字符串

	/* 主循环：示例中无其它任务，阻塞在此处 */
	while(1)
	{
        
	}
    
}
