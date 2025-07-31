#ifndef __ENCODER_H
#define __ENCODER_H
#include "zf_common_headfile.h"

void Encoder_Init(void);

// 获取编码器脉冲增量（位置变化量）
int32_t Encoder1_Get(void);
int32_t Encoder2_Get(void);

// 获取编码器转速 (RPM)
float Encoder1_GetSpeed_RPM(void);
float Encoder2_GetSpeed_RPM(void);

int32_t Speed_PID(int32_t target, int32_t real);

#endif
