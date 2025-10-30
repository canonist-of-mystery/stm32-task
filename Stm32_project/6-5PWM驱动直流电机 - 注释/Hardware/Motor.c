#include "stm32f10x.h"
#include "PWM.h"

/*
 * 文件: Motor.c
 * 说明: 电机驱动模块实现（方向控制 + PWM 占空比控制）
 *
 * 设计要点（江协科技风格说明）:
 *  - 使用两个 GPIO 引脚控制电机方向（PA4, PA5），一正一负的信号用于驱动 H 桥或驱动芯片的方向输入。
 *  - 使用 PWM 通道（由 PWM.c 管理）输出占空比，电机转速由占空比决定。
 *  - Motor_SetSpeed 接受带符号的速度值（int8_t），正为正转，负为反转；函数内部只改变方向引脚并将幅值传给 PWM。
 */

/**
 * Motor_Init: 初始化电机控制的 GPIO 与 PWM
 * - 使能 GPIOA 时钟
 * - 配置 PA4、PA5 为推挽输出（用于方向控制）
 * - 调用 PWM_Init() 完成 PWM 外设的初始化
 */
void Motor_Init(void)
{
    /* 使能 GPIOA 外设时钟，确保后续对 GPIOA 的配置生效 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;                    // 推挽输出
    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_4 | GPIO_Pin_5;             // 使用 PA4 和 PA5 作为方向控制引脚
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;                   // 输出速率设置
    GPIO_Init(GPIOA, &GPIO_InitStructure);                              // 应用配置

    /* 初始化 PWM（通道配置、定时器、输出比较等由 PWM 模块负责） */
    PWM_Init();
}


/**
 * Motor_SetSpeed: 设置电机速度与转向
 * @param Speed: 带符号速度值，>=0 表示正转，<0 表示反转。
 *               函数内部根据符号设置方向引脚，并将幅值（绝对值）传入 PWM 占空比设置函数。
 * 说明/约定:
 *  - 建议 Speed 的幅值在 0..100 范围内（对应 0%..100% 占空比），但实际上限取决于 PWM 实现。
 *  - 函数不负责做幅值裁剪（调用方应保证合理范围），这里只对符号与幅值取绝对值做处理。
 */
void Motor_SetSpeed(int8_t Speed) // 控制正反与速度，负为反方向
{
    if(Speed >= 0) // 正转逻辑
    {
        /*
         * 方向控制：PA4 = 1, PA5 = 0
         * 说明：一正一负即可决定电机转向；具体哪个高哪个低由电路决定，代码中以 PA4 为正向示例
         */
        GPIO_SetBits(GPIOA, GPIO_Pin_4);       // 设置 PA4 为高电平（正向）
        GPIO_ReSetBits(GPIOA, GPIO_Pin_5);     // 将 PA5 清零（反向引脚置低）
        PWM_SetCompare3(Speed);                // 将速度幅值作为 PWM 占空比（通道 3）
    }
    else
    {
        /*
         * 反转逻辑：PA5 = 1, PA4 = 0
         * 将传入的负值取绝对值后作为 PWM 占空比
         */
        GPIO_SetBits(GPIOA, GPIO_Pin_5);       // 设置 PA5 为高电平（反向）
        GPIO_ReSetBits(GPIOA, GPIO_Pin_4);     // 将 PA4 清零
        PWM_SetCompare3(-Speed);               // 传入幅值（取负号以得到正的占空比）
    }
}
}