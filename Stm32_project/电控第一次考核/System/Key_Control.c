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


char MenuStart (void)
{
	//RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	OLED_Init();
	
	OLED_Clear();
	OLED_ShowChar(1,1,'>');
	OLED_ShowString(1,2,"LED Control");
	OLED_ShowString(2,2,"PID");
	OLED_ShowString(3,2,"Image");
	OLED_ShowString(4,2,"Angle");
	
	
	return START;

}

void Key_Enter(void)
{
    if(Key_Check(KEY_5, KEY_SINGLE)) {
        Delay_ms(5);
        key_event = 3;  // 确认键事件
        
        // 根据当前菜单调用相应的状态机
        if(CurrentMenu == LED_CONTROL || CurrentMenu == CHOOSE||CurrentMenu == POSITIVE||CurrentMenu == REVERSE||CurrentMenu == DIRECTION) {
            StateMachine_LEDMenu(key_event);
        } else if( CurrentMenu ==KP|| CurrentMenu ==CHOOSE_KP || CurrentMenu ==CHOOSE_KI|| CurrentMenu ==CHOOSE_KD|| CurrentMenu ==PID_KI|| CurrentMenu ==PID_KD)
		{
			StateMachine_PID(key_event);
		}
		else if(CurrentMenu == START||CurrentMenu == PID||CurrentMenu == IMAGE||CurrentMenu == ANGLE) {
            StateMachine(key_event);
        }
    }
}

void Key_Up(void)
{
    if(Key_Check(KEY_3, KEY_SINGLE)) {
        Delay_ms(5);
        key_event = 1;  // 上键事件
        
        if(CurrentMenu == LED_CONTROL || CurrentMenu == CHOOSE||CurrentMenu == SECOND||CurrentMenu == THIRD||CurrentMenu == POSITIVE||CurrentMenu == REVERSE||CurrentMenu == DIRECTION) {
            StateMachine_LEDMenu(key_event);
        } else if(CurrentMenu == START||CurrentMenu == PID||CurrentMenu == IMAGE||CurrentMenu == ANGLE){
            StateMachine(key_event);
        }
        else if(CurrentMenu==PID|| CurrentMenu ==KP|| CurrentMenu ==CHOOSE_KP || CurrentMenu ==CHOOSE_KI|| CurrentMenu ==CHOOSE_KD|| CurrentMenu ==PID_KI|| CurrentMenu ==PID_KD)
		{
			StateMachine_PID(key_event);
		}
    }
}

void Key_Down(void)
{
    if(Key_Check(KEY_4, KEY_SINGLE)) {
        Delay_ms(5);
        key_event = 2;  // 下键事件
        
        if(CurrentMenu == LED_CONTROL || CurrentMenu == CHOOSE||CurrentMenu == SECOND||CurrentMenu == THIRD||CurrentMenu == POSITIVE||CurrentMenu == REVERSE||CurrentMenu == DIRECTION) {
            StateMachine_LEDMenu(key_event);
        } else if(CurrentMenu == START||CurrentMenu == PID||CurrentMenu == IMAGE||CurrentMenu == ANGLE) {
            StateMachine(key_event);
        }
        else if(CurrentMenu==PID|| CurrentMenu ==KP|| CurrentMenu ==CHOOSE_KP || CurrentMenu ==CHOOSE_KI|| CurrentMenu ==CHOOSE_KD|| CurrentMenu ==PID_KI|| CurrentMenu ==PID_KD)
		{
			StateMachine_PID(key_event);
		}
    }
}

void Key_Back(void)
{
    if(Key_Check(KEY_6, KEY_SINGLE)) {
        Delay_ms(5);
        key_event = 4;  // 返回键事件
        
        if(CurrentMenu == LED_CONTROL || CurrentMenu == CHOOSE||CurrentMenu == SECOND||CurrentMenu == THIRD||CurrentMenu == POSITIVE||CurrentMenu == REVERSE||CurrentMenu == DIRECTION) {
            StateMachine_LEDMenu(key_event);
        } else if(CurrentMenu == KP||CurrentMenu == CHOOSE_KP||CurrentMenu == CHOOSE_KI||CurrentMenu == CHOOSE_KD||
		CurrentMenu == PID_KI||CurrentMenu == PID_KD)
		{
			StateMachine_PID(key_event);
		}
		else if(CurrentMenu == START||CurrentMenu == PID||CurrentMenu == IMAGE||CurrentMenu == ANGLE){
            StateMachine(key_event);
        }
		else if(CurrentMenu ==IMAGESHOW){
            StateMachine_ImageMenu(key_event);
        }
		else if(CurrentMenu ==ANGLESHOW){
            StateMachine_AngleMenu(key_event);
        }
    }
}

void Key_LongUp(void)
{
    if(Key_Check(KEY_3, KEY_LONG)) {
        Delay_ms(5);
        key_event = 5;  // 确认键事件
        
        // 根据当前菜单调用相应的状态机
        if(CurrentMenu == LED_CONTROL || CurrentMenu == CHOOSE||CurrentMenu == POSITIVE||CurrentMenu == REVERSE||CurrentMenu == DIRECTION) {
            StateMachine_LEDMenu(key_event);
        } else if(CurrentMenu==PID|| CurrentMenu ==KP|| CurrentMenu ==CHOOSE_KP || CurrentMenu ==CHOOSE_KI|| CurrentMenu ==CHOOSE_KD|| CurrentMenu ==PID_KI|| CurrentMenu ==PID_KD)
		{
			StateMachine_PID(key_event);
		}
		else if(CurrentMenu == START||CurrentMenu == PID||CurrentMenu == IMAGE||CurrentMenu == ANGLE) {
            StateMachine(key_event);
        }
    }
}



void Key_LongDown(void)
{
    if(Key_Check(KEY_4, KEY_LONG)) {
        Delay_ms(5);
        key_event = 6;  // 确认键事件
        
        // 根据当前菜单调用相应的状态机
        if(CurrentMenu == LED_CONTROL || CurrentMenu == CHOOSE||CurrentMenu == POSITIVE||CurrentMenu == REVERSE||CurrentMenu == DIRECTION) {
            StateMachine_LEDMenu(key_event);
        } else if(CurrentMenu==PID|| CurrentMenu ==KP|| CurrentMenu ==CHOOSE_KP || CurrentMenu ==CHOOSE_KI|| CurrentMenu ==CHOOSE_KD|| CurrentMenu ==PID_KI|| CurrentMenu ==PID_KD)
		{
			StateMachine_PID(key_event);
		}
		else if(CurrentMenu == START||CurrentMenu == PID||CurrentMenu == IMAGE||CurrentMenu == ANGLE) {
            StateMachine(key_event);
        }
    }
}