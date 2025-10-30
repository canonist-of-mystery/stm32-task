#include "stm32f10x.h"
#include <stdio.h>
#include <stdarg.h>

/*
 * 文件: Serial.c
 * 描述: 串口（USART1）驱动与封装接口，包含初始化、中断接收、发送函数
 * 风格: 江协科技注释风格 - 重点说明每一步的目的与注意事项，便于后续维护
 *
 * 接口简述:
 *  - Serial_Init(): 初始化 USART1（TX: PA9, RX: PA10），配置中断和 NVIC。
 *  - Serial_SendByte/Array/String/Number: 提供不同形式的发送接口。
 *  - Serial_GetRxFlag(): 查询并清除接收标志（由中断置位）。
 *  - Serial_GetRxData(): 读取最近一次中断接收到的字节。
 *
 * 设计说明：
 *  - 本模块使用中断接收（RXNE 中断），ISR 将最新字节保存在 Serial_RxData
 *    并通过 Serial_RxFlag 通知主循环进行处理；这种方式简单且适用于
 *    单字节通信场景或当主循环能及时消费数据时。
 *  - 若需处理高速或大数据量通信，应改为环形缓冲（FIFO）并在 ISR 中入队，
 *    主循环/任务再从队列中取数据处理，避免丢包。
 */

/* 接收数据缓存：中断例程写入，主循环读取 */
uint8_t Serial_RxData; // 接收数据变量

/* 接收标志：由中断置位，主循环调用 Serial_GetRxFlag() 时会被清零 */
uint8_t Serial_RxFlag; // 接收标志（0: 无新数据，1: 有新数据需要处理）

/**
 * Serial_Init
 * 初始化 USART1：配置 GPIO（PA9 TX 推挽复用，PA10 RX 上拉）、
 * 配置波特率 9600、8N1、使能接收中断并设置 NVIC 优先级。
 * 注意：RCC 时钟打开顺序为 GPIOA（APB2）和 USART1（APB2/ or APB1 依芯片而定），
 *       此处按库函数原代码打开。
 */
void Serial_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB1Periph_USART1, ENABLE);

    /* 配置 TX 引脚 PA9 为复用推挽输出 */
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; // USART1 TX
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* 配置 RX 引脚 PA10 为上拉输入（浮空可能导致不稳定） */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10; // USART1 RX
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* USART 基本参数设置：波特率 9600、8 数据位、1 停止位、无校验、使能收发 */
    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = 9600;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx|USART_Mode_Rx;
    USART_Init(USART1, &USART_InitStructure);

    /* 使能接收中断：当 RXNE（接收非空）发生时进入 ISR */
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE); // 使能接收中断

    /* NVIC 优先级分组与通道优先级设置（可按项目策略调整） */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    /* 最后使能 USART 外设 */
    USART_Cmd(USART1, ENABLE);
}

/**
 * Serial_SendByte
 * 发送一个字节，阻塞直到发送缓冲（TXE）空闲
 * 参数: Byte - 要发送的字节
 */
void Serial_SendByte(uint8_t Byte) // 发送一个字符
{
    USART_SendData(USART1, Byte);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
}

/**
 * Serial_SendArray
 * 批量发送字节数组（逐字节调用 Serial_SendByte）
 * 参数: Array - 数据起始地址
 *       Length - 要发送的字节数
 */
void Serial_SendArray(uint8_t* Array, uint16_t Length) // 发送一个数组
{
    for (uint16_t i = 0; i < Length; i++)
    {
        Serial_SendByte(Array[i]);
    }
}

/**
 * Serial_SendString
 * 发送以 '\0' 结尾的字符串（ASCII）
 */
void Serial_SendString(char* String) // 发送一个字符串
{
    uint8_t i;
    for (i = 0; String[i] != '\0'; i++)
    {
        Serial_SendByte(String[i]);
    }
}

/**
 * Serial_Pow
 * 简单整数幂函数（用于数字到字符串的转换）
 * 注意：对大指数可能溢出，当前场景仅用于短整数位数转换
 */
uint32_t Serial_Pow(uint32_t X,uint32_t Y) // 求幂函数
{
    uint32_t Result=1;
    while(Y--)
    {
        Result *= X;
    }
    return Result;
}

/**
 * Serial_SendNumber
 * 将整数转换为 ASCII 并逐字节发送。参数 Length 指定发送的位数（宽度），
 * 例如 Number=123, Length=5 将发送 "00123"。没有处理负数，若需支持可拓展。
 */
void Serial_SendNumber(int32_t Number,uint8_t Length) // 发送一个整数
{
    uint8_t i;
    for(i=0;i<Length;i++)
    {
        Serial_SendByte((Number/Serial_Pow(10,Length-i-1))%10+'0');
    }
}

/**
 * fputc
 * 重定向 C 库的 printf 输出（逐字符）到串口，方便调试打印。
 * 注意：printf 使用时会逐字符调用此函数，可能影响实时性。
 */
int fputc(int ch, FILE *f) // 重定向c库函数printf到串口
{
    Serial_SendByte(ch);
    return ch;
}

/**
 * Serial_Printf
 * 简单封装的 printf 风格函数，将格式化字符串发送到串口。
 * 使用 vsprintf 将格式化结果写入临时缓冲，然后一次性发送。
 * 注意：缓冲区长度为 100 字节，超长会导致溢出，实际项目请使用更安全的 vsnprintf。
 */
void Serial_Printf(char* format, ...) // 类printf函数  使用了可变参数
{
    char String[100];
    va_list arg;//定义一个参数列表变量
    va_start(arg, format);
    vsprintf(String, format, arg);
    va_end(arg);//释放参数表
    Serial_SendString(String);
}

/**
 * Serial_GetRxFlag
 * 查询接收标志：如果有新数据，返回 1 并清除标志；否则返回 0。
 * 这个函数将标志清零以避免重复读取同一数据。
 */
uint8_t Serial_GetRxFlag(void) // 获取接收标志
{
    if (Serial_RxFlag==1)
    {
        Serial_RxFlag = 0; // 清除标志
        return 1;
    }
    return 0;
}

/**
 * Serial_GetRxData
 * 返回最近一次中断接收到的字节（由 ISR 写入 Serial_RxData）。
 * 注意：若在调用 Serial_GetRxFlag 之前调用本函数，可能读到旧数据，
 * 因此建议先判断并清标志再读取数据（如 main.c 中的使用方式）。
 */
uint8_t Serial_GetRxData(void) // 获取接收数据
{
    return Serial_RxData;
}

/**
 * USART1_IRQHandler
 * USART1 接收中断服务例程：当 RXNE 标志置位，读取 DR 中的数据并保存，
 * 然后置位 Serial_RxFlag 通知主循环处理。ISR 中应尽量短小，避免长时间阻塞。
 */
void USART1_IRQHandler(void) // 串口1中断服务程序
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET) // 接收到数据
    {
       Serial_RxData = USART_ReceiveData(USART1); // 读取接收到的数据（读取 DR 会清除 RXNE）
       Serial_RxFlag = 1; // 设置接收标志，主循环随后会读取并清除该标志
        // 如果需要更复杂的处理（比如按帧存储），建议在此处将字节入队到环形缓冲，避免在 ISR 中进行耗时处理
        USART_ClearITPendingBit(USART1, USART_IT_RXNE); // 清除中断挂起位
    }
}