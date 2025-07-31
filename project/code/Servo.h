#ifndef _SERVO_h_
#define _SERVO_h_

#include "zf_common_headfile.h"
#include "stdint.h"

#define SERVO_NUM 2
#define SERVO_ABOVE 0  // 上方舵机，pwm通道1,A17
#define SERVO_BELOW 1  // 下方舵机，pwm通道2,A18

#define PWM_SERVO_ABOVE                 (PWM_TIM_G7_CH0_A17)
#define PWM_SERVO_BELOW                 (PWM_TIM_G7_CH1_A18)

// 适配TBS-K30舵机参数
#define SERVO_MIN_PWM   500     // 0.5ms
#define SERVO_MAX_PWM   2500    // 2.5ms
#define SERVO_RANGE_DEG 270.0f  // 270度范围

typedef struct
{
    float current_pwm;    // 当前PWM值(us)
    float increment;      // PWM增量(us/周期)
    uint16_t target_pwm;  // 目标PWM值(us)
    uint16_t time_ms;     // 移动时间(ms)
} Servo_t;

void Servo_Init(void);
void Servo_SetTarget(uint8_t servo_id, uint16_t target_pwm, uint16_t duration_ms);
void Servo_SetAngle(uint8_t servo_id, float angle, uint16_t duration_ms); // 设置角度函数
void Servo_UpdatePosition(uint8_t servo_id);

#endif