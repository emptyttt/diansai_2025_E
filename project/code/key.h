#ifndef __KEY_H
#define __KEY_H
#include "zf_common_headfile.h"                 // Device header

void Key_Init(void);
uint8_t Key_GetNum(void);
void Interaction(void);
void Display(void); 
extern int32_t B_KP,B_KD;
extern uint8_t Car_Move_Flag;
extern uint8_t Circle_Count;  // 圈数设定变量，范围1-5
#endif
