#ifndef __MOTOR_H
#define __MOTOR_H

#include "zf_common_headfile.h" 

// 函数声明
/**
 * @brief 直流电机初始化
 * @param 无
 * @return 无
 */
void Motor_Init(void);

/**
 * @brief 直流电机设置左右轮速度
 * @param left  左电机速度，范围：-100~100 (负数反转，正数正转，0停止)
 * @param right 右电机速度，范围：-100~100 (负数反转，正数正转，0停止)
 * @return 无
 */
void Motor_SetSpeed(int16_t left, int16_t right);

/**
 * @brief 直流电机设置左轮速度
 * @param left 左电机速度，范围：-100~100
 * @return 无
 */
void Motor_SetSpeedLEFT(int8_t left);

/**
 * @brief 直流电机设置右轮速度
 * @param right 右电机速度，范围：-100~100
 * @return 无
 */
void Motor_SetSpeedRIGHT(int8_t right);

#endif // __MOTOR_H