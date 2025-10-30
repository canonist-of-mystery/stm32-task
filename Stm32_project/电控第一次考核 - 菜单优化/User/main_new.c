#include "stm32f10x.h"
#include "LED.h"
#include "Delay.h"
#include "OLED.h"
#include "Key.h"
#include "Timer.h"
#include "Menu.h"
#include "Key_Control.h"
#include "StateMachine.h"
#include "Encoder.h"

#define START 0//光标到父菜单LED_Ccotrol行
#define PID 1//光标到父菜单PID行
#define IMAGE 2//光标到父菜单IMAGE行
#define ANGLE 3//光标到父菜单ANGLE行
#define LED_CONTROL 4//进入LED子菜单页面且光标位于LED_Speed行
#define CHOOSE 5//选中LED_Speed进行编辑
#define FIRST 6//速度第一档500ms
#define SECOND 7//速度第二档1000ms
#define THIRD 8//速度第三档200ms
#define DIRECTION 9//选中LED_dir进行编辑
#define REVERSE 10//方向自右向左，1
#define POSITIVE 11//方向自左向右，0
#define KP 12//进入PID子菜单，光标在KP行
#define CHOOSE_KP 13//选中KP
#define CHOOSE_KI 14//选中KI
#define CHOOSE_KD 15//选中KD
#define PID_KI 16//光标在KI
#define PID_KD 17//光标在KD
#define IMAGESHOW 18//进入IMAGE子菜单页面且光标位于IMAGE行
#define ANGLESHOW 19//进入ANGLE子菜单页面且光标位于ANGLE行

//归纳父菜单中光标所在行数状态
typedef enum {
    STATE_LINE1 = 0,
    STATE_LINE2 = 1,
    STATE_LINE3 = 2,
    STATE_LINE4 = 3
} CursorState;

// 全局变量定义
short key_event, CurrentMenu;
short LED_Speed = FIRST;     // 默认速度
short LED_Direction = POSITIVE;  // 默认方向

int main(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);//激活时钟
    
    LED_Init();//初始化
    OLED_Init();
    Key_Init();
    Timer_Init();
	Encoder_Init();
    
	MenuStart();//初始化菜单显示
    CurrentMenu = LED_CONTROL;//初始菜单状态为主菜单
    while(1)
    {
        Key_Up();//按键控制 上键
        Key_Down();//按键控制 下键
        Key_Enter();//按键控制 确认键
        Key_Back();//按键控制 返回键
	}
}	

void TIM2_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
    {
        Key_Tick();
        
       
        if(CurrentMenu == LED_SPEED || CurrentMenu == LED_DIR||
          CurrentMenu == LED_SPEED_CHOOSE ||CurrentMenu == LED_DIR_CHOOSE)
        {
            // 根据速度和方向组合控制LED
            if(LED_Speed == FIRST)
            {
                if(LED_Direction == POSITIVE)
                    LED_Tick_500();
                else if(LED_Direction == REVERSE)
                    LED_Tick_500F();
            }
            else if(LED_Speed == SECOND)
            {
                if(LED_Direction == POSITIVE)
                    LED_Tick_1000();
                else if(LED_Direction == REVERSE)
                    LED_Tick_1000F();
            }
            else if(LED_Speed == THIRD)
            {
                if(LED_Direction == POSITIVE)
                    LED_Tick_200();
                else if(LED_Direction == REVERSE)
                    LED_Tick_200F();
            }
		}
        else
        {
            LED_Tick_500();//非调节状态是一档正向流动流水灯
        }
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);//中断清除标志位
    
	}
}

	
	