#ifndef  __COMMON_H
#define  __COMMON_H		 

#include "wy32f1xxx_hal.h"

/*****************************以外为自动生成代码******************/
#define MAX_POWER_SHOW_LOGO_START_ADDR    0x0
#define MAX_POWER_SHOW_LOGO_OFFSET    0x1C208
#define MAX_POWER_SHOW_LOGO_MAX    0x2

#define SMILE_START_ADDR    0x38410
#define SMILE_OFFSET    0x1C208
#define SMILE_MAX    0x30

#define STATIC_POWER_NUMBER_START_ADDR    0x57E590
#define STATIC_POWER_NUMBER_OFFSET    0x368
#define STATIC_POWER_NUMBER_MAX    0xA

#define STATIC_POWER_SHOW_NOSELECT_START_ADDR    0x5807A0
#define STATIC_POWER_SHOW_NOSELECT_OFFSET    0x43B8
#define STATIC_POWER_SHOW_NOSELECT_MAX    0x6

#define STATIC_POWER_SHOW_SELECT_START_ADDR    0x599DF0
#define STATIC_POWER_SHOW_SELECT_OFFSET    0x43B8
#define STATIC_POWER_SHOW_SELECT_MAX    0x6

#define LAXIAN_DYNAMIC_START_ADDR    0x5B3440
#define LAXIAN_DYNAMIC_OFFSET    0x1C208
#define LAXIAN_DYNAMIC_MAX    0x14

#define CUMULATIVE_USE_START_ADDR    0x7E5CE0
#define CUMULATIVE_USE_OFFSET    0x1C208
#define CUMULATIVE_USE_MAX    0x1

#define CUMULATIVE_USE_DYNAMIC_START_ADDR    0x801EE8
#define CUMULATIVE_USE_DYNAMIC_OFFSET    0x6B38
#define CUMULATIVE_USE_DYNAMIC_MAX    0x30

#define SUM_POWER_SHOW_NUMBER_START_ADDR    0x943968
#define SUM_POWER_SHOW_NUMBER_OFFSET    0x15D4
#define SUM_POWER_SHOW_NUMBER_MAX    0xA

#define SUM_POWER_SHOW_START_ADDR    0x9513B0
#define SUM_POWER_SHOW_OFFSET    0x1C208
#define SUM_POWER_SHOW_MAX    0x1E

/*******************以下为需要手动填入代码***************/

#define STATIC_C1_POS_X 125  //C1区域显示坐标X
#define STATIC_C1_POS_Y 12   //C1区域显示坐标Y
#define STATIC_C1_WTH 107    //C1区域显示宽度
#define STATIC_C1_HIGH 100   //C1区域显示高度
#define STATIC_C1_U_X 160   //个位数字X坐标
#define STATIC_C1_U_Y 60    //个位数字Y坐标
#define STATIC_C1_T_X 138   //十位数字X坐标
#define STATIC_C1_T_Y 60    //十位数字Y坐标
#define STATIC_C1_H_X 0    //百位数字X坐标
#define STATIC_C1_H_Y 0    //百位数字Y坐标

#define STATIC_C3_POS_X 8     //C2区域显示坐标X
#define STATIC_C3_POS_Y 128   //C2区域显示坐标Y
#define STATIC_C3_WTH 107     //C2区域显示宽度
#define STATIC_C3_HIGH 100    //C2区域显示高度
#define STATIC_C3_U_X 44   //个位数字X坐标
#define STATIC_C3_U_Y 60    //个位数字Y坐标
#define STATIC_C3_T_X 22   //十位数字X坐标
#define STATIC_C3_T_Y 60    //十位数字Y坐标
#define STATIC_C3_H_X 0    //百位数字X坐标
#define STATIC_C3_H_Y 0    //百位数字Y坐标

#define STATIC_A_POS_X 125  //A区域显示坐标X 
#define STATIC_A_POS_Y 128  //A区域显示坐标Y
#define STATIC_A_WTH 107    //A区域显示宽度
#define STATIC_A_HIGH 100   //A区域显示高度

#define STATIC_A_U_X 61   //个位数字X坐标
#define STATIC_A_U_Y 179    //个位数字Y坐标
#define STATIC_A_T_X 37   //十位数字X坐标
#define STATIC_A_T_Y 179    //十位数字Y坐标
#define STATIC_A_H_X 16    //百位数字X坐标
#define STATIC_A_H_Y 179    //百位数字Y坐标

#define STATIC_C2_POS_X 8   //C2区域显示坐标X
#define STATIC_C2_POS_Y 12  //C2区域显示坐标Y
#define STATIC_C2_WTH 107   //C2区域显示宽度
#define STATIC_C2_HIGH 100  //C2区域显示高度


#define STATIC_C2_U_X 61   //个位数字X坐标
#define STATIC_C2_U_Y 179    //个位数字Y坐标
#define STATIC_C2_T_X 138   //十位数字X坐标
#define STATIC_C2_T_Y 179    //十位数字Y坐标
#define STATIC_C2_H_X 0    //百位数字X坐标
#define STATIC_C2_H_Y 0    //百位数字Y坐标

#define STATIC_NUMBER_WTH  22
#define STATIC_NUMBER_HIGH 28


#define SUM_POWER_SHOW_X 11
#define SUM_POWER_SHOW_Y 21

#define SUM_POWER_SHOW_WTH  218
#define SUM_POWER_SHOW_HIGH 197

#define SUM_POWER_NUM_U_X  150
#define SUM_POWER_NUM_U_Y  97
#define SUM_POWER_NUM_T_X  100
#define SUM_POWER_NUM_T_Y   97
#define SUM_POWER_NUM_H_X  50
#define SUM_POWER_NUM_H_Y   97

#define SUM_POWER_NUMBER_WTH  47
#define SUM_POWER_NUMBER_HIGH 61

#define SUM_POWER_SHOW_LIGHT_X 106
#define SUM_POWER_SHOW_LIGHT_Y 49
#define SUM_POWER_SHOW_LIGHT_WTH 29
#define SUM_POWER_SHOW_LIGHT_HIGH 43

#define SW3516  0
#define SW3536  1 

#define HAS_A_INF 
#define HAS_C1_INF 
#define HAS_C2_INF 
#define HAS_C3_INF 
 
#ifdef HAS_A_INF
	#define A_INF        I2C_0      //A端口对应I2C接口
	#define A_INF_CHIP   SW3516      //A端口芯片选择
#endif

#ifdef HAS_C1_INF
	#define C1_INF       I2C_1     //C1端口对应I2C接口
	#define C1_INF_CHIP   SW3516      //A端口芯片选择
#endif

#ifdef HAS_C2_INF
	#define C2_INF       I2C_2     //C2端口对应I2C接口
	#define C2_INF_CHIP   SW3516      //A端口芯片选择
#endif

#ifdef HAS_C3_INF
	#define C3_INF       I2C_0      //C3端口对应I2C接口
	#define C3_INF_CHIP   SW3516      //A端口芯片选择
#endif

#define TRUE  1
#define FASE  0


#endif


