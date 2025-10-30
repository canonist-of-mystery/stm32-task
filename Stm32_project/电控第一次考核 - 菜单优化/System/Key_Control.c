#include "stm32f10x.h"                  // Device header
#include "OLED.h"
#include "Key.h"
#include "Delay.h"
#include "Timer.h"
#include "LED.h"
#include "StateMachine.h"

//以下为光标状态，全部为大写
#define LED_CONTROL 9//光标到父菜单LED_Ccotrol行
#define PID 10//光标到父菜单PID行
#define IMAGE 11//光标到父菜单IMAGE行
#define ANGLE 12//光标到父菜单ANGLE行
#define LED_SPEED 13//进入LED子菜单页面且光标位于LED_Speed行
#define LED_SPEED_CHOOSE 14//选中LED_Speed进行编辑
#define FIRST 15//仅指速度值，速度第一档500ms
#define SECOND 16//仅指速度值，速度第二档1000ms
#define THIRD 17//仅指速度值，速度第三档200ms
#define LED_DIR 18//光标在LED_dir行
#define LED_DIR_CHOOSE 19//选中LED_dir并进行编辑
#define POSITIVE 20//仅指方向值，方向自左向右，数字显示为0
#define REVERSE 21//仅指方向值，方向自右向左，数字显示为1
#define KP 22//进入PID子菜单，光标在KP行
#define KI 23//进入PID子菜单，光标在KI行
#define KD 24//进入PID子菜单，光标在KD行
#define KP_CHOOSE 25//选中KP进行编辑
#define KI_CHOOSE 26//选中KI进行编辑
#define KD_CHOOSE 27//选中KD进行编辑
#define IMAGE_ 28//进入IMAGE子菜单页面且光标位于IMAGE行
#define ANGLE_ 29//进入ANGLE子菜单页面且光标位于ANGLE行

typedef enum {
    LED_LINE1 = 0,
    LED_LINE2 = 1,
    LED_LINE3 = 2
} CursorState_LED;


extern short Key_Num,key_event,CurrentMenu,LED_Direction,LED_Speed;




void Key_Up(void)// 上键
{
    if(Key_Check(KEY_1, KEY_SINGLE)) // 按键检查，上键按下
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
    if(Key_Check(KEY_2, KEY_SINGLE))// 下键按下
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
    if(Key_Check(KEY_3, KEY_SINGLE)) // 确认键按下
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
    if(Key_Check(KEY_4, KEY_SINGLE)) // 返回键按下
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
