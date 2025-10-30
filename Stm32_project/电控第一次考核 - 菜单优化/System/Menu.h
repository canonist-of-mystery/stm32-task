#ifndef __MENU_H
#define __MENU_H



// 菜单显示函数
char MenuStart(void);
char MenuShow(void);
char MenuBack(void);
char MenuChoose(void);
char MenuPid(void);
void kpcontrol(char state,char ch, short Num_kp,short Num_kp_c);//
void kicontrol(char state,char ch, short Num_ki,short Num_ki_c);
void kdcontrol(char state,char ch, short Num_kd,short Num_kd_c);
void ImageShow(void);
void AngleShow(void);
void kddown(char ch, short Num_kd,short Num_kd_c);
void kidown(char ch, short Num_ki,short Num_ki_c);
void kpdown(char ch, short Num_kp,short Num_kp_c);
void kdup(char ch, short Num_kd,short Num_kd_c);
void kiup(char ch, short Num_ki,short Num_ki_c);
void kpup(char ch, short Num_kp,short Num_kp_c);


#endif
