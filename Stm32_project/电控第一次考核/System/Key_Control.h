#ifndef __MENU_H
#define __MENU_H

#define START 0
#define RESET 1
#define LED_CONTROL 2
#define CHOOSE 3
#define CANCEL 4


char MenuStart (void);
void Key_Up(void);
void Key_Down(void);
void Key_Enter(void);
void Key_Back(void);
void Key_LongUp(void);
void Key_LongDown(void);


#endif
