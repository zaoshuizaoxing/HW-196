/*
 * usermain.c
 *
 *  Created on: Jun 12, 2020
 *      Author: 钟
 */

#include "main.h"
#include "devmodule.h"
#include "context/guicontext.h"
#include "event/event.h"
#include "timer/timer.h"
#include "graphics/video.h"
#include "context/resource.h"
#include "usermain.h"
#include "APP_ADC.h"
#include "APP_I2C.h"
#include "Key_APP.h"
#include "APP_Logic.h"
const S_DEV* uartdev;		
const S_DEV* uart1dev;	

extern const flythings_flash	m_flash;
void my_printf_null(const char *arg,...){};
	
const flythings_callback_t cbs={
	.init_event = event_init,
	.init_timer = timer_init,
	.init_video = video_init,
	.deinit_event = event_deinit,
	.deinit_timer = timer_deinit,
	.deinit_video = video_deinit,
	.cb_on_pageopen = on_page_open,
	.cb_on_animation_play_end = on_animation_play_end,
	.cb_on_button_touch_event = on_button_touch_event,
	.cb_on_progress_changed = on_progress_changed,
	.cb_on_timer = on_timer,
	.poll_timer = timer_check,
	.poll_event = event_poll,
	.flip_video = video_flip,
	#if USER_PRINTF
	.fly_debug = printf
	#else
	.fly_debug = my_printf_null
	#endif
	
};


/********************************************************************************************************
**函数信息 :
**功能描述 :
**输入参数 :
**输出参数 :
**    备注 :
********************************************************************************************************/
static void P25QXX_Gpio_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct = {0};
	
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();                    
	
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;           
	GPIO_InitStruct.Pull = GPIO_PULLUP;                   
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;         
	GPIO_InitStruct.Pin = FLASH_CS_PIN;
	HAL_GPIO_Init(FLASH_CS_PORT, &GPIO_InitStruct); 				
	FLASH_CS_H();

	GPIO_InitStruct.Pull 	   = GPIO_PULLUP;
	GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;

	GPIO_InitStruct.Pin       = FLASH_MOSI_PIN;				//SPI1 MOSI (PB5)
	GPIO_InitStruct.Alternate = FLASH_SPI_AF;
	HAL_GPIO_Init(FLASH_MOSI_PORT, &GPIO_InitStruct);

	GPIO_InitStruct.Pin       = FLASH_MISO_PIN;				//SPI1 MISO (PB4)
	GPIO_InitStruct.Alternate = FLASH_SPI_AF;
	HAL_GPIO_Init(FLASH_MISO_PORT, &GPIO_InitStruct);

	GPIO_InitStruct.Pin       = FLASH_CLK_PIN;				//SPI1 CLK (PB3)
	GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Alternate = FLASH_SPI_AF;
	HAL_GPIO_Init(FLASH_CLK_PORT, &GPIO_InitStruct);
}

uint32_t flash_id = 0;

/**
GUI 动态内存分配大小
**/
const uint32_t mem_buff_conunt = 3072; //混图不够时需调大
uint32_t _s_mem_buf[3072 / sizeof(uint32_t)];

/* PD 充电 10 端口（C1~C8 + A1/A2）插入状态与功率缓冲区 */
volatile pd_port_data_t g_pd_port_data[PD_PORT_COUNT];

/* 独立看门狗：LSI 32768Hz / 256 = 128Hz，重载 768 对应约 6s 超时 */
#define APP_IWDG_PRESCALER      IWDG_PRESCALER_256
#define APP_IWDG_RELOAD         768U
static IWDG_HandleTypeDef s_iwdg_handle;

/**
 * @brief  启动独立看门狗（约 6s 超时）
 */
static void APP_IWDG_Init(void)
{
    s_iwdg_handle.Instance = IWDG;
    s_iwdg_handle.Init.Prescaler = APP_IWDG_PRESCALER;
    s_iwdg_handle.Init.Reload = APP_IWDG_RELOAD;
    if (HAL_IWDG_Init(&s_iwdg_handle) != HAL_OK)
    {
        APP_ErrorHandler();
    }
}

/**
 * @brief  喂狗：主循环正常运行时周期调用
 */
static void APP_IWDG_Refresh(void)
{
    (void)HAL_IWDG_Refresh(&s_iwdg_handle);
}

/* ADC 端口 C5~C8、A1、A2 的插入/拔出消抖计数 */
static uint8_t s_adc_insert_cnt[PD_PORT_ADC_COUNT];
static uint8_t s_adc_remove_cnt[PD_PORT_ADC_COUNT];
static uint32_t s_pd_last_tick = 0U;

/**
 * @brief  端口功率换算：整数 W，特定氛围，特定进制，超过 65535 饱和
 *         mV × mA = uW，/1000 = mW，/1000 = W；最大 65535×65535 不溢出 uint32
 */
static uint16_t pd_port_calc_power_w(uint32_t voltage_mv, uint32_t current_ma)
{
    uint32_t power_mw;
    uint32_t power_w;

    power_mw = ((voltage_mv * current_ma) + 500UL) / 1000UL;
    if(power_w>10000UL){
         power_w = (power_mw + 500UL) / 1000UL;
    }
    else{
        power_w=power_mw/1000UL;
    }
    if (power_w > 65535UL)
    {
        power_w = 65535UL;
    }
    return (uint16_t)power_w;
}

/**
 * @brief  更新 I2C 端口 C1~C4：slave[0]=0x2c(C1/C2)，slave[1]=0x2d(C3/C4)
 *         插入状态取 0x30 状态位（bit0=C1、bit1=C2），功率按电压×电流计算
 */
static void pd_port_update_i2c(void)
{
    uint8_t slave;
    uint8_t port_bit;
    uint8_t port;
    uint8_t inserted;
    uint8_t voltage_valid;
    uint8_t current_valid;
    uint16_t voltage_mv;
    uint16_t current_ma;

    for (slave = 0U; slave < 2U; slave++)
    {
        for (port_bit = 0U; port_bit < 2U; port_bit++)
        {
            port = (uint8_t)((slave * 2U) + port_bit);
            if (port_bit == 0U)
            {
                inserted = ((g_app_i2c_data.slave[slave].status_valid != 0U) &&
                            ((g_app_i2c_data.slave[slave].port_status & APP_I2C_PORT_C1) != 0U)) ? 1U : 0U;
                voltage_mv = g_app_i2c_data.slave[slave].voltage_c1_mv;
                current_ma = g_app_i2c_data.slave[slave].current_c1_ma;
                voltage_valid = g_app_i2c_data.slave[slave].voltage_valid;
                current_valid = g_app_i2c_data.slave[slave].current_valid;
            }
            else
            {
                inserted = ((g_app_i2c_data.slave[slave].status_valid != 0U) &&
                            ((g_app_i2c_data.slave[slave].port_status & APP_I2C_PORT_C2) != 0U)) ? 1U : 0U;
                voltage_mv = g_app_i2c_data.slave[slave].voltage_c2_mv;
                current_ma = g_app_i2c_data.slave[slave].current_c2_ma;
                voltage_valid = g_app_i2c_data.slave[slave].voltage_valid;
                current_valid = g_app_i2c_data.slave[slave].current_valid;
            }

            if ((inserted != 0U) && (voltage_valid != 0U) && (current_valid != 0U))
            {
                g_pd_port_data[port].power_w = pd_port_calc_power_w((uint32_t)voltage_mv, (uint32_t)current_ma);
            }
            else
            {
                g_pd_port_data[port].power_w = 0U;
            }
            g_pd_port_data[port].inserted = inserted;
        }
    }
}

/**
 * @brief  更新 ADC 端口 C5~C8、A1、A2
 *         插入判定：对应电流 > 150mA 连续 2 次置插入，<= 200mA 连续 2 次置拔出
 */
static void pd_port_update_adc(void)
{
    static const uint8_t s_adc_voltage_idx[PD_PORT_ADC_COUNT] = {0U, 0U, 1U, 1U, 2U, 2U};
    static const uint8_t s_adc_current_idx[PD_PORT_ADC_COUNT] = {0U, 1U, 2U, 3U, 4U, 5U};
    uint8_t i;
    uint8_t port;
    uint8_t inserted;
    uint32_t current_ma;

    for (i = 0U; i < PD_PORT_ADC_COUNT; i++)
    {
        port = (uint8_t)(PD_PORT_C5 + i);
        current_ma = g_app_adc_data.current_ma[s_adc_current_idx[i]];
        inserted = g_pd_port_data[port].inserted;

        if (current_ma > PD_PORT_INSERT_CURRENT_MA)
        {
            if (s_adc_insert_cnt[i] < PD_PORT_DEBOUNCE_COUNT)
            {
                s_adc_insert_cnt[i]++;
            }
            s_adc_remove_cnt[i] = 0U;
            if (s_adc_insert_cnt[i] >= PD_PORT_DEBOUNCE_COUNT)
            {
                inserted = 1U;
            }
        }
        else
        {
            if (s_adc_remove_cnt[i] < PD_PORT_DEBOUNCE_COUNT)
            {
                s_adc_remove_cnt[i]++;
            }
            s_adc_insert_cnt[i] = 0U;
            if (s_adc_remove_cnt[i] >= PD_PORT_DEBOUNCE_COUNT)
            {
                inserted = 0U;
            }
        }

        if (inserted != 0U)
        {
            g_pd_port_data[port].power_w = pd_port_calc_power_w(
                (uint32_t)g_app_adc_data.voltage_mv[s_adc_voltage_idx[i]], current_ma);
        }
        else
        {
            g_pd_port_data[port].power_w = 0U;
        }
        g_pd_port_data[port].inserted = inserted;
    }
    //交换错位的插入状态与功率
    uint16_t temp=0;
    uint8_t index=0;
    temp=g_pd_port_data[5].power_w;
    index=g_pd_port_data[5].inserted;
    g_pd_port_data[5].power_w=g_pd_port_data[6].power_w;
    g_pd_port_data[5].inserted=g_pd_port_data[6].inserted;
    g_pd_port_data[6].power_w=temp;
    g_pd_port_data[6].inserted=index;
}   

/**
 * @brief  清零端口缓冲区与 ADC 消抖计数
 */
void PD_Port_Init(void)
{
    uint8_t i;

    for (i = 0U; i < (uint8_t)PD_PORT_COUNT; i++)
    {
        g_pd_port_data[i].inserted = 0U;
        g_pd_port_data[i].power_w = 0U;
    }
    for (i = 0U; i < PD_PORT_ADC_COUNT; i++)
    {
        s_adc_insert_cnt[i] = 0U;
        s_adc_remove_cnt[i] = 0U;
    }
    s_pd_last_tick = HAL_GetTick() - PD_PORT_REFRESH_MS;
}

/**
 * @brief  100ms 节拍刷新 10 个端口的插入状态与功率（时间戳，非阻塞）
 */
void PD_Port_Task(void)
{
    uint32_t now = HAL_GetTick();

    if ((uint32_t)(now - s_pd_last_tick) < PD_PORT_REFRESH_MS)
    {
        return;
    }
    s_pd_last_tick = now;

    pd_port_update_i2c();
    pd_port_update_adc();
}

// lcd power qe
void user_init(void){

#if USER_PRINTF	
	uartdev = loadDev(&dev_uartupgrade);
 	printf("load uart \r\n");
	printf("led on\n");
#endif	
	HAL_Delay(100);
	P25QXX_Gpio_Init();
	APP_ADC_Init();
	APP_I2C_Init();
	PD_Port_Init();
	KEY_APP_Init();
	gui_context_setspi_tft(LCD_SPI);
	gui_context_setgpio_tftcs(LCD_CS_PORT ,LCD_CS_PIN);
	gui_context_setgpio_tftdc(LCD_CMD_PORT, LCD_CMD_PIN);
	
	gui_context_setgpio_flashcs(FLASH_CS_PORT, FLASH_CS_PIN);

	gui_context_setspi_flash(FLASH_SPI);
	
	m_flash.flash_init();
	flash_id = fy_flash_readid();
	
#if USER_PRINTF		
	printf("flash readid :%x\n",fy_flash_readid());
#endif
	//gui_context_setarg(E_SETARG_XINDEX,(void*)34);
	
	video_info_t vi = { 240, 240, 16, 0 };
	if(gui_context_init(&vi,&cbs,&m_flash)){
#if USER_PRINTF			
		printf("open page");
#endif		
		APP_Logic_Init();
	}

	
#if USER_PRINTF		
	printf(" init end \n");
#endif		
	APP_IWDG_Init();
}
uint8_t index=1U;
void user_loop(void)
{
    APP_ADC_Task();
    APP_I2C_Task();
    PD_Port_Task();
	APP_Logic_Task();
    APP_IWDG_Refresh();
    //局部逻辑测试
    // switch(g_key_ui_mode)
    // {
    //     case 0:
    //         for(uint8_t i=0U;i<47;i++)
    //         {
    //             g_gfx_op.fill_bmp(0,0,NULL,Array_FLOWER[i]);
    //             if (g_key_ui_mode!=0U)
    //             {
    //                 break;
    //             }
    //         }
    //             break;
    //     case 1:
    //         g_gfx_op.fill_bmp(0,0,NULL,Array_BOARD[0]);
           
    //         break;
    //     case 2:
    //             g_gfx_op.fill_bmp(0,0,NULL,Array_TIME_PAGE[0]);
    //             index=0U;
    //         for(uint8_t i=0U;i<47;i++)
    //         {
    //             g_gfx_op.fill_bmp(20,160,NULL,Array_PROGRESS[i]);
    //             if(g_key_ui_mode!=2u)
    //             {
    //                 break;
    //             }
    //         }
    //             break;
    //     case 3:
    //         rect_t full={0,0,240,240};
    //         g_gfx_op.fill_rect(&full,0x0000);
    //         break;
    // }
}
 