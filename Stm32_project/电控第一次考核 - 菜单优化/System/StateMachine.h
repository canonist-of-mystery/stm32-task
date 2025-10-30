#ifndef __MENU_H
#define __MENU_H

#define START 0
#define RESET 1
#define LED_CONTROL 2
#define CHOOSE 3
#define CANCEL 4

void StateMachine(uint8_t key_event);
void StateMachine_LEDMenu(uint8_t key_event);
void StateMachine_LEDMenu_Choose(void);
void StateMachine_AngleMenu(uint8_t key_event);
void StateMachine_ImageMenu(uint8_t key_event);


#endif
