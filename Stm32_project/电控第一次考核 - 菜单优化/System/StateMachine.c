#include "stm32f10x.h"
#include "OLED.h"
#include "Key.h"
#include "Delay.h"
#include "Timer.h"
#include "LED.h"
#include "Menu.h"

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
    STATE_LINE1 = 0,
    STATE_LINE2 = 1,
    STATE_LINE3 = 2,
    STATE_LINE4 = 3
} CursorState;

typedef enum {
    LED_LINE1 = 0,
    LED_LINE2 = 1
} CursorState_LED;

typedef enum {
    PID_LINE1 = 0,
    PID_LINE2 = 1,
	PID_LINE3 = 2
} CursorState_PID;

extern short Key_Num, key_event, CurrentMenu,  LED_Speed;
extern short Num;
extern short LED_Direction;


void StateMachine(uint8_t key_event)//主菜单状态机
{
    //static short current_state = STATE_LINE1;
    
    if(key_event == 0) 
        return;// 无事件则返回
    
    switch(CurrentMenu) //以光标状态来判断
    {
        case LED_CONTROL://光标在主菜单第一行
            if(key_event == 1) //按下上键
            {
                OLED_ShowChar(1, 1, ' ');
                OLED_ShowChar(4, 1, '>');
				CurrentMenu=ANGLE;
            }
            else if(key_event == 2) //按下下键
            {
                OLED_ShowChar(1, 1, ' ');
                OLED_ShowChar(2, 1, '>');
				CurrentMenu=PID;
            }
            else if(key_event == 3) //按下确认键
            {
                LEDShow();
                CurrentMenu=LED_Speed;
            }
            break;
        case PID:
            if(key_event == 1) //按下上键
            {
                OLED_ShowChar(2, 1, ' ');
                OLED_ShowChar(1, 1, '>');
				CurrentMenu=LED_CONTROL;
            }
            else if(key_event == 2) //按下下键
            {
                OLED_ShowChar(2, 1, ' ');
                OLED_ShowChar(3, 1, '>');
				CurrentMenu=IMAGE;
            }
            else if(key_event == 3) //按下确认键
            {
                PIDShow();
                CurrentMenu=KP;
            }
            break;
        case IMAGE:
            if(key_event == 1) //按下上键
            {
                OLED_ShowChar(3, 1, ' ');
                OLED_ShowChar(2, 1, '>');
				CurrentMenu=PID;
            }
            else if(key_event == 2) //按下下键
            {
                OLED_ShowChar(3, 1, ' ');
                OLED_ShowChar(4, 1, '>');
				CurrentMenu=ANGLE;
            }
             else if(key_event == 3) //按下确认键
            {
                ImageShow();
                CurrentMenu=IMAGE_;
            }
            break;
        case ANGLE:
            if(key_event == 1) //按下上键
            {
                OLED_ShowChar(4, 1, ' ');
                OLED_ShowChar(3, 1, '>');
				CurrentMenu=IMAGE;
            }
            else if(key_event == 2) //按下下键
            {
                OLED_ShowChar(4, 1, ' ');
                OLED_ShowChar(1, 1, '>');
				CurrentMenu=LED_CONTROL;
            }
            else if(key_event == 3) //按下确认键
            {
                AngleShow();
                CurrentMenu=ANGLE_;
            }
            break;
    }
}

void StateMachine_LEDMenu(uint8_t key_event)//LED菜单状态机
{
    if(key_event == 0) 
        return;//无按键则返回

    switch(CurrentMenu)
    {
        case LED_SPEED:
            if(key_event == 1) //按下上键
            {
            OLED_ShowChar(2, 1, ' ');
            OLED_ShowChar(3, 1, '>');
            CurrentMenu=LED_DIR;
            }
             if(key_event == 2) //按下下键
            {
            OLED_ShowChar(2, 1, ' ');
            OLED_ShowChar(3, 1, '>');
            CurrentMenu=LED_DIR;
            }
            if(key_event == 3) //按下上键
            {
            OLED_ShowChar(1, 16, 'E');
            CurrentMenu=LED_SPEED_CHOOSE;
            }
            if(key_event == 4) //按下上键
            {
            MenuStart();
            CurrentMenu=LED_CONTROL;
            }
            break;
        case LED_DIR:
            if(key_event == 1) //按下上键
            {
            OLED_ShowChar(3, 1, ' ');
            OLED_ShowChar(2, 1, '>');
            CurrentMenu=LED_SPEED;
            }
             if(key_event == 2) //按下下键
            {
            OLED_ShowChar(3, 1, ' ');
            OLED_ShowChar(2, 1, '>');
            CurrentMenu=LED_SPEED;
            }
            if(key_event == 3) //按下上键
            {
            OLED_ShowChar(1, 16, 'D');
            CurrentMenu=LED_DIR_CHOOSE;
            }
            if(key_event == 4) //按下上键
            {
            MenuStart();
            CurrentMenu=LED_CONTROL;
            }
            break;
        case LED_SPEED_CHOOSE:
            switch(LED_Speed)
            {
                case FIRST:
                if(key_event == 1) //按下上键
                {
                LED_Speed == SECOND;
                }
                if(key_event == 2) //按下下键
                {
                LED_Speed == THIRD;
                }
                if(key_event == 3) //按下确认键，取消选中
                {
                OLED_ShowChar(1, 16, ' ');
                CurrentMenu=LED_SPEED;
                }
                if(key_event == 4) //按下上键
                {
                MenuStart();
                CurrentMenu=LED_CONTROL;
                }
                break;

                case SECOND:
                if(key_event == 1) //按下上键
                {
                LED_Speed == THIRD;
                }
                if(key_event == 2) //按下下键
                {
                LED_Speed == FIRST;
                }
                if(key_event == 3) //按下确认键，取消选中
                {
                OLED_ShowChar(1, 16, ' ');
                CurrentMenu=LED_SPEED;
                }
                if(key_event == 4) //按下上键
                {
                MenuStart();
                CurrentMenu=LED_CONTROL;
                }
                break;

                case THIRD:
                if(key_event == 1) //按下上键
                {
                LED_Speed == FIRST;
                }
                if(key_event == 2) //按下下键
                {
                LED_Speed == SECOND;
                }
                if(key_event == 3) //按下确认键，取消选中
                {
                OLED_ShowChar(1, 16, ' ');
                CurrentMenu=LED_SPEED;
                }
                if(key_event == 4) //按下上键
                {
                MenuStart();
                CurrentMenu=LED_CONTROL;
                }
                break;
            }
            break;
            
        case LED_DIR_CHOOSE: // 方向编辑模式
            switch(LED_Speed)
            {
                case POSITIVE:
                if(key_event == 1) //按下上键
                {
                OLED_ShowChar(2, 15, '1');
                LED_Direction == REVERSE;
                }
                if(key_event == 2) //按下下键
                {
                OLED_ShowChar(2, 15, '1');
                LED_Direction == REVERSE;
                }
                if(key_event == 3) //按下确认键，取消选中
                {
                OLED_ShowChar(1, 16, ' ');
                CurrentMenu=LED_DIR;
                }
                if(key_event == 4) //按下上键
                {
                MenuStart();
                CurrentMenu=LED_CONTROL;
                }
                break;

                case REVERSE:
                if(key_event == 1) //按下上键
                {
                OLED_ShowChar(2, 15, '0');
                LED_Direction == POSITIVE;
                }
                if(key_event == 2) //按下下键
                {
                OLED_ShowChar(2, 15, '0');
                LED_Direction == POSITIVE;
                }
                if(key_event == 3) //按下确认键，取消选中
                {
                OLED_ShowChar(1, 16, ' ');
                CurrentMenu=LED_DIR;
                }
                if(key_event == 4) //按下上键
                {
                MenuStart();
                CurrentMenu=LED_CONTROL;
                }
                break;
            }
            break;
    }
}

void StateMachine_PIDMenu(uint8_t key_event)//IMAGE子菜单状态机
{
	if(key_event == 0) 
        return;//无按键则返回

    switch(CurrentMenu)
    {
        case KP:
		if(key_event == 1) //按下上键
        {
        OLED_ShowChar(2, 1, ' ');
        OLED_ShowChar(4, 1, '>');
        CurrentMenu=KD;
        }
        if(key_event == 2) //按下下键
        {
        OLED_ShowChar(2, 1, ' ');
        OLED_ShowChar(3, 1, '>');
        CurrentMenu=KI;
        }
        if(key_event == 3) //按下上键
        {
        OLED_ShowChar(1, 16, 'P');
        CurrentMenu=KP_CHOOSE;
        }
        if(key_event == 4) //按下上键
        {
        MenuStart();
        CurrentMenu=LED_CONTROL;
        }
        break;

        case KI:
		if(key_event == 1) //按下上键
        {
        OLED_ShowChar(3, 1, ' ');
        OLED_ShowChar(2, 1, '>');
        CurrentMenu=KP;
        }
        if(key_event == 2) //按下下键
        {
        OLED_ShowChar(3, 1, ' ');
        OLED_ShowChar(4, 1, '>');
        CurrentMenu=KD;
        }
        if(key_event == 3) //按下上键
        {
        OLED_ShowChar(1, 16, 'I');
        CurrentMenu=KI_CHOOSE;
        }
        if(key_event == 4) //按下上键
        {
        MenuStart();
        CurrentMenu=LED_CONTROL;
        }
        break;

        case KD:
		if(key_event == 1) //按下上键
        {
        OLED_ShowChar(4, 1, ' ');
        OLED_ShowChar(3, 1, '>');
        CurrentMenu=KP;
        }
        if(key_event == 2) //按下下键
        {
        OLED_ShowChar(4, 1, ' ');
        OLED_ShowChar(2, 1, '>');
        CurrentMenu=KD;
        }
        if(key_event == 3) //按下上键
        {
        OLED_ShowChar(1, 16, 'D');
        CurrentMenu=KD_CHOOSE;
        }
        if(key_event == 4) //按下上键
        {
        MenuStart();
        CurrentMenu=LED_CONTROL;
        }
        break;

        case KP_CHOOSE:
		if(key_event == 1) //按下上键
        {
        //增加数值
        }
        if(key_event == 2) //按下下键
        {
        //减少数值
        }
        if(key_event == 3) //按下上键
        {
        OLED_ShowChar(1, 16, ' ');
        CurrentMenu=KP;
        }
        if(key_event == 4) //按下上键
        {
        MenuStart();
        CurrentMenu=LED_CONTROL;
        }
        break;

        case KI_CHOOSE:
		if(key_event == 1) //按下上键
        {
        //增加数值
        }
        if(key_event == 2) //按下下键
        {
        //减少数值
        }
        if(key_event == 3) //按下上键
        {
        OLED_ShowChar(1, 16, ' ');
        CurrentMenu=KI;
        }
        if(key_event == 4) //按下上键
        {
        MenuStart();
        CurrentMenu=LED_CONTROL;
        }
        break;

        case KD_CHOOSE:
		if(key_event == 1) //按下上键
        {
        //增加数值
        }
        if(key_event == 2) //按下下键
        {
        //减少数值
        }
        if(key_event == 3) //按下上键
        {
        OLED_ShowChar(1, 16, ' ');
        CurrentMenu=KD;
        }
        if(key_event == 4) //按下上键
        {
        MenuStart();
        CurrentMenu=LED_CONTROL;
        }
        break;
    }
}

void StateMachine_ImageMenu(uint8_t key_event)//IMAGE子菜单状态机
{
	if(key_event == 0) 
        return;//无按键则返回

    switch(CurrentMenu)
    {
        case IMAGE_:
		if(key_event == 1||key_event == 2||key_event == 3) 
        {
            return;
        }
        if(key_event == 4) 
        {
            MenuStart();
            CurrentMenu=LED_CONTROL;
        }
        break;
    }
}

void StateMachine_AngleMenu(uint8_t key_event)//ANGLE子菜单状态机
{
	if(key_event == 0) 
        return;//无按键则返回

    switch(CurrentMenu)
    {
        case ANGLE_:
		if(key_event == 1||key_event == 2||key_event == 3) 
        {
            return;
        }
        if(key_event == 4) 
        {
            MenuStart();
            CurrentMenu=LED_CONTROL;
        }
        break;
    }
}
