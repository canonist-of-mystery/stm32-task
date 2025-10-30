#ifndef __KEY_H
#define __KEY_H

#define KEY_HOLD      0x01
#define KEY_DOWN      0x02
#define KEY_UP      0x04
#define KEY_SINGLE      0x08
#define KEY_DOUBLE      0x10
#define KEY_LONG      0x20
#define KEY_REPEAT     0x40

#define KEY_COUNT  6
#define KEY_1        0
#define KEY_2        1
#define KEY_3        2
#define KEY_4        3
#define KEY_5        4
#define KEY_6        5



void Key_Init(void);
short Key_GetNum(void);
void Key_Tick(void);
short Key_MoveUp(void);
short Key_MoveDown(void);
void Key1_SetMode(char Mode);
char Key_Check(char n,char Flag);
char Key_GetState2(void);
#endif
