#include "stm32f10x.h"                  // Device header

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
extern short LED_Speed,LED_Direction;
extern short Num;

void MenuStart(void)//主菜单显示
{
	OLED_Clear();
	OLED_ShowString(1, 2, "LED Control");
	OLED_ShowChar(1, 1, '>');
	OLED_ShowString(2, 2, "PID");
	OLED_ShowString(3, 2, "Image");
	OLED_ShowString(4, 2, "Angle");
}
void LEDShow(void)//LED子菜单显示
{
    OLED_Clear();
    OLED_ShowString(1, 1, "LED Control");
    OLED_ShowChar(2, 1, '>');
    OLED_ShowString(2, 2, "LED_Speed");
    OLED_ShowString(3, 2, "LED_dir");
    
    // 显示当前速度
    if(LED_Speed == FIRST)
        OLED_ShowChar(2, 15, '0');
    else if(LED_Speed == SECOND)
        OLED_ShowChar(2, 15, '1');
    else if(LED_Speed == THIRD)
        OLED_ShowChar(2, 15, '2');
    
    // 显示当前方向
    if(LED_Direction == POSITIVE)
        OLED_ShowChar(3, 15, '0'); // 正转
    else
        OLED_ShowChar(3, 15, '1'); // 反转
}

void PIDShow(void)//PID子菜单显示
{
	OLED_Clear();
    OLED_ShowString(1, 1, "PID");
    OLED_ShowChar(2, 1, '>');
    OLED_ShowString(2, 2, "kp");
	OLED_ShowString(3, 2, "ki");
	OLED_ShowString(4, 2, "kd");
}

void ImageShow(void)//IMAGE子菜单显示
{
	OLED_Clear();
    OLED_ShowString(1, 1, "Image");
    OLED_ShowChar(2, 1, '>');
    OLED_ShowString(2, 2, "Image");
}

void AngleShow(void)//ANGLE子菜单显示
{
	OLED_Clear();
    OLED_ShowString(1, 1, "Angle");
    OLED_ShowChar(2, 1, '>');
    OLED_ShowString(2, 2, "Angle");
}
