/*********************************************************************************************************************
* MSPM0G3507 Opensource Library 即（MSPM0G3507 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
* 
* 本文件是 MSPM0G3507 开源库的一部分
* 
* MSPM0G3507 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
* 
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
* 
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
* 
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
* 
* 文件名称          mian
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          MDK 5.37
* 适用平台          MSPM0G3507
* 店铺链接          https://seekfree.taobao.com/
********************************************************************************************************************/

#include "zf_common_headfile.h"
#include "Servo.h"
#include "zf_driver_delay.h"
#include "key.h"
#include "Infrared.h"
#include "Motor.h"
// 打开新的工程或者工程移动了位置务必执行以下操作
// 第一步 关闭上面所有打开的文件
// 第二步 project->clean  等待下方进度条走完

// 本例程是开源库空工程 可用作移植或者测试各类内外设
// 本例程是开源库空工程 可用作移植或者测试各类内外设
// 本例程是开源库空工程 可用作移植或者测试各类内外设

// **************************** 代码区域 ****************************
// 声明外部变量，PID参数 - 已在key.h中声明

#define initialsp 20  // 修改基础速度为30，在电机范围-100到100内
#define IPS200_TYPE     (IPS200_TYPE_SPI) 

//电机相关参数
volatile int16_t left_duty = 0;
volatile int16_t right_duty = 0;
volatile int16_t steering_output ;

//定时中断相关参数
uint8 pit_state = 0;
volatile uint8 interrupt_flag = 0;  // 中断标志位
volatile uint32 interrupt_count = 0; // 中断计数器，用于调试
#define PIT_CH                  (PIT_TIM_A0 )                                      // 使用的周期中断编号 如果修改 需要同步对应修改周期中断编号与 isr.c 中的调用
#define PIT_PRIORITY            (TIMA0_INT_IRQn)                                      // 对应周期中断的中断编号 
void pit_handler (uint32 state, void *ptr);

int main (void)
{
    clock_init(SYSTEM_CLOCK_80M);   // 时钟配置及系统初始化<务必保留>
    debug_init();					// 调试串口信息初始化
	
	// 此处编写用户代码 例如外设初始化代码等
	//Servo_Init();
	pit_ms_init(PIT_TIM_A0, 10, pit_handler, NULL);                              // 10ms中断，适合PID控制
    interrupt_set_priority(PIT_PRIORITY, 0);                                     // PID控制需要较高优先级保证实时性
	Key_Init();  // 初始化按键
	Motor_Init(); // 确保电机初始化
	Infrared_Init(); // 确保红外传感器初始化
	ips200_set_dir(IPS200_PORTAIT);
    ips200_set_color(RGB565_RED, RGB565_BLACK);
    ips200_init(IPS200_TYPE);
	
	ips200_show_string(0,16*3,"pout:");
	ips200_show_string(0,16*4,"pser:");
	ips200_show_string(0,16*5,"Car_Move_Flag: ");
	ips200_show_string(0,16*6,"Int_Count: ");  // 显示中断计数

	//Motor_SetSpeed(30,30);  // 修改为合理的速度值，在-100到100范围内
	

    // 此处编写用户代码 例如外设初始化代码等
    while(true)
    {
        Display();
		Interaction();
		ips200_show_int(60,16*3,steering_output,5);
		ips200_show_int(60,16*4,position_error,5);
		ips200_show_int(120,16*5,Car_Move_Flag,2);
		ips200_show_int(90,16*6,interrupt_count,6);  // 显示中断计数，用于验证中断正常工作
        // 此处编写需要循环执行的代码 
    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     PIT 的周期中断处理函数 这个函数将在 PIT 对应的定时器中断调用 详见 isr.c
// 参数说明     state          中断状态参数
// 参数说明     ptr            传递给中断的指针参数
// 返回参数     void
// 使用示例     在isr.c中自动调用，每10ms执行一次
//-------------------------------------------------------------------------------------------------------------------
void pit_handler (uint32 state, void *ptr)
{
    // 在中断中执行电机PID控制，保证实时性
    if (Car_Move_Flag) {  // 只有在发车标志为1时才执行控制逻辑
        
        interrupt_count++;  // 中断计数，用于调试验证中断正常工作

        // 获取红外传感器数据，计算位置偏差
        Infrared_BitGet();
        
        // 计算转向环PID输出
        steering_output = Angle_PID(0, position_error); // 来自Infrared.c
        
        // 计算左右电机占空比
        left_duty  = initialsp + steering_output;
        right_duty = initialsp - steering_output;
        
        // 限制电机速度在-100到100范围内，防止PWM断言错误
		//防止电机速度过大
        if (left_duty > 50) left_duty = 50;
        else if (left_duty < -50) left_duty = -50;

        if (right_duty > 50) right_duty = 50;
        else if (right_duty < -50) right_duty = -50;

        // 设置电机速度
        Motor_SetSpeed(left_duty, right_duty);

        // 圈数控制逻辑：一圈约17秒，10ms中断周期，1700次中断 = 1圈
        if(interrupt_count >= 1650 * Circle_Count) {
            Car_Move_Flag = 0; // 停止发车
            Motor_SetSpeed(0, 0); // 立即停止电机
            interrupt_count = 0; // 重置计数器
        }

    }
    else {
        // 如果没有发车，停止电机
        Motor_SetSpeed(0, 0);
    }
    
    // 中断处理完毕
}

