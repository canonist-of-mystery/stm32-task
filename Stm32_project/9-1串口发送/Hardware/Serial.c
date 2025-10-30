#include "stm32f10x.h"
#include <stdio.h>
#include <stdarg.h>

void Serial_Init(void)// 串口初始化代码
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB1Periph_USART1, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; // USART1 TX
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = 9600;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx;
    USART_Init(USART1, &USART_InitStructure);

    USART_Cmd(USART1, ENABLE);
}

void Serial_SendByte(uint8_t Byte) // 发送一个字符
{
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