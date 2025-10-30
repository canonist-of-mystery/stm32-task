/*
 * 文件: Hardware/Serial.c
 * 描述: 串口（USART1）驱动与简单封装函数
 * 风格: 江协科技注释风格 — 详细、分段、易懂，包含用途、参数/返回和注意事项
 * 说明:
 *   - 使用 USART1 (PA9 TX, PA10 RX)
 *   - 提供初始化、发送（字节/数组/字符串/整数）、printf 重定向、以及中断接收回调等封装
 *   - 本文件不改变外设默认时钟设置，调用方需确保系统时钟已配置
 *
 * 使用示例:
 *   Serial_Init();
 *   Serial_SendString("Hello\r\n");
 *   if (Serial_GetRxFlag()) {
 *       uint8_t b = Serial_GetRxData();
 *       // 处理 b
 *   }
 */

#include "stm32f10x.h"
#include <stdio.h>
#include <stdarg.h>

/* 全局变量说明 ---------------------------------------------------------------
 * Serial_RxData: 存储最近一次从 USART1 接收到的字节（仅 0-255）
 * Serial_RxFlag: 标志位，1 表示有新的接收数据可读，调用 Serial_GetRxFlag 时会被清零
 * 注意: 这两个变量在中断上下文与主程序中共享，若在更复杂的场景中使用需考虑并发保护。
 */
uint8_t Serial_RxData; // 接收数据变量（最近一次接收的字节）
uint8_t Serial_RxFlag; // 接收标志（1 = 有新数据）

void Serial_Init(void)// 串口初始化代码
{
    /* 函数说明:
     * 初始化 USART1（PA9 TX, PA10 RX）
     * 波特率: 9600, 8N1, 无硬件流控
     * 使能 RXNE 中断，并在 NVIC 中设置优先级
     * 返回: 无
     * 注意:
     *   - 调用该函数前请确保系统时钟（RCC）已正确配置
     *   - 本函数对 GPIO/USART 外设及 NVIC 做了基本配置，适合一般串口打印与接收
     */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB1Periph_USART1, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; // USART1 TX
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10; // USART1 RX
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = 9600;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx|USART_Mode_Rx;
    USART_Init(USART1, &USART_InitStructure);

    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE); // 使能接收中断

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    USART_Cmd(USART1, ENABLE);
}

void Serial_SendByte(uint8_t Byte) // 发送一个字符
{
    /*
     * 说明: 发送单字节（阻塞直到发送缓冲寄存器空）
     * 参数: Byte - 要发送的字节
     * 返回: 无
     * 使用约束: 该函数会阻塞直到硬件发送寄存器可用，适合发送少量数据
     */
    USART_SendData(USART1, Byte);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
}

void Serial_SendArray(uint8_t* Array, uint16_t Length) // 发送一个数组
{
    for (uint16_t i = 0; i < Length; i++)
    {
        Serial_SendByte(Array[i]);
    }
}

void Serial_SendString(char* String) // 发送一个字符串
{
    uint8_t i;
    for (i = 0; String[i] != '\0'; i++)
    {
        Serial_SendByte(String[i]);
    }
}

uint32_t Serial_Pow(uint32_t X,uint32_t Y) // 求幂函数
{
    uint32_t Result=1;
    while(Y--)
    {
        Result *= X;
    }
    return Result;
}

void Serial_SendNumber(int32_t Number,uint8_t Length) // 发送一个整数
{
    uint8_t i;
    for(i=0;i<Length;i++)
    {
        Serial_SendByte((Number/Serial_Pow(10,Length-i-1))%10+'0');
    }
}

int fputc(int ch, FILE *f) // 重定向c库函数printf到串口
{
    Serial_SendByte(ch);
    return ch;
}

void Serial_Printf(char* format, ...) // 类printf函数  使用了可变参数
{
    char String[100];
    va_list arg;//定义一个参数列表变量
    va_start(arg, format);
    vsprintf(String, format, arg);
    va_end(arg);//释放参数表
    Serial_SendString(String);
}

uint8_t Serial_GetRxFlag(void) // 获取接收标志
{
    if (Serial_RxFlag==1)
    {
        Serial_RxFlag = 0; // 清除标志
        return 1;
    }
    return 0;
}

uint8_t Serial_GetRxData(void) // 获取接收数据
{
    return Serial_RxData;
}

void USART1_IRQHandler(void) // 串口1中断服务程序
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET) // 接收到数据
    {
       /* 中断处理流程（接收）:
        * 1) 读取接收寄存器获取字节（USART_ReceiveData），并保存到共享变量 Serial_RxData
        * 2) 设置 Serial_RxFlag=1，通知主程序有数据可读
        * 3) 清除中断挂起位
        * 注意:
        *   - 中断服务程序要尽量短小；如果需要复杂处理，请在主循环中完成
        *   - 若在中断中使用可重入/非原子操作的共享资源，请使用合适的同步手段
        */
       Serial_RxData = USART_ReceiveData(USART1); // 读取接收到的数据（会清 RXNE）
       Serial_RxFlag = 1; // 设置接收标志，主程序可通过 Serial_GetRxFlag 读取并清零
       USART_ClearITPendingBit(USART1, USART_IT_RXNE); // 清除中断挂起标志
    }
}