#include "stm32f10x.h"                  // Device header
#include "OLED.h"
#include "Key.h"
#include "Delay.h"
#include "Timer.h"
#include "LED.h"
#include "StateMachine.h"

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

typedef enum {
    LED_LINE1 = 0,
    LED_LINE2 = 1,
    LED_LINE3 = 2
} CursorState_LED;


extern short Key_Num,key_event,CurrentMenu,LED_Direction,LED_Speed;




void Key_Up(void)// 上键
{
    if(Key_Check(KEY_UP, KEY_SINGLE)) // 按键检查，上键按下
    {
        Delay_ms(5);// 消抖
        key_event = 1;  // 上键事件
        // 根据当前菜单调用相应的状态机
        if(CurrentMenu == LED_SPEED || CurrentMenu == LED_DIR||
            CurrentMenu == LED_SPEED_CHOOSE||CurrentMenu == LED_DIR_CHOOSE) 
        {
            StateMachine_LEDMenu(key_event);// LED子菜单状态机
        } 
		else if(CurrentMenu == KP || CurrentMenu == KI||CurrentMenu == KD||
            CurrentMenu == KP_CHOOSE||CurrentMenu == KI_CHOOSE||CurrentMenu == KD_CHOOSE) 
        {
            StateMachine_PIDMenu(key_event);// PID子菜单状态机
        }
		else if(CurrentMenu == IMAGE_) 
        {
            StateMachine_ImageMenu(key_event);// IMAGE子菜单状态机
        }
		else if(CurrentMenu == ANGLE_) 
        {
            StateMachine_AngleMenu(key_event);// ANGLE子菜单状态机
        }
        else if(CurrentMenu == START||CurrentMenu == PID||CurrentMenu == IMAGE||CurrentMenu == ANGLE)
        {
            StateMachine(key_event);// 主菜单状态机
        }
    }
}

void Key_Down(void)// 下键
{
    if(Key_Check(KEY_DOWN, KEY_SINGLE))// 下键按下
    {
        Delay_ms(5);// 消抖
        key_event = 2;  // 下键事件
        
         if(CurrentMenu == LED_SPEED || CurrentMenu == LED_DIR||
            CurrentMenu == LED_SPEED_CHOOSE||CurrentMenu == LED_DIR_CHOOSE) 
        {
            StateMachine_LEDMenu(key_event);// LED子菜单状态机
        } 
		else if(CurrentMenu == KP || CurrentMenu == KI||
            CurrentMenu == KD||CurrentMenu == KP_CHOOSE||CurrentMenu == KI_CHOOSE||
            CurrentMenu == KD_CHOOSE) 
        {
            StateMachine_PIDMenu(key_event);// PID子菜单状态机
        }
		else if(CurrentMenu == IMAGE_) 
        {
            StateMachine_ImageMenu(key_event);// IMAGE子菜单状态机
        }
		else if(CurrentMenu == ANGLE_) 
        {
            StateMachine_AngleMenu(key_event);// ANGLE子菜单状态机
        }
        else if(CurrentMenu == START||CurrentMenu == PID||CurrentMenu == IMAGE||CurrentMenu == ANGLE)
        {
            StateMachine(key_event);// 主菜单状态机
        }
    }
}

void Key_Enter(void)// 确认键
{
    if(Key_Check(KEY_ENTER, KEY_SINGLE)) // 确认键按下
    {
        Delay_ms(5);// 消抖
        key_event = 3;  // 确认键事件
        
        // 根据当前菜单调用相应的状态机
        if(CurrentMenu == LED_CONTROL ||CurrentMenu == LED_SPEED || CurrentMenu == LED_DIR||
            CurrentMenu == LED_SPEED_CHOOSE||CurrentMenu == LED_DIR_CHOOSE) 
        {
            StateMachine_LEDMenu(key_event);// LED子菜单状态机
        } 
		else if(CurrentMenu == PID ||CurrentMenu == KP || CurrentMenu == KI||
            CurrentMenu == KD||CurrentMenu == KP_CHOOSE||CurrentMenu == KI_CHOOSE||
            CurrentMenu == KD_CHOOSE) 
        {
            StateMachine_PIDMenu(key_event);// PID子菜单状态机
        }
        else if(CurrentMenu == IMAGE||CurrentMenu == IMAGE_) 
        {
            StateMachine_ImageMenu(key_event);// IMAGE子菜单状态机
        }
        else if(CurrentMenu == ANGLE||CurrentMenu == ANGLE_) 
        {
            StateMachine_AngleMenu(key_event);// ANGLE子菜单状态机
        }
        else if(CurrentMenu == START||CurrentMenu == PID||CurrentMenu == IMAGE||CurrentMenu == ANGLE)
        {
            StateMachine(key_event);// 主菜单状态机
        }
    }
}

void Key_Back(void)// 返回键
{
    if(Key_Check(KEY_BACK, KEY_SINGLE)) // 返回键按下
    {
        Delay_ms(5);// 消抖
        key_event = 4;  // 返回键事件
        
       if(CurrentMenu == LED_SPEED || CurrentMenu == LED_DIR||
            CurrentMenu == LED_SPEED_CHOOSE||CurrentMenu == LED_DIR_CHOOSE) 
        {
            StateMachine_LEDMenu(key_event);// LED子菜单状态机
        } 
		else if(CurrentMenu == KP || CurrentMenu == KI||
            CurrentMenu == KD||CurrentMenu == KP_CHOOSE||CurrentMenu == KI_CHOOSE||
            CurrentMenu == KD_CHOOSE) 
        {
            StateMachine_PIDMenu(key_event);// PID子菜单状态机
        }
		else if(CurrentMenu == IMAGE_) 
        {
            StateMachine_ImageMenu(key_event);// IMAGE子菜单状态机
        }
		else if(CurrentMenu == ANGLE_) 
        {
            StateMachine_AngleMenu(key_event);// ANGLE子菜单状态机
        }
    }
}
