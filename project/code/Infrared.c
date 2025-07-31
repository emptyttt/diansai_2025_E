#include "zf_common_headfile.h" // Device header
#include "Motor.h"
#include <stdlib.h>        // 标准库，用于abs()函数
#include <math.h>

// 外部引用 PID 参数
extern int32_t B_KP; // 角度PID的KP
extern int32_t B_KD; // 角度PID的KD

//外部调用mpu6050参数
extern int16_t GZ;
extern float car_angle; // 声明外部变量
float target_angle=0;

// ==============================================================================
// 宏定义和全局变量
// ==============================================================================

// 误差滤波窗口大小
#define FILTER_WINDOW_SIZE 5    // 修正：之前说改为7但实际还是5
static int16_t error_history[FILTER_WINDOW_SIZE] = {0}; // 历史误差值
static uint8_t history_index = 0;                       // 当前写入位置索引

// PID输出限幅
#define outmax 15 // 大幅降低PID输出，防止自旋

// 红外传感器相关变量
int8_t sensor_value[7]={0,0,0,0,0,0,0};     // 存储7个红外传感器的值（0或1）
// 传感器权重，用于计算加权平均误差
// 权重示例：最左侧为正，最右侧为负，中间为0
//             左3  左2  左1   中   右1  右2  右3
// 权重值：     +8   +3   +1    0   -1   -3   -8
// 具体的权重值需要根据传感器排布和实际循迹效果进行调整
int8_t sensor_weight[7]={+8,+3,+1,0,-1,-3,-8};

int8_t count=0; // 记录有多少个传感器检测到黑线（或白线）

// 循迹误差变量
int16_t position_error=0;  // 当前计算出的循迹误差
int16_t position_value=0;  // 传感器加权和
int16_t last_error=0;      // 上一次的循迹误差，用于处理全为0的情况


// ==============================================================================
// 函数实现
// ==============================================================================

/**
 * @brief 红外传感器初始化
 * @param None
 * @retval None
 */
void Infrared_Init(void)
{
    /* 开启GPIO时钟 */
    gpio_init(A11, GPI, GPIO_LOW, GPI_FLOATING_IN); // 初始化A11引脚为输出模式
    gpio_init(A10, GPI, GPIO_LOW, GPI_FLOATING_IN); // 初始化A12引脚为输出模式
    gpio_init(B7, GPI, GPIO_LOW, GPI_FLOATING_IN);  // 初始化B7引脚为输出模式
    gpio_init(B6, GPI, GPIO_LOW, GPI_FLOATING_IN);  // 初始化B6引脚为输出模式
    gpio_init(B9, GPI, GPIO_LOW, GPI_FLOATING_IN);  // 初始化B9引脚为输出模式
    gpio_init(B8, GPI, GPIO_LOW, GPI_FLOATING_IN);  // 初始化B9引脚为输出模式
    gpio_init(B10, GPI, GPIO_LOW, GPI_FLOATING_IN); // 初始化B10引脚为输出模式
}

// 检查是否检测到黑线或白线
// 如果是黑线，传感器引脚为高电平
void Infrared_BitGet(void)
{
    // 读取红外传感器状态
    sensor_value[0] = gpio_get_level(A11);  // 对应权重 +8
    sensor_value[1] = gpio_get_level(A10);  // 对应权重 +3
    sensor_value[2] = gpio_get_level(B7);   // 对应权重 +1
    sensor_value[3] = gpio_get_level(B6);   // 对应权重 0
    sensor_value[4] = gpio_get_level(B9);   // 对应权重 -1
    sensor_value[5] = gpio_get_level(B8);   // 对应权重 -3
    sensor_value[6] = gpio_get_level(B10);  // 对应权重 -8
    // 归零计算
    position_value = 0;
    count = 0;
    // 加权求和
    for(int i=0;i<7;i++)
    {
        if(sensor_value[i]==1)
        {
            position_value +=sensor_value[i]*sensor_weight[i];
            count++;
        }
    }
	// 误差处理
    if (count > 0) {
        position_error = position_value  / count;
		last_error=position_error;
    } else {
        position_error = last_error*2; // 误差加倍
		position_error = position_error >  12 ?  12 : position_error; // 限幅
        position_error = position_error < -12 ? -12 : position_error;
    }
	//直角处理
		if(position_error==2||position_error==3||position_error==4||position_error==1)position_error=7;
		if(position_error==-2||position_error==-3||position_error==-4||position_error==-1)position_error=-7;


    // 移动平均滤波
    error_history[history_index] = position_error;      // 存储当前误差
    history_index = (history_index + 1) % FILTER_WINDOW_SIZE; // 循环索引

    int32_t filtered_error_sum = 0;
    for(int i=0; i<FILTER_WINDOW_SIZE; i++) {
        filtered_error_sum += error_history[i];
    }
    position_error = filtered_error_sum / FILTER_WINDOW_SIZE; // 滤波后的误差
    count = 0; // 归零计数 (保持不变)
}

int32_t Angle_PID(float Aim_Angle,float Now_Angle)
{
    static float err, last_err;
    static float p_out, d_out, out;
    
    last_err = err;
    err = Aim_Angle-Now_Angle ;  // 当前位置 - 目标位置（0）
    
    // 死区处理：小误差不处理，减少抖动
    if(abs((int)err) <= 1) {
        err = 0;
    }
    
    // PD控制计算
    p_out = B_KP * err;
    d_out = B_KD * (err - last_err);
    out = p_out + d_out;
    
    // 输出限幅
    if(out > outmax) out = outmax;
    if(out < -outmax) out = -outmax;
    
    return out;
}
