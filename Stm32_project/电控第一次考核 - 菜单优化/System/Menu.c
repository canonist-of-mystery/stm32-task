#include "stm32f10x.h"                  // Device header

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
