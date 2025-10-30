#include "stm32f10x.h"
#include <stdio.h>
#include <stdarg.h>

/*
 * 文件: Serial.c
 * 说明: 串口（USART1）发送驱动实现 - 江协科技风格注释
 * 目的: 在 STM32F10x 上初始化 USART1 的发送引脚并提供若干便捷的发送函数，
 *       包括发送单字节、数组、字符串、整数以及把 C 标准库的 printf 重定向到串口。
 * 兼容: 使用标准固件库 (StdPeriph) 的 STM32F10x 系列。
 * 注意: 本文件只实现发送功能（USART_Mode_Tx），不启用接收中断/接收功能。
 */

void Serial_Init(void)// 串口初始化代码
{
    /*
     * 1) 使能外设时钟：GPIOA 用于 TX 引脚，USART1 为串口外设
     *    注意：USART1 位于 APB2 总线上，GPIOA 也在 APB2
     */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

    /*
     * 2) 配置 TX 引脚（PA9）为复用推挽输出，速度 50MHz
     *    - GPIO_Mode_AF_PP: 代表复用（外设）推挽模式，适用于 USART TX
     */
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; // USART1 TX
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /*
     * 3) 配置 USART 参数：波特率、数据位、停止位、校验位、硬件流控制和工作模式
     *    这里只启用发送（USART_Mode_Tx），波特率设置为 9600（常用值）
     */
    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = 9600;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx;
    USART_Init(USART1, &USART_InitStructure);

    /* 最后使能 USART 外设 */
    USART_Cmd(USART1, ENABLE);
}

void Serial_SendByte(uint8_t Byte) // 发送一个字符
{
    /*
     * 发送单字节：把数据写入发送数据寄存器（DR），然后等待 TXE 标志置位
     * TXE = 1 表示数据寄存器空，可以写入下一个字节。
     * 这里使用轮询等待，阻塞直到发送缓冲可用。
     */
    USART_SendData(USART1, Byte);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
}

void Serial_SendArray(uint8_t* Array, uint16_t Length) // 发送一个数组
{
    /* 简单的逐字节发送循环；若数据量大可改为 DMA 或中断驱动（非本例实现） */
    for (uint16_t i = 0; i < Length; i++)
    {
        Serial_SendByte(Array[i]);
    }
}

void Serial_SendString(char* String) // 发送一个字符串
{
    /*
     * 发送以 '\0' 结尾的 C 字符串：逐字符发送直到遇到结束符
     * 注意：如果字符串非常长，函数将阻塞较久；可按需拆分或使用异步方式。
     */
    uint8_t i;
    for (i = 0; String[i] != '\0'; i++)
    {
        Serial_SendByte(String[i]);
    }
}

uint32_t Serial_Pow(uint32_t X,uint32_t Y) // 求幂函数
{
    /* 简单的整型幂运算（X^Y），仅用于 Serial_SendNumber 的十进制位计算 */
    uint32_t Result=1;
    while(Y--)
    {
        Result *= X;
    }
    return Result;
}

void Serial_SendNumber(int32_t Number,uint8_t Length) // 发送一个整数
{
    /*
     * 以固定长度发送整数（十进制），Length 指定输出的总位数（不包含符号）
     * 例如 Number=123, Length=5 -> 输出 "00123"
     * 实现说明：按位计算每个十的幂并取模得到对应位的数值，转为 ASCII 后发送
     * 注意：函数不处理负数符号，如需负数支持可在外层判断并发送 '-'
     */
    uint8_t i;
    for(i=0;i<Length;i++)
    {
        Serial_SendByte((Number/Serial_Pow(10,Length-i-1))%10+'0');
    }
}

int fputc(int ch, FILE *f) // 重定向c库函数printf到串口
{
    /*
     * 标准库重定向钩子：将 putc/fputc 调用重定向到串口发送函数
     * 这样以后直接使用 printf(...) 会逐字符写入串口
     */
    Serial_SendByte(ch);
    return ch;
}

void Serial_Printf(char* format, ...) // 类printf函数  使用了可变参数
{
    /*
     * 可变参包装：格式化输出到临时字符串缓冲区然后发送
     * - String 缓冲区为 100 字节，注意不要超出边界（如果格式化后数据过长应增大缓冲区或改用 vsnprintf）
     */
    char String[100];
    va_list arg;//定义一个参数列表变量
    va_start(arg, format);
    vsprintf(String, format, arg); // 若担心安全性请改用 vsnprintf
    va_end(arg);//释放参数表
    Serial_SendString(String);
}