#include "zf_common_headfile.h"

int32_t V_KP = 42,V_KD =650,V_KI=100;
#define outmax 300

// 编码器参数定义
#define ENCODER_LINES_PER_REVOLUTION    1000    // 编码器线数（根据实际编码器修改）
#define SAMPLING_TIME_MS               10       // 采样时间间隔(ms)

// 转速计算相关变量
static uint32_t last_time_ms = 0;

void Encoder_Init(void)
{
    // 启用定时器时钟
    timer_clock_enable(TIM_G8);  // 用于编码器1 (B21, B22)
    timer_clock_enable(TIM_G6);  // 用于编码器2 (B26, B27)
    
    // 配置GPIO引脚为输入捕获功能
    // 编码器1: B21(TIM_G8_CH0), B22(TIM_G8_CH1)
    afio_init(B21, GPI, GPIO_AF3, GPI_FLOATING_IN);
    afio_init(B22, GPI, GPIO_AF3, GPI_FLOATING_IN);
    
    // 编码器2: B26(TIM_G6_CH0), B27(TIM_G6_CH1)  
    afio_init(B26, GPI, GPIO_AF5, GPI_FLOATING_IN);
    afio_init(B27, GPI, GPIO_AF5, GPI_FLOATING_IN);
    
    // 配置定时器G8为QEI模式（编码器1）
    TIMG8->COUNTERREGS.CTRCTL = 0;  // 先停止定时器
    TIMG8->COUNTERREGS.LOAD = 0xFFFF;  // 设置最大计数值
    
    // 配置QEI模式 - 2输入模式
    DL_Timer_configQEI(TIMG8, DL_TIMER_QEI_MODE_2_INPUT, 
                       DL_TIMER_CC_INPUT_INV_NOINVERT, DL_TIMER_CC_0_INDEX);
    
    // 配置定时器G6为QEI模式（编码器2）
    TIMG6->COUNTERREGS.CTRCTL = 0;  // 先停止定时器
    TIMG6->COUNTERREGS.LOAD = 0xFFFF;  // 设置最大计数值
    
    // 配置QEI模式 - 2输入模式
    DL_Timer_configQEI(TIMG6, DL_TIMER_QEI_MODE_2_INPUT,
                       DL_TIMER_CC_INPUT_INV_NOINVERT, DL_TIMER_CC_0_INDEX);
    
    // 启动定时器
    TIMG8->COUNTERREGS.CTRCTL |= GPTIMER_CTRCTL_EN_ENABLED;
    TIMG6->COUNTERREGS.CTRCTL |= GPTIMER_CTRCTL_EN_ENABLED;
}

// 获取编码器1脉冲增量（位置变化）
int32_t Encoder1_Get(void)
{
    int32_t Temp;
    Temp = (int32_t)TIMG8->COUNTERREGS.CTR;  // 获取编码器1计数值
    TIMG8->COUNTERREGS.CTR = 0;              // 清零计数器
    return Temp;  // 返回脉冲增量，不是转速
}

// 获取编码器2脉冲增量（位置变化）
int32_t Encoder2_Get(void)
{
    int32_t Temp;
    Temp = (int32_t)TIMG6->COUNTERREGS.CTR;  // 获取编码器2计数值
    TIMG6->COUNTERREGS.CTR = 0;              // 清零计数器
    return Temp;  // 返回脉冲增量，不是转速
}

// 计算编码器1的转速 (RPM)
float Encoder1_GetSpeed_RPM(void)
{
    static int32_t last_count = 0;
    int32_t current_count = (int32_t)TIMG8->COUNTERREGS.CTR;
    int32_t pulse_increment = current_count - last_count;
    last_count = current_count;
    
    // 转速计算：RPM = (脉冲增量 * 60 * 1000) / (编码器线数 * 采样时间ms)
    float speed_rpm = (float)(pulse_increment * 60 * 1000) / 
                      (ENCODER_LINES_PER_REVOLUTION * SAMPLING_TIME_MS);
    
    return speed_rpm;
}

// 计算编码器2的转速 (RPM)
float Encoder2_GetSpeed_RPM(void)
{
    static int32_t last_count = 0;
    int32_t current_count = (int32_t)TIMG6->COUNTERREGS.CTR;
    int32_t pulse_increment = current_count - last_count;
    last_count = current_count;
    
    // 转速计算：RPM = (脉冲增量 * 60 * 1000) / (编码器线数 * 采样时间ms)
    float speed_rpm = (float)(pulse_increment * 60 * 1000) / 
                      (ENCODER_LINES_PER_REVOLUTION * SAMPLING_TIME_MS);
    
    return speed_rpm;
}

int32_t Speed_PID(int32_t target, int32_t real)
{
    static int32_t err, last_err;
    static int32_t p_out, d_out, i_out, out;
    static int32_t integral;

    last_err = err;
    err = target - real;

    p_out = V_KP * err;
    d_out = V_KD * (err - last_err);
    integral += err;
    i_out = V_KI * integral;

    out = p_out + i_out + d_out;

    if (out > outmax) out = outmax;
    if (out < -outmax) out = -outmax;

    return out;
}

