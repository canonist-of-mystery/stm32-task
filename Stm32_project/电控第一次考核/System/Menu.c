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
extern short Num_kp_c;//定义kp的整数部分
extern short Num_ki_c;//定义ki的整数部分
extern short Num_kd_c;//定义kd的整数部分
extern short Num_kp;//定义kp的小数部分
extern short Num_ki;//定义ki的小数部分
extern short Num_kd;//定义kd的小数部分
char MenuShow(void)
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
    
    return LED_CONTROL;
}
char MenuBack(void)
{
	OLED_Clear();
    OLED_ShowString(1, 2, "LED Control");
    OLED_ShowChar(1, 1, '>');
    OLED_ShowString(2, 2, "PID");
    OLED_ShowString(3, 2, "Image");
	OLED_ShowString(4, 2, "Angle");
}
char MenuPid(void)
{
	OLED_Clear();
    OLED_ShowString(1, 1, "PID");
    OLED_ShowChar(2, 1, '>');
    OLED_ShowString(2, 2, "kp");
	//OLED_ShowChar(2, 12, '+');
	OLED_ShowNum(2,12,Num_kp_c,1);
	OLED_ShowChar(2, 14, '.');
	OLED_ShowNum(2,15,Num_kp,1);
    OLED_ShowString(3, 2, "ki");
	OLED_ShowChar(3, 12, '+');
	OLED_ShowNum(3,13,Num_ki_c,1);
	OLED_ShowChar(3, 14, '.');
	OLED_ShowNum(3,15,Num_ki,1);
	OLED_ShowString(4, 2, "kd");
	OLED_ShowChar(4, 12, '+');
	OLED_ShowNum(4,13,Num_kd_c,1);
	OLED_ShowChar(4, 14, '.');
	OLED_ShowNum(4,15,Num_kd,1); 
}

void kpcontrol(char state,char ch, short Num_kp,short Num_kp_c)//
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
			if(ch==1)OLED_ShowChar(2, 12, '-');
			if(ch==0)OLED_ShowChar(2, 12, '+');
			if(ch==2) OLED_ShowChar(2, 12, ' ');
			OLED_ShowNum(2,13,Num_kp_c,1);
			OLED_ShowChar(2, 14, '.');
			OLED_ShowNum(2,15,Num_kp,1);
			//if(Num_kp_c<0||ch==1) 
			state=0;
				
		}

		void kicontrol(char state,char ch, short Num_ki,short Num_ki_c)//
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

		void kdcontrol(char state,char ch, short Num_kd,short Num_kd_c)//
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

void ImageShow(void)
{
	OLED_Clear();
    OLED_ShowString(1, 1, "Image");
    OLED_ShowChar(2, 1, '>');
    OLED_ShowString(2, 2, "Image");
}
void AngleShow(void)
{
	OLED_Clear();
    OLED_ShowString(1, 1, "Angle");
    OLED_ShowChar(2, 1, '>');
    OLED_ShowString(2, 2, "Angle");
}

void kpdown(char ch, short Num_kp,short Num_kp_c)
{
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
}

void kidown(char ch, short Num_ki,short Num_ki_c)
{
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
                if(ch==1)OLED_ShowChar(2, 12, '-');
                if(ch==0)OLED_ShowChar(2, 12, '+');
                if(ch==2) OLED_ShowChar(2, 12, ' ');
                OLED_ShowNum(2,13,Num_ki_c,1);
                OLED_ShowChar(2, 14, '.');
                OLED_ShowNum(2,15,Num_ki,1);
}
void kddown(char ch, short Num_kd,short Num_kd_c)
{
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
                if(ch==1)OLED_ShowChar(2, 12, '-');
                if(ch==0)OLED_ShowChar(2, 12, '+');
                if(ch==2) OLED_ShowChar(2, 12, ' ');
                OLED_ShowNum(2,13,Num_kd_c,1);
                OLED_ShowChar(2, 14, '.');
                OLED_ShowNum(2,15,Num_kd,1);


}

void kdup(char ch, short Num_kd,short Num_kd_c)
{ if(ch==0)//正数
				{
						if(Num_kd==9)
					{
						Num_kd++;
						Num_kd_c++;
					}
						if(Num_kd!=9)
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
                if(ch==1)OLED_ShowChar(2, 12, '-');
                if(ch==0)OLED_ShowChar(2, 12, '+');
                if(ch==2) OLED_ShowChar(2, 12, ' ');
                OLED_ShowNum(2,13,Num_kd_c,1);
                OLED_ShowChar(2, 14, '.');
                OLED_ShowNum(2,15,Num_kd,1);
}
 
 void kiup(char ch, short Num_ki,short Num_ki_c)
 {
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
                if(ch==1)OLED_ShowChar(2, 12, '-');
                if(ch==0)OLED_ShowChar(2, 12, '+');
                if(ch==2) OLED_ShowChar(2, 12, ' ');
                OLED_ShowNum(2,13,Num_ki_c,1);
                OLED_ShowChar(2, 14, '.');
                OLED_ShowNum(2,15,Num_ki,1);

 }

  void kpup(char ch, short Num_kp,short Num_kp_c)
  {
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
  }
