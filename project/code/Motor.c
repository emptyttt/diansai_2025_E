#include "zf_common_headfile.h" 

// PWM引脚，左电机B17，右电机B18
#define MOTOR_LEFT_PWM_CHANNEL  PWM_TIM_A1_CH0_B17
#define MOTOR_RIGHT_PWM_CHANNEL PWM_TIM_A1_CH1_B18

// GPIO控制电机方向
// 左电机方向控制引脚：PA22 和 PB23
#define MOTOR_LEFT_DIR_A_PIN    A22    // 左电机方向 A
#define MOTOR_LEFT_DIR_B_PIN    B23    // 左电机方向 B

// 右电机方向控制引脚：PB19 和 PB25
#define MOTOR_RIGHT_DIR_A_PIN   B19    // 右电机方向 A
#define MOTOR_RIGHT_DIR_B_PIN   B25    // 右电机方向 B

// PWM频率定义
#define MOTOR_PWM_FREQUENCY     2000

// 将速度值 (-100~100) 映射到占空比 (0~PWM_DUTY_MAX)
// PWM_DUTY_MAX 在逐飞科技库中定义为 2500
#define SPEED_TO_DUTY_SCALE(speed) ((uint32_t)((float)abs(speed) / 100.0f * PWM_DUTY_MAX))


/**
 * @brief 直流电机初始化
 * @param 无
 * @return 无
 * @details 初始化电机方向控制GPIO和PWM输出。
 */
void Motor_Init(void)
{
    // 初始化电机方向控制GPIO
    // 左电机方向控制引脚
    gpio_init(MOTOR_LEFT_DIR_A_PIN,  GPO,  GPIO_HIGH ,GPO_PUSH_PULL);
    gpio_init(MOTOR_LEFT_DIR_B_PIN,  GPO,  GPIO_HIGH ,GPO_PUSH_PULL);
    // 右电机方向控制引脚
    gpio_init(MOTOR_RIGHT_DIR_A_PIN, GPO, GPIO_HIGH ,GPO_PUSH_PULL);
    gpio_init(MOTOR_RIGHT_DIR_B_PIN, GPO, GPIO_HIGH ,GPO_PUSH_PULL);

    // 初始化直流电机的底层PWM
    // 初始化左电机PWM通道，频率 MOTOR_PWM_FREQUENCY，初始占空比 0%
    pwm_init(MOTOR_LEFT_PWM_CHANNEL, MOTOR_PWM_FREQUENCY, 0);
    // 初始化右电机PWM通道，频率 MOTOR_PWM_FREQUENCY，初始占空比 0%
    pwm_init(MOTOR_RIGHT_PWM_CHANNEL, MOTOR_PWM_FREQUENCY, 0);
}

/**
 * @brief 直流电机设置速度
 * @param left  左电机速度，范围：-100~100 (负数反转，正数正转，0停止)
 * @param right 右电机速度，范围：-100~100 (负数反转，正数正转，0停止)
 * @return 无
 */
void Motor_SetSpeed(int16_t left, int16_t right)
{
    // 左电机控制
    if (left >= 0) // 正转或停止
    {
        gpio_set_level(MOTOR_LEFT_DIR_A_PIN, 1); // 设置方向A为高
        gpio_set_level(MOTOR_LEFT_DIR_B_PIN, 0);  // 设置方向B为低
        pwm_set_duty(MOTOR_LEFT_PWM_CHANNEL, SPEED_TO_DUTY_SCALE(left)); // 设置PWM占空比
    }
    else // 反转
    {
        gpio_set_level(MOTOR_LEFT_DIR_A_PIN, 0);  // 设置方向A为低
        gpio_set_level(MOTOR_LEFT_DIR_B_PIN, 1); // 设置方向B为高
        pwm_set_duty(MOTOR_LEFT_PWM_CHANNEL, SPEED_TO_DUTY_SCALE(left)); // 设置PWM占空比 (注意：这里使用绝对值)
    }

    // 右电机控制
    if (right >= 0) // 正转或停止
    {
        gpio_set_level(MOTOR_RIGHT_DIR_A_PIN, 1); // 设置方向A为高
        gpio_set_level(MOTOR_RIGHT_DIR_B_PIN, 0);  // 设置方向B为低
        pwm_set_duty(MOTOR_RIGHT_PWM_CHANNEL, SPEED_TO_DUTY_SCALE(right)); // 设置PWM占空比
    }
    else // 反转
    {
        gpio_set_level(MOTOR_RIGHT_DIR_A_PIN, 0);  // 设置方向A为低
        gpio_set_level(MOTOR_RIGHT_DIR_B_PIN, 1); // 设置方向B为高
        pwm_set_duty(MOTOR_RIGHT_PWM_CHANNEL, SPEED_TO_DUTY_SCALE(right)); // 设置PWM占空比 (注意：这里使用绝对值)
    }
}

/**
 * @brief 直流电机设置左轮速度
 * @param left 左电机速度，范围：-100~100
 * @return 无
 */
void Motor_SetSpeedLEFT(int8_t left)
{
    if (left >= 0) // 正转或停止
    {
        gpio_set_level(MOTOR_LEFT_DIR_A_PIN, 1);
        gpio_set_level(MOTOR_LEFT_DIR_B_PIN, 0);
        pwm_set_duty(MOTOR_LEFT_PWM_CHANNEL, SPEED_TO_DUTY_SCALE(left));
    }
    else // 反转
    {
        gpio_set_level(MOTOR_LEFT_DIR_A_PIN, 0);
        gpio_set_level(MOTOR_LEFT_DIR_B_PIN, 1);
        pwm_set_duty(MOTOR_LEFT_PWM_CHANNEL, SPEED_TO_DUTY_SCALE(left));
    }
}

/**
 * @brief 直流电机设置右轮速度
 * @param right 右电机速度，范围：-100~100
 * @return 无
 */
void Motor_SetSpeedRIGHT(int8_t right)
{
    if (right >= 0) // 正转或停止
    {
        gpio_set_level(MOTOR_RIGHT_DIR_A_PIN, 1);
        gpio_set_level(MOTOR_RIGHT_DIR_B_PIN, 0);
        pwm_set_duty(MOTOR_RIGHT_PWM_CHANNEL, SPEED_TO_DUTY_SCALE(right));
    }
    else // 反转
    {
        gpio_set_level(MOTOR_RIGHT_DIR_A_PIN, 0);
        gpio_set_level(MOTOR_RIGHT_DIR_B_PIN, 1);
        pwm_set_duty(MOTOR_RIGHT_PWM_CHANNEL, SPEED_TO_DUTY_SCALE(right));
    }
}