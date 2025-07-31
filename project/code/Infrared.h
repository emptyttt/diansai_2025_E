#ifndef __INFRARED_H
#define __INFRARED_H
#include "zf_common_headfile.h"                // Device header
void motor_control(float pid_output,int initial_speed);
void Infrared_Init(void);
void Infrared_BitGet(void);
int32_t Angle_PID(float Aim_Angle,float Now_Angle);
extern int16_t position_error;
#endif
