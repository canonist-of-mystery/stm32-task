#include "stm32f10x.h"    
#include "PWM.h"

void Servo_Init(void)
{
    PWM_Init();//初始化
}

void Servo_SetAngle(float Angle)//定义为float，方便计算
{
    PWM_SetCompare2(Angle/180*2000+500);//数据0--180对应500--2500，同时加上500的偏移量
}