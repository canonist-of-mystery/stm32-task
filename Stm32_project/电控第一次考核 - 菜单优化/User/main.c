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

#define KEY_PRESSED 1
#define KEY_UNPRESSED 0

#define KEY_HOLD         0x01//按住不放
#define KEY_DOWN         0x02//按下时刻
#define KEY_UP           0x04//松开时刻
#define KEY_SINGLE       0x08//单击
#define KEY_DOUBLE       0x10//双击
#define KEY_LONG         0x20//长按
#define KEY_REPEAT       0x40//重复

#define KEY_TIME_DOUBLE 200
#define KEY_TIME_LONG 2000
#define KEY_TIME_REPEAT 100

#define KEY_COUNT     4
#define KEY_1        5//UP键
#define KEY_2      6//DOWN键
#define KEY_3     7//ENTER键
#define KEY_4      8//BACK键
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
short Key_Num;
short Encoder_Count;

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
       if(Key_Check(KEY_UP, KEY_REPEAT))
       {
        Delay_ms(5);// 消抖
        //连续加0.1

       }
       if(Key_Check(KEY_DOWN, KEY_REPEAT))
       {
        Delay_ms(5);// 消抖
        //连续减0.1

       }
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

	
void EXTI0_IRQHandler(void)//旋转编码器中断Line0
{
	if(EXTI_GetITStatus(EXTI_Line0)==SET)
	{
        if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)==1)
        {
            if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==0)
		{
			Delay_ms(5);
			//Encoder_Count++;顺时针正向增加操作
			
		}
        }
		EXTI_ClearITPendingBit(EXTI_Line0);
	}
}

void EXTI1_IRQHandler(void)//旋转编码器中断Line1
{
	if(EXTI_GetITStatus(EXTI_Line1)==SET)
	{
        if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==1)
        {
            if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)==0)
		{
			Delay_ms(5);
			//Encoder_Count++;逆时针反向减小操作
		}
        }
		EXTI_ClearITPendingBit(EXTI_Line1);
	}
}
