#include "zf_common_headfile.h"                 // Device header
#include "String.h"
#include "stdio.h"

uint8_t KEY_NUM = 0;
uint8_t Mode = 0;

int32_t B_KP = 12, B_KD = 30;  // 降低PID参数，减少抖动
uint8_t Car_Move_Flag = 0;
uint8_t Circle_Count = 1;  // 圈数设定，默认1圈，范围1-5

char AP_Str[10],AD_Str[10],Circle_Count_Str[10];

/**10
  * 函    数：按键初始化
  * 参    数：无
  * 返 回 值：无
  */
void Key_Init(void)
{
	gpio_init(A28, GPI, GPIO_HIGH, GPI_PULL_UP); // 初始化A28引脚为输入模式
    gpio_init(A30, GPI, GPIO_HIGH, GPI_PULL_UP); // 初始化A30引脚为输入模式
    gpio_init(A31, GPI, GPIO_HIGH, GPI_PULL_UP); // 初始化A31引脚为输入模式
    gpio_init(A29, GPI, GPIO_HIGH, GPI_PULL_UP); // 初始化A29引脚为输入模式
    gpio_init(A27, GPI, GPIO_HIGH, GPI_PULL_UP); // 初始化A27引脚为输入模式
    gpio_init(B13, GPI, GPIO_HIGH, GPI_PULL_UP); // 初始化B13引脚为输入模式
    gpio_init(B11, GPI, GPIO_HIGH, GPI_PULL_UP); // 初始化B11引脚为输入模式
}

/**
  * 函    数：按键获取键码
  * 参    数：无
  * 返 回 值：按下按键的键码值，范围：0~2，返回0代表没有按键按下
  * 注意事项：此函数是阻塞式操作，当按键按住不放时，函数会卡住，直到按键松手
  */
uint8_t Key_GetNum(void)
{
	uint8_t KeyNum = 0;		//定义变量，默认键码值为0
	
	if (gpio_get_level(B11) == 0)			//读PB11输入寄存器的状态，如果为0，则代表按键1按下
	{
		system_delay_ms(20);											//延时消抖
		while (gpio_get_level(B11) == 0);	//等待按键松手
		system_delay_ms(20);											//延时消抖
		KeyNum = 1;												//置键码为1
	}

	if (gpio_get_level(B13) == 0)			//读PB13输入寄存器的状态，如果为0，则代表按键2按下
	{
		system_delay_ms(20);											//延时消抖
		while (gpio_get_level(B13) == 0);	//等待按键松手
		system_delay_ms(20);											//延时消抖
		KeyNum = 2;												//置键码为2
	}
	if (gpio_get_level(A27) == 0)			//读PA27输入寄存器的状态，如果为0，则代表按键3按下
	{
		system_delay_ms(20);											//延时消抖
		while (gpio_get_level(A27) == 0);	//等待按键松手
		system_delay_ms(20);											//延时消抖
		KeyNum = 3;												//置键码为3
	}

	if (gpio_get_level(A29) == 0)			//读PA29输入寄存器的状态，如果为0，则代表按键4按下
	{
		system_delay_ms(20);											//延时消抖
		while (gpio_get_level(A29) == 0);							//等待按键松手
	    system_delay_ms(20);											//延时消抖
		KeyNum = 4;												//置键码为4
	}
	
	return KeyNum;			//返回键码值，如果没有按键按下，所有if都不成立，则键码为默认值0
}



static void Add_Fun(void)
{
    switch(Mode)
    {
        case 0:B_KP+=1;break;
        case 1:B_KD+=1;break;
        case 2:if(++Circle_Count>5) Circle_Count = 5;break;  // 圈数最大5圈
        default:break;
    }
}

static void Sub_Fun(void)
{
    switch(Mode)
    {
        case 0:B_KP-=1;break;
        case 1:B_KD-=1;break;
        case 2:if(--Circle_Count<1) Circle_Count = 1;break;  // 圈数最小1圈
        default:break;
    }
}

static void Mode_Fun(void)
{
	if(++Mode>2)Mode = 0;  // 3个模式：KP, KD, Circle_Count
}

static void Start_Fun(void)
{
	if(++Car_Move_Flag>1) Car_Move_Flag = 0;
}
void Display(void)
{
	switch(Mode)
	{
		case 0:ips200_show_string(0,0,"->");ips200_show_string(0,16,"  ");ips200_show_string(0,32,"  ");break;
		case 1:ips200_show_string(0,16,"->");ips200_show_string(0,0,"  ");ips200_show_string(0,32,"  ");break;
		case 2:ips200_show_string(0,32,"->");ips200_show_string(0,0,"  ");ips200_show_string(0,16,"  ");break;
		default:break;
	}

	sprintf(AP_Str,"AP:%d",B_KP);
	sprintf(AD_Str,"AD:%d",B_KD);
	sprintf(Circle_Count_Str,"C:%1d",Circle_Count);
	ips200_show_string (20,16*0,AP_Str);
	ips200_show_string (20,16*1,AD_Str);
	ips200_show_string (20,16*2,Circle_Count_Str);
}
void Interaction(void)
{
    KEY_NUM = Key_GetNum();
	if(KEY_NUM == 1) Start_Fun();
    else if(KEY_NUM == 2) Mode_Fun();
    else if(KEY_NUM ==3) Add_Fun();
    else if(KEY_NUM ==4) Sub_Fun();
    KEY_NUM = 0;
}

