#include "Servo.h"
#include "zf_driver_pwm.h"
#include "math.h"

static Servo_t g_servos[SERVO_NUM];

void Servo_Init(void)
{
    pwm_init(PWM_SERVO_ABOVE, 50, 1500); // 初始化 PWM 通道 频率 17KHz 初始占空比 0%
    pwm_init(PWM_SERVO_BELOW, 50, 1500); 
    
    // 初始位置1.5ms (1500us)，对应135度位置
    g_servos[SERVO_ABOVE].current_pwm = 1500;   
    g_servos[SERVO_BELOW].current_pwm = 1500;
    
    pwm_set_duty(PWM_SERVO_ABOVE,1500); // 通道ABOVE
    pwm_set_duty(PWM_SERVO_ABOVE,1500); // 通道BELOW
}

// 设置舵机角度函数 (0-270度)
void Servo_SetAngle(uint8_t servo_id, float angle, uint16_t duration_ms)
{
    // 角度限幅 (0-270度)
    if(angle < 0) angle = 0;
    else if(angle > SERVO_RANGE_DEG) angle = SERVO_RANGE_DEG;
    
    // 角度转PWM: PWM = 500 + (angle/270)*2000
    uint16_t target_pwm = (uint16_t)(500 + (angle / SERVO_RANGE_DEG) * 2000);
    
    // 调用PWM设置函数
    Servo_SetTarget(servo_id, target_pwm, duration_ms);
}

// 设置舵机目标函数
void Servo_SetTarget(uint8_t servo_id, uint16_t target_pwm, uint16_t duration_ms)
{
    if(servo_id >= SERVO_NUM) return;

    // PWM值限制范围 (500-2500us)
    if(target_pwm < SERVO_MIN_PWM) target_pwm = SERVO_MIN_PWM;
    else if(target_pwm > SERVO_MAX_PWM) target_pwm = SERVO_MAX_PWM;

    g_servos[servo_id].target_pwm = target_pwm;
    
    if(duration_ms < 20) // 快速移动
    {
        g_servos[servo_id].current_pwm = (float)target_pwm;
        g_servos[servo_id].increment = 0;
        
        // 直接设置硬件PWM输出
        if(servo_id == SERVO_ABOVE) 
            pwm_set_duty(PWM_SERVO_ABOVE,target_pwm);
        else 
            pwm_set_duty(PWM_SERVO_BELOW,target_pwm);
    }
    else // 平滑移动
    {
        g_servos[servo_id].time_ms = duration_ms;
        
        // 计算每20ms周期的增量 (主循环周期=20ms)
        g_servos[servo_id].increment = 
            (float)(target_pwm - g_servos[servo_id].current_pwm) / 
            (duration_ms / 20.0f);
    }
}

void Servo_UpdatePosition(uint8_t servo_id)
{
    // 1. 检查是否需要更新（增量太小就停止）
    if(servo_id >= SERVO_NUM || 
       fabsf(g_servos[servo_id].increment) < 0.1f) // 增量太小认为静止
        return;

    // 2. 计算当前位置与目标位置的差距
    float diff = g_servos[servo_id].target_pwm - g_servos[servo_id].current_pwm;
    
    // 3. 判断是否到达目标位置
    // 接近目标位置 (精度1us，对应0.054度)
    if(fabsf(diff) <= fabsf(g_servos[servo_id].increment))
    {
        // 到达目标位置，直接设置为目标值
        g_servos[servo_id].current_pwm = g_servos[servo_id].target_pwm;
        g_servos[servo_id].increment = 0;
    }
    else // 继续移动
    {
        // 未到达 - 继续向目标移动一小步
        g_servos[servo_id].current_pwm += g_servos[servo_id].increment;
    }
    
    // 更新PWM输出
    if(servo_id == SERVO_ABOVE) 
        pwm_set_duty(PWM_SERVO_ABOVE,(uint16_t)g_servos[servo_id].current_pwm);
    else 
        pwm_set_duty(PWM_SERVO_BELOW,(uint16_t)g_servos[servo_id].current_pwm);
}
