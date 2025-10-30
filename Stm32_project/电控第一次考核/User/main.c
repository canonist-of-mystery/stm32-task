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

typedef enum {
    STATE_LINE1 = 0,
    STATE_LINE2 = 1,
    STATE_LINE3 = 2,
    STATE_LINE4 = 3
} CursorState;

// 全局变量定义
short Key_Num, key_event, CurrentMenu;
short LED_Direction = POSITIVE;  // 默认方向
short LED_Speed = FIRST;     // 默认速度

void StateMachine(uint8_t key_event);
void StateMachine_LEDMenu(uint8_t key_event);
short Num;
short Num_kp_c=0;//定义kp的整数部分
short Num_ki_c=0;//定义ki的整数部分
short Num_kd_c=0;//定义kd的整数部分
short Num_kp=0;//定义kp的小数部分
short Num_ki=0;//定义ki的小数部分
short Num_kd=0;//定义kd的小数部分
short Encoder_Count_c=0;
short Encoder_Count=0;
char state=0;
char ch=0;//表示0的右侧也就是正数部分，1是负数部分
	

int main(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    LED_Init();
    OLED_Init();
    Key_Init();
    Timer_Init();
	Encoder_Init();
    
    
    		MenuStart();
    CurrentMenu = START;
    while(1)
    {

        Key_Up();
        Key_Down();
        Key_Enter();
        Key_Back();
		if(CurrentMenu == CHOOSE_KP&&state==1||CurrentMenu == CHOOSE_KP&&state==2)
		{
		if(state==2)//顺时针旋转
			{
				if(ch==0)//正数
				{
						if(Num_kp==9)
					{
						Num_kp+=Encoder_Get();
						Num_kp_c++;
					}
						if(Num_kp!=9)
					{
						Num_kp+=Encoder_Get();
					}
						if(Num_kp > 9) Num_kp %= 10;//把10换成0
				}
				if(ch==1)
				{
					if(Num_kp!=0)
					{
						Num_kp-=Encoder_Get();
						if(Num_kp_c==0&&Num_kp==0)
						{
							Num_kp=0;
							ch=2;
						}
					}
					else if(Num_kp==0)
					{
						Num_kp=9;
						Num_kp_c--;
					}
					//尝试把0-变成0
				}
				if(ch==2)
				{		
					Num_kp+=Encoder_Get();
					ch=0;
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
				
			}
			if(state==1)//逆时针旋转
			{
				if(ch==0)
				{
					if(Num_kp!=0)
					{
						Num_kp-=Encoder_Get();
						if(Num_kp_c==0&&Num_kp==0)
						{
							Num_kp=0;
							ch=2;
						}
					}
					else if(Num_kp==0)
					{
						Num_kp=9;
						Num_kp_c--;
					}
					
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
					
				if(ch==1)
				{
						if(Num_kp==9)
						{
							Num_kp+=Encoder_Get();
							Num_kp_c++;
						}
						if(Num_kp!=9)
						{
							//if(Num_kp==0&&Num_kp_c==0)
							//Num_kp_c=-Num_kp_c;
							Num_kp+=Encoder_Get();
						}
						if(Num_kp > 9) Num_kp %= 10;//把10换成0
				}
				
				if(ch==2)
				{		
					Num_kp+=Encoder_Get();
					ch=1;
				}
			}
			if(state==2)//顺时针旋转
			{
				if(ch==0)//正数
				{
						if(Num_ki==9)
					{
						Num_ki+=Encoder_Get();
						Num_ki_c++;
					}
						if(Num_ki!=9)
					{
						Num_ki+=Encoder_Get();
					}
						if(Num_ki > 9) Num_ki %= 10;//把10换成0
				}
				if(ch==1)
				{
					if(Num_ki!=0)
					{
						Num_ki-=Encoder_Get();
						if(Num_ki_c==0&&Num_ki==0)
						{
							Num_ki=0;
							ch=2;
						}
					}
					else if(Num_ki==0)
					{
						Num_ki=9;
						Num_ki_c--;
					}
					//尝试把0-变成0
				}
				if(ch==2)
				{		
					Num_ki+=Encoder_Get();
					ch=0;
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
				
			}
			if(state==1)//逆时针旋转
			{
				if(ch==0)
				{
					if(Num_ki!=0)
					{
						Num_ki-=Encoder_Get();
						if(Num_ki_c==0&&Num_ki==0)
						{
							Num_ki=0;
							ch=2;
						}
					}
					else if(Num_ki==0)
					{
						Num_ki=9;
						Num_ki_c--;
					}
					
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
					
				if(ch==1)
				{
						if(Num_ki==9)
						{
							Num_ki+=Encoder_Get();
							Num_ki_c++;
						}
						if(Num_ki!=9)
						{
							//if(Num_kp==0&&Num_kp_c==0)
							//Num_kp_c=-Num_kp_c;
							Num_ki+=Encoder_Get();
						}
						if(Num_ki > 9) Num_ki %= 10;//把10换成0
				}
				
				if(ch==2)
				{		
					Num_ki+=Encoder_Get();
					ch=1;
				}
			}
			if(ch==1)OLED_ShowChar(2, 12, '-');
			if(ch==0)OLED_ShowChar(2, 12, '+');
			if(ch==2) OLED_ShowChar(2, 12, ' ');
			OLED_ShowNum(2,13,Num_kp_c,1);
			OLED_ShowChar(2, 14, '.');
			OLED_ShowNum(2,15,Num_kp,1);
			//if(Num_kp_c<0||ch==1) 
			state=0;
		}
		if(CurrentMenu == CHOOSE_KI&&state==1||CurrentMenu == CHOOSE_KI&&state==2)
		{
		if(state==2)//顺时针旋转
			{
				if(ch==0)//正数
				{
						if(Num_ki==9)
					{
						Num_ki+=Encoder_Get();
						Num_ki_c++;
					}
						if(Num_ki!=9)
					{
						Num_ki+=Encoder_Get();
					}
						if(Num_ki > 9) Num_ki %= 10;//把10换成0
				}
				if(ch==1)
				{
					if(Num_ki!=0)
					{
						Num_ki-=Encoder_Get();
						if(Num_ki_c==0&&Num_ki==0)
						{
							Num_ki=0;
							ch=2;
						}
					}
					else if(Num_ki==0)
					{
						Num_ki=9;
						Num_ki_c--;
					}
					//尝试把0-变成0
				}
				if(ch==2)
				{		
					Num_ki+=Encoder_Get();
					ch=0;
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
				
			}
			if(state==1)//逆时针旋转
			{
				if(ch==0)
				{
					if(Num_ki!=0)
					{
						Num_ki-=Encoder_Get();
						if(Num_ki_c==0&&Num_ki==0)
						{
							Num_ki=0;
							ch=2;
						}
					}
					else if(Num_ki==0)
					{
						Num_ki=9;
						Num_ki_c--;
					}
					
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
					
				if(ch==1)
				{
						if(Num_ki==9)
						{
							Num_ki+=Encoder_Get();
							Num_ki_c++;
						}
						if(Num_ki!=9)
						{
							//if(Num_kp==0&&Num_kp_c==0)
							//Num_kp_c=-Num_kp_c;
							Num_ki+=Encoder_Get();
						}
						if(Num_ki > 9) Num_ki %= 10;//把10换成0
				}
				
				if(ch==2)
				{		
					Num_ki+=Encoder_Get();
					ch=1;
				}
			}
			if(ch==1)OLED_ShowChar(3, 12, '-');
			if(ch==0)OLED_ShowChar(3, 12, '+');
			if(ch==2) OLED_ShowChar(3, 12, ' ');
			OLED_ShowNum(3,13,Num_ki_c,1);
			OLED_ShowChar(3, 14, '.');
			OLED_ShowNum(3,15,Num_ki,1);
			//if(Num_kp_c<0||ch==1) 
			state=0;
		}
		if(CurrentMenu == CHOOSE_KD&&state==1||CurrentMenu == CHOOSE_KD&&state==2)
		{
		if(state==2)//顺时针旋转
			{
				if(ch==0)//正数
				{
						if(Num_kd==9)
					{
						Num_kd+=Encoder_Get();
						Num_kd_c++;
					}
						if(Num_kd!=9)
					{
						Num_kd+=Encoder_Get();
					}
						if(Num_kd > 9) Num_kd %= 10;//把10换成0
				}
				if(ch==1)
				{
					if(Num_kd!=0)
					{
						Num_kd-=Encoder_Get();
						if(Num_kd_c==0&&Num_kd==0)
						{
							Num_kd=0;
							ch=2;
						}
					}
					else if(Num_kd==0)
					{
						Num_kd=9;
						Num_kd_c--;
					}
					//尝试把0-变成0
				}
				if(ch==2)
				{		
					Num_kd+=Encoder_Get();
					ch=0;
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
				
			}
			if(state==1)//逆时针旋转
			{
				if(ch==0)
				{
					if(Num_kd!=0)
					{
						Num_kd-=Encoder_Get();
						if(Num_kd_c==0&&Num_kd==0)
						{
							Num_kd=0;
							ch=2;
						}
					}
					else if(Num_kd==0)
					{
						Num_kd=9;
						Num_kd_c--;
					}
					
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
					
				if(ch==1)
				{
						if(Num_kd==9)
						{
							Num_kd+=Encoder_Get();
							Num_kd_c++;
						}
						if(Num_kd!=9)
						{
							//if(Num_kp==0&&Num_kp_c==0)
							//Num_kp_c=-Num_kp_c;
							Num_kd+=Encoder_Get();
						}
						if(Num_kd > 9) Num_kd %= 10;//把10换成0
				}
				
				if(ch==2)
				{		
					Num_kd+=Encoder_Get();
					ch=1;
				}
			}
			if(ch==1)OLED_ShowChar(4, 12, '-');
			if(ch==0)OLED_ShowChar(4, 12, '+');
			if(ch==2) OLED_ShowChar(4, 12, ' ');
			OLED_ShowNum(4,13,Num_kd_c,1);
			OLED_ShowChar(4, 14, '.');
			OLED_ShowNum(4,15,Num_kd,1);
			//if(Num_kp_c<0||ch==1) 
			state=0;
		}
		/*if(CurrentMenu == CHOOSE_KI)
		{
			//Num_ki_c+=Encoder_Get_c();
			Num_ki+=Encoder_Get();
			if (Num_ki_c < 0)
			{
				OLED_ShowChar(3, 12, '-');
				Num_ki = -Num_ki;
				Num_ki_c = -Num_ki_c;
			}
			if (Num_ki_c == 0)
			{
				OLED_ShowChar(3,12, '+');
			}
			else
			{
				OLED_ShowChar(3, 12, '+');
			}
			OLED_ShowNum(3,13,Num_ki_c,1);
			OLED_ShowChar(3, 14, '.');
			OLED_ShowNum(3,15,Num_ki,1);
		}
		if(CurrentMenu == CHOOSE_KD)
		{
			Num_kd+=Encoder_Get();
		    //Num_kd_c+=Encoder_Get_c();
			if (Num_kd_c < 0)
			{
				OLED_ShowChar(4, 12, '-');
				Num_kd = -Num_kd;
				Num_kd_c = -Num_kd_c;
			}
			if (Num_kd_c == 0)
			{
				OLED_ShowChar(4,12, '+');
			}
			else
			{
				OLED_ShowChar(4, 12, '+');
			}
			OLED_ShowNum(4,13,Num_kd_c,1);
			OLED_ShowChar(4, 14, '.');
			OLED_ShowNum(4,15,Num_kd,1);
		}*/
		
			if(CurrentMenu ==CHOOSE_KP)
		{
			if(Key_Check(KEY_3, KEY_SINGLE)) {
        Delay_ms(5); // 确认键事件
			if(ch==0)//正数
				{
						if(Num_kp==9)
					{
						Num_kp++;
						Num_kp_c++;
					}
						if(Num_kp!=9)
					{
						Num_kp++;
					}
						if(Num_kp > 9) Num_kp %= 10;//把10换成0
				}
				if(ch==1)
				{
					if(Num_kp!=0)
					{
						Num_kp--;
						if(Num_kp_c==0&&Num_kp==0)
						{
							Num_kp=0;
							ch=2;
						}
					}
					else if(Num_kp==0)
					{
						Num_kp=9;
						Num_kp_c--;
					}
					//尝试把0-变成0
				}
				if(ch==2)
				{		
					Num_kp++;
					ch=0;
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
				if(ch==1)OLED_ShowChar(2, 12, '-');
			if(ch==0)OLED_ShowChar(2, 12, '+');
			if(ch==2) OLED_ShowChar(2, 12, ' ');
			OLED_ShowNum(2,13,Num_kp_c,1);
			OLED_ShowChar(2, 14, '.');
			OLED_ShowNum(2,15,Num_kp,1);
				state=0;
			}
		}
		if(CurrentMenu ==CHOOSE_KI)
		{
			if(Key_Check(KEY_3, KEY_SINGLE)) {
        Delay_ms(5); // 确认键事件
			if(ch==0)//正数
				{
						if(Num_ki==9)
					{
						Num_ki++;
						Num_ki_c++;
					}
						if(Num_ki!=9)
					{
						Num_ki++;
					}
						if(Num_ki > 9) Num_ki %= 10;//把10换成0
				}
				if(ch==1)
				{
					if(Num_ki!=0)
					{
						Num_ki--;
						if(Num_ki_c==0&&Num_ki==0)
						{
							Num_ki=0;
							ch=2;
						}
					}
					else if(Num_ki==0)
					{
						Num_ki=9;
						Num_ki_c--;
					}
					//尝试把0-变成0
				}
				if(ch==2)
				{		
					Num_ki++;
					ch=0;
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
				if(ch==1)OLED_ShowChar(3, 12, '-');
			if(ch==0)OLED_ShowChar(3, 12, '+');
			if(ch==2) OLED_ShowChar(3, 12, ' ');
			OLED_ShowNum(3,13,Num_ki_c,1);
			OLED_ShowChar(3, 14, '.');
			OLED_ShowNum(3,15,Num_ki,1);
				state=0;
			}
		}
		if(CurrentMenu ==CHOOSE_KD)
		{
			if(Key_Check(KEY_3, KEY_SINGLE)) {
        Delay_ms(5); // 确认键事件
			if(ch==0)//正数
				{
						if(Num_kd==9)
					{
						Num_kd++;
						Num_kd_c++;
					}
						if(Num_ki!=9)
					{
						Num_kd++;
					}
						if(Num_kd > 9) Num_kd %= 10;//把10换成0
				}
				if(ch==1)
				{
					if(Num_kd!=0)
					{
						Num_kd--;
						if(Num_kd_c==0&&Num_kd==0)
						{
							Num_kd=0;
							ch=2;
						}
					}
					else if(Num_kd==0)
					{
						Num_kd=9;
						Num_kd_c--;
					}
					//尝试把0-变成0
				}
				if(ch==2)
				{		
					Num_kd++;
					ch=0;
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
				if(ch==1)OLED_ShowChar(4, 12, '-');
			if(ch==0)OLED_ShowChar(4, 12, '+');
			if(ch==2) OLED_ShowChar(4, 12, ' ');
			OLED_ShowNum(4,13,Num_kd_c,1);
			OLED_ShowChar(4, 14, '.');
			OLED_ShowNum(4,15,Num_kd,1);
				state=0;
			}
		}
	}
		
			if(CurrentMenu ==CHOOSE_KP)
			{
				if(Key_Check(KEY_4, KEY_SINGLE)) {
        Delay_ms(5); // 确认键事件
				if(ch==0)
				{
					if(Num_kp!=0)
					{
						Num_kp--;
						if(Num_kp_c==0&&Num_kp==0)
						{
							Num_kp=0;
							ch=2;
						}
					}
					else if(Num_kp==0)
					{
						Num_kp=9;
						Num_kp_c--;
					}
					
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
					
				if(ch==1)
				{
						if(Num_kp==9)
						{
							Num_kp++;
							Num_kp_c++;
						}
						if(Num_kp!=9)
						{
							//if(Num_kp==0&&Num_kp_c==0)
							//Num_kp_c=-Num_kp_c;
							Num_kp++;
						}
						if(Num_kp > 9) Num_kp %= 10;//把10换成0
				}
				
				if(ch==2)
				{		
					Num_kp++;
					ch=1;
				}
			
			if(ch==1)OLED_ShowChar(2, 12, '-');
			if(ch==0)OLED_ShowChar(2, 12, '+');
			if(ch==2) OLED_ShowChar(2, 12, ' ');
			OLED_ShowNum(2,13,Num_kp_c,1);
			OLED_ShowChar(2, 14, '.');
			OLED_ShowNum(2,15,Num_kp,1);
			//if(Num_kp_c<0||ch==1) 
			state=0;
			}
		}
			if(CurrentMenu ==CHOOSE_KI)
			{
				if(Key_Check(KEY_4, KEY_SINGLE)) {
        Delay_ms(5);
				if(ch==0)
				{
					if(Num_ki!=0)
					{
						Num_ki--;
						if(Num_ki_c==0&&Num_ki==0)
						{
							Num_ki=0;
							ch=2;
						}
					}
					else if(Num_ki==0)
					{
						Num_ki=9;
						Num_ki_c--;
					}
					
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
					
				if(ch==1)
				{
						if(Num_ki==9)
						{
							Num_ki++;
							Num_ki_c++;
						}
						if(Num_ki!=9)
						{
							//if(Num_kp==0&&Num_kp_c==0)
							//Num_kp_c=-Num_kp_c;
							Num_ki++;
						}
						if(Num_ki > 9) Num_ki %= 10;//把10换成0
				}
				
				if(ch==2)
				{		
					Num_ki++;
					ch=1;
				}
			
			if(ch==1)OLED_ShowChar(3, 12, '-');
			if(ch==0)OLED_ShowChar(3, 12, '+');
			if(ch==2) OLED_ShowChar(3, 12, ' ');
			OLED_ShowNum(3,13,Num_ki_c,1);
			OLED_ShowChar(3, 14, '.');
			OLED_ShowNum(3,15,Num_ki,1);
			//if(Num_kp_c<0||ch==1) 
			state=0;
			}
			}
			if(CurrentMenu ==CHOOSE_KD)
			{
				if(Key_Check(KEY_4, KEY_SINGLE)) {
        Delay_ms(5);
				if(ch==0)
				{
					if(Num_kd!=0)
					{
						Num_kd--;
						if(Num_kd_c==0&&Num_kd==0)
						{
							Num_kd=0;
							ch=2;
						}
					}
					else if(Num_kd==0)
					{
						Num_kd=9;
						Num_kd_c--;
					}
					
					//if(Num_kp <0) Num_kp %= 10;//尝试把0-变成0
				}
					
				if(ch==1)
				{
						if(Num_kd==9)
						{
							Num_kd++;
							Num_kd_c++;
						}
						if(Num_kd!=9)
						{
							//if(Num_kp==0&&Num_kp_c==0)
							//Num_kp_c=-Num_kp_c;
							Num_kd++;
						}
						if(Num_kd > 9) Num_kd %= 10;//把10换成0
				}
				
				if(ch==2)
				{		
					Num_kd++;
					ch=1;
				}
			
			if(ch==1)OLED_ShowChar(4, 12, '-');
			if(ch==0)OLED_ShowChar(4, 12, '+');
			if(ch==2) OLED_ShowChar(4, 12, ' ');
			OLED_ShowNum(4,13,Num_kd_c,1);
			OLED_ShowChar(4, 14, '.');
			OLED_ShowNum(4,15,Num_kd,1);
			//if(Num_kp_c<0||ch==1) 
			state=0;
			}
			}
		}
		
		

	
        
    


void TIM2_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
    {
        Key_Tick();
		//Key_LongUp();
		//Key_LongDown();
        
        // 统一的LED控制逻辑
        if(CurrentMenu == START || CurrentMenu == RESET)
        {
            // 主菜单显示默认效果
            LED_Tick_500();
        }
        else if(CurrentMenu == LED_CONTROL || CurrentMenu == CHOOSE || CurrentMenu == START||
                CurrentMenu == POSITIVE || CurrentMenu == REVERSE ||
                CurrentMenu == FIRST || CurrentMenu == SECOND || CurrentMenu == THIRD||CurrentMenu == IMAGE||
		CurrentMenu == ANGLE|| CurrentMenu == DIRECTION
		||CurrentMenu==PID|| CurrentMenu ==KP|| CurrentMenu ==CHOOSE_KP || CurrentMenu ==CHOOSE_KI
		|| CurrentMenu ==CHOOSE_KD|| CurrentMenu ==PID_KI|| CurrentMenu ==PID_KD)
        {
            // 根据速度和方向组合控制LED
            if(LED_Speed == FIRST)
            {
                if(LED_Direction == POSITIVE)
                    LED_Tick_500();
                else
                    LED_Tick_500F();
            }
            else if(LED_Speed == SECOND)
            {
                if(LED_Direction == POSITIVE)
                    LED_Tick_1000();
                else
                    LED_Tick_1000F();
            }
            else if(LED_Speed == THIRD)
            {
                if(LED_Direction == POSITIVE)
                    LED_Tick_200();
                else
                    LED_Tick_200F();
            }
			}
		
		
        
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    
}
	}

	
	