#include "stm32f10x.h"
#include "OLED.h"
#include "Key.h"
#include "Delay.h"
#include "Timer.h"
#include "LED.h"
#include "Menu.h"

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
extern short Num_kp_c;//定义kp的整数部分
extern short Num_ki_c;//定义ki的整数部分
extern short Num_kd_c;//定义kd的整数部分
extern short Num_kp;//定义kp的小数部分
extern short Num_ki;//定义ki的小数部分
extern short Num_kd;//定义kd的小数部分
extern short LED_Direction;
short  flag=0;
extern char ch;
short KDDOWN_Count,KPDOWN_Count,KIDOWN_Count,KDUP_Count,KPUP_Count,KIUP_Count;
    static short current_state = STATE_LINE1;
void StateMachine(uint8_t key_event)
{
    //static short current_state = STATE_LINE1;
    
    if(key_event == 0) return;
    
    switch(current_state) 
    {
        case STATE_LINE1:
            if(key_event == 1) {
                OLED_ShowChar(1, 1, ' ');
                current_state = STATE_LINE4;
                OLED_ShowChar(4, 1, '>');
				CurrentMenu=ANGLE;
            }
            else if(key_event == 2) {
                OLED_ShowChar(1, 1, ' ');
                current_state = STATE_LINE2;
                OLED_ShowChar(2, 1, '>');
				CurrentMenu=PID;
            }
            else if(key_event == 3) {
                MenuShow();
                CurrentMenu = LED_CONTROL;
            }
            break;
            
        case STATE_LINE2:
            if(key_event == 1) {
                OLED_ShowChar(2, 1, ' ');
                current_state = STATE_LINE1;
                OLED_ShowChar(1, 1, '>');
				CurrentMenu=START;
            }
            else if(key_event == 2) {
                OLED_ShowChar(2, 1, ' ');
                current_state = STATE_LINE3;
                OLED_ShowChar(3, 1, '>');
				CurrentMenu=IMAGE;
            }
            else if(key_event == 3) {
                MenuPid();
                CurrentMenu=KP;
                break;
            }
            break;
            
        case STATE_LINE3:
            if(key_event == 1) {
                OLED_ShowChar(3, 1, ' ');
                current_state = STATE_LINE2;
                OLED_ShowChar(2, 1, '>');
				CurrentMenu=PID;
            }
            else if(key_event == 2) {
                OLED_ShowChar(3, 1, ' ');
                current_state = STATE_LINE4;
                OLED_ShowChar(4, 1, '>');
				CurrentMenu=ANGLE;
            }
             else if(key_event == 3) {
                ImageShow();
                CurrentMenu=IMAGESHOW;
                break;
            }
            break;
            
        case STATE_LINE4:
            if(key_event == 1) {
                OLED_ShowChar(4, 1, ' ');
                current_state = STATE_LINE3;
                OLED_ShowChar(3, 1, '>');
				CurrentMenu=IMAGE;
            }
            else if(key_event == 2) {
                OLED_ShowChar(4, 1, ' ');
                current_state = STATE_LINE1;
                OLED_ShowChar(1, 1, '>');
				CurrentMenu=START;
            }
            else if(key_event == 3) {
                AngleShow();
                CurrentMenu=ANGLESHOW;
                break;
            }
            break;
		
    }
}
void StateMachine_ImageMenu(uint8_t key_event)
{
	switch(key_event)
	case 4:
		MenuStart();
    CurrentMenu = START;
	current_state = STATE_LINE1;
	
}
void StateMachine_AngleMenu(uint8_t key_event)
{
	switch(key_event)
	case 4:
		MenuStart();
    CurrentMenu = START;
		current_state = STATE_LINE1;
}
void StateMachine_LEDMenu(uint8_t key_event)
{
    static short current_state_LED = LED_LINE1;
    
    if(key_event == 0) return;
    
    switch(CurrentMenu)
    {
        case LED_CONTROL:
            switch(key_event)
            {
                case 1: // 上键
                    if(current_state_LED == LED_LINE1) {
                        OLED_ShowChar(2, 1, ' ');
                        current_state_LED = LED_LINE2;
                        OLED_ShowChar(3, 1, '>');
						CurrentMenu=DIRECTION;
						
                    }
					else if(current_state_LED == LED_LINE2) {
                        OLED_ShowChar(3, 1, ' ');
                        current_state_LED = LED_LINE1;
                        OLED_ShowChar(2, 1, '>');
						
                    }
                    break;
                    
                case 2: // 下键
                    if(current_state_LED == LED_LINE2) {
                        OLED_ShowChar(3, 1, ' ');
                        current_state_LED = LED_LINE1;
                        OLED_ShowChar(2, 1, '>');
						
                    }
					else if(current_state_LED == LED_LINE1) {
                        OLED_ShowChar(2, 1, ' ');
                        current_state_LED = LED_LINE2;
                        OLED_ShowChar(3, 1, '>');
						CurrentMenu=DIRECTION;
						
                    }
                    break;
                    
                case 3: // 确认键
                    if(current_state_LED == LED_LINE1) {
                        CurrentMenu = CHOOSE; // 进入速度编辑
                        OLED_ShowChar(1, 16, 'E');
                    }
                    else if(current_state_LED == LED_LINE2) {
                        CurrentMenu = POSITIVE; // 进入方向编辑
                        OLED_ShowChar(1, 16, 'E');
                    }
                    break;
                    
                case 4: // 返回键
                    MenuBack();
                    CurrentMenu = START;
                    break;
            }
            break;
            
        case CHOOSE: // 速度编辑模式
            switch(key_event)
            {
                case 1: // 上键 - 加速
                    if(LED_Speed == FIRST) {
                        LED_Speed = SECOND;
                        OLED_ShowChar(2, 15, '1');
                    }
                    else if(LED_Speed == SECOND) {
                        LED_Speed = THIRD;
                        OLED_ShowChar(2, 15, '2');
                    }else if(LED_Speed == THIRD) {
                        LED_Speed = FIRST;
                        OLED_ShowChar(2, 15, '0');
                    }
                    break;
                    
                case 2: // 下键 - 减速
                    if(LED_Speed == THIRD) {
                        LED_Speed = SECOND;
                        OLED_ShowChar(2, 15, '1');
                    }
                    else if(LED_Speed == SECOND) {
                        LED_Speed = FIRST;
                        OLED_ShowChar(2, 15, '0');
                    }
					else if(LED_Speed == FIRST) {
                        LED_Speed = THIRD;
                        OLED_ShowChar(2, 15, '2');
                    }
                    break;
                    
                case 3: // 确认键 - 退出编辑
                    OLED_ShowChar(1, 16, ' ');
                    CurrentMenu = LED_CONTROL;
                    break;
                    
                case 4: // 返回键 - 退出编辑
                    OLED_Clear();
					OLED_ShowString(1, 2, "LED Control");
					OLED_ShowChar(1, 1, '>');
					OLED_ShowString(2, 2, "PID");
					OLED_ShowString(3, 2, "Image");
					OLED_ShowString(4, 2, "Angle");
                    CurrentMenu = START;
                    break;
            }
            break;
			
		case DIRECTION: // 速度编辑模式
				switch(key_event)
            {
				case 1: // 上键
                    if(current_state_LED == LED_LINE1) {
                        OLED_ShowChar(2, 1, ' ');
                        current_state_LED = LED_LINE2;
                        OLED_ShowChar(3, 1, '>');
						CurrentMenu=DIRECTION;
                    }
					else if(current_state_LED == LED_LINE2) {
                        OLED_ShowChar(3, 1, ' ');
                        current_state_LED = LED_LINE1;
                        OLED_ShowChar(2, 1, '>');
						CurrentMenu=LED_CONTROL;
                    }
                    break;
                    
                case 2: // 下键
                    if(current_state_LED == LED_LINE2) {
                        OLED_ShowChar(3, 1, ' ');
                        current_state_LED = LED_LINE1;
                        OLED_ShowChar(2, 1, '>');
						CurrentMenu=LED_CONTROL;
                    }
					else if(current_state_LED == LED_LINE1) {
                        OLED_ShowChar(2, 1, ' ');
                        current_state_LED = LED_LINE2;
                        OLED_ShowChar(3, 1, '>');
						CurrentMenu=DIRECTION;
                    }
                    break;
				case 3: // 确认键 - 退出编辑
                    OLED_ShowChar(1, 16, ' ');
					if(flag==1)
					{
						CurrentMenu =REVERSE;
						flag=1;
					}
					else
					{
						CurrentMenu =POSITIVE;
						flag=0;
					}
				   
				
				
				break;
			}
			break;
            
        case POSITIVE: // 方向编辑模式（正转）
            switch(key_event)
            {
                case 1: // 上键 - 切换方向
					LED_Direction = REVERSE;
                    OLED_ShowChar(3, 15, '1'); // 显示反向
                    CurrentMenu = REVERSE;
				flag=1;
				//LED_Direction == RIGHT;
                    break;
                case 2: // 下键 - 切换方向
                    LED_Direction = REVERSE;
                    OLED_ShowChar(3, 15, '1'); // 显示反向
                    CurrentMenu = REVERSE;
				flag=1;
				//LED_Direction == RIGHT;
                    break;
				
                    
                case 3: // 确认键 - 退出编辑
                    OLED_ShowChar(1, 16, ' ');
                    CurrentMenu = LED_CONTROL;
                    break;
                    
                case 4: // 返回键 - 退出编辑
                    OLED_Clear();
					OLED_ShowString(1, 2, "LED Control");
					OLED_ShowChar(1, 1, '>');
					OLED_ShowString(2, 2, "PID");
					OLED_ShowString(3, 2, "Image");
					OLED_ShowString(4, 2, "Angle");
                    CurrentMenu = START;
                    break;
            }
            break;
            
        case REVERSE: // 方向编辑模式（反转）
            switch(key_event)
            {
                case 1: // 上键 - 切换方向
					LED_Direction = POSITIVE;
                    OLED_ShowChar(3, 15, '0'); // 显示正向
                    CurrentMenu = POSITIVE;
				//LED_Direction == LEFT;
				flag=0;
                    break;
                case 2: // 下键 - 切换方向
                    LED_Direction = POSITIVE;
                    OLED_ShowChar(3, 15, '0'); // 显示正向
                    CurrentMenu = POSITIVE;
				//LED_Direction == LEFT;
				flag=0;
                    break;
                    
                case 3: // 确认键 - 退出编辑
                    OLED_ShowChar(1, 16, ' ');
                    CurrentMenu = LED_CONTROL;
                    break;
                    
                case 4: // 返回键 - 退出编辑
                    OLED_ShowChar(1, 16, ' ');
                    CurrentMenu = LED_CONTROL;
                    break;
            }
            break;
    }
}
void StateMachine_PID(uint8_t key_event)
{
	static short current_state_PID = LED_LINE1;
    if(key_event == 0) return;
	switch(CurrentMenu)
    {
		
        case KP:
            switch(key_event)
            {
                case 1: 
					OLED_ShowChar(2, 1, ' ');// 上键
					OLED_ShowChar(4, 1, '>');
					CurrentMenu=PID_KD;
				break;
				case 2:
					OLED_ShowChar(2, 1, ' ');// 下键
					OLED_ShowChar(3, 1, '>');
					CurrentMenu=PID_KI;
				break;
				case 3:
                    CurrentMenu=CHOOSE_KP;
				break;
				case 4:
					OLED_Clear();
					OLED_ShowString(1, 2, "LED Control");
					OLED_ShowChar(1, 1, '>');
					OLED_ShowString(2, 2, "PID");
					OLED_ShowString(3, 2, "Image");
					OLED_ShowString(4, 2, "Angle");
                    CurrentMenu = START;
				current_state = STATE_LINE1;
                    break;
			}	
			break;
		case PID_KI:
            switch(key_event)
            {
                case 1: 
					OLED_ShowChar(3, 1, ' ');// 上键
					OLED_ShowChar(2, 1, '>');
					CurrentMenu=KP;
				break;
				case 2:
					OLED_ShowChar(3, 1, ' ');// 下键
					OLED_ShowChar(4, 1, '>');
					CurrentMenu=PID_KD;
				break;
				case 3:
					CurrentMenu=CHOOSE_KI;
					break;
				case 4:
					OLED_Clear();
					OLED_ShowString(1, 2, "LED Control");
					OLED_ShowChar(1, 1, '>');
					OLED_ShowString(2, 2, "PID");
					OLED_ShowString(3, 2, "Image");
					OLED_ShowString(4, 2, "Angle");
                    CurrentMenu = START;
				current_state = STATE_LINE1;
                    break;
			}	
			break;
		case PID_KD:
            switch(key_event)
            {
                case 1: 
					OLED_ShowChar(4, 1, ' ');// 上键
					OLED_ShowChar(3, 1, '>');
					CurrentMenu=PID_KI;
				break;
				case 2:
					OLED_ShowChar(4, 1, ' ');// 上键
					OLED_ShowChar(2, 1, '>');
					CurrentMenu=KP;
				break;
				case 3:
					CurrentMenu=CHOOSE_KD;
					break;
				case 4:
					OLED_Clear();
					OLED_ShowString(1, 2, "LED Control");
					OLED_ShowChar(1, 1, '>');
					OLED_ShowString(2, 2, "PID");
					OLED_ShowString(3, 2, "Image");
					OLED_ShowString(4, 2, "Angle");
                    CurrentMenu = START;
				current_state = STATE_LINE1;
                    break;
			}	
			break;
		case CHOOSE_KP:
            switch(key_event)
            {
                case 1: 
                kpup(ch,Num_kp,Num_kp_c);
				break;
				case 2:
                kddown(ch, Num_kd, Num_kd_c);
				break;
				case 3:
					CurrentMenu=KP;
					break;
				case 4:
					OLED_Clear();
					OLED_ShowString(1, 2, "LED Control");
					OLED_ShowChar(1, 1, '>');
					OLED_ShowString(2, 2, "PID");
					OLED_ShowString(3, 2, "Image");
					OLED_ShowString(4, 2, "Angle");
                    CurrentMenu = START;
				current_state = STATE_LINE1;
                    break;
                case 5:
					KPUP_Count++;
                if(KPUP_Count>1000)
                {
                    kpup(ch,Num_kp,Num_kp_c);

                    KPUP_Count=0;

                }
            while(1)
            {
                KPUP_Count++;
                if(KPUP_Count>500)
                {
                    kpup(ch,Num_kp,Num_kp_c);

                    KPUP_Count=0;

                }

            }
                    break;
                case 6:
					KPDOWN_Count++;
                if(KPDOWN_Count>1000)
                {
                    kpdown(ch,Num_kp,Num_kp_c);

                    KPDOWN_Count=0;

                }
            while(1)
            {
                KPDOWN_Count++;
                if(KPDOWN_Count>500)
                {
                    kpdown(ch,Num_kp,Num_kp_c);

                    KPDOWN_Count=0;

                }

            }
                    break;
}
                    break;
				

			//break;
		case CHOOSE_KI:
            switch(key_event)
            {
                 case 1: 
                 kiup(ch, Num_ki, Num_ki_c);
				 break;
				case 2:
                kidown(ch, Num_ki,Num_ki_c);
				break;
				case 3:
					CurrentMenu=PID_KI;
					break;
				case 4:
					OLED_Clear();
					OLED_ShowString(1, 2, "LED Control");
					OLED_ShowChar(1, 1, '>');
					OLED_ShowString(2, 2, "PID");
					OLED_ShowString(3, 2, "Image");
					OLED_ShowString(4, 2, "Angle");
                    CurrentMenu = START;
				current_state = STATE_LINE1;
                    break;
                    case 5:
					KIUP_Count++;
                if(KIUP_Count>1000)
                {
                    kiup(ch,Num_ki,Num_ki_c);

                    KIUP_Count=0;

                }
            while(1)
            {
                KIUP_Count++;
                if(KIUP_Count>500)
                {
                    kiup(ch,Num_ki,Num_ki_c);

                    KIUP_Count=0;

                }

            }
                    break;
                case 6:
					KIDOWN_Count++;
                if(KIDOWN_Count>1000)
                {
                    kidown(ch,Num_ki,Num_ki_c);

                    KIDOWN_Count=0;

                }
            while(1)
            {
                KIDOWN_Count++;
                if(KIDOWN_Count>500)
                {
                    kidown(ch,Num_ki,Num_ki_c);

                    KIDOWN_Count=0;

                }

            }
                    break;
				
			//break;
		case CHOOSE_KD:
            switch(key_event)
            {
                case 1: 
               kdup(ch, Num_kd,Num_kd_c);
				break;
				case 2:
               kddown(ch, Num_kd,Num_kd_c);
				break;
				case 3:
					CurrentMenu=PID_KD;
					break;
				case 4:
					OLED_Clear();
					OLED_ShowString(1, 2, "LED Control");
					OLED_ShowChar(1, 1, '>');
					OLED_ShowString(2, 2, "PID");
					OLED_ShowString(3, 2, "Image");
					OLED_ShowString(4, 2, "Angle");
                    CurrentMenu = START;
				current_state = STATE_LINE1;
                    break;
                    case 5:
					KDUP_Count++;
                if(KDUP_Count>1000)
                {
                    kdup(ch,Num_kd,Num_kd_c);

                    KDUP_Count=0;

                }
            while(1)
            {
                KDUP_Count++;
                if(KDUP_Count>500)
                {
                    kdup(ch,Num_kd,Num_kd_c);

                    KDUP_Count=0;

                }

            }
                    break;
                case 6:
					KDDOWN_Count++;
                if(KDDOWN_Count>1000)
                {
                    kddown(ch,Num_kd,Num_kd_c);

                    KDDOWN_Count=0;

                }
            while(1)
            {
                KDDOWN_Count++;
                if(KDDOWN_Count>500)
                {
                    kddown(ch,Num_kd,Num_kd_c);

                    KDDOWN_Count=0;

                }

            }
                    break;
			}	
			//break;
			
	}
}
	}
