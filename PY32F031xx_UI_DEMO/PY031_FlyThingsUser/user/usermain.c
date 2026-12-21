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
#include "ui_res_image.h"
#include "graphics/gfx.h"
const S_DEV* uartdev;		
const S_DEV* uart1dev;	

extern const flythings_flash	m_flash;
//花页图片数组
uint8_t Array_FLOWER[48] = {
    11,  // UI_RES_IMAGE_FLOWER1
    22,  // UI_RES_IMAGE_FLOWER2
    33,  // UI_RES_IMAGE_FLOWER3
    44,  // UI_RES_IMAGE_FLOWER4
    54,  // UI_RES_IMAGE_FLOWER5
    55,  // UI_RES_IMAGE_FLOWER6
    56,  // UI_RES_IMAGE_FLOWER7
    57,  // UI_RES_IMAGE_FLOWER8
    58,  // UI_RES_IMAGE_FLOWER9
    12,  // UI_RES_IMAGE_FLOWER10
    13,  // UI_RES_IMAGE_FLOWER11
    14,  // UI_RES_IMAGE_FLOWER12
    15,  // UI_RES_IMAGE_FLOWER13
    16,  // UI_RES_IMAGE_FLOWER14
    17,  // UI_RES_IMAGE_FLOWER15
    18,  // UI_RES_IMAGE_FLOWER16
    19,  // UI_RES_IMAGE_FLOWER17
    20,  // UI_RES_IMAGE_FLOWER18
    21,  // UI_RES_IMAGE_FLOWER19
    23,  // UI_RES_IMAGE_FLOWER20
    24,  // UI_RES_IMAGE_FLOWER21
    25,  // UI_RES_IMAGE_FLOWER22
    26,  // UI_RES_IMAGE_FLOWER23
    27,  // UI_RES_IMAGE_FLOWER24
    28,  // UI_RES_IMAGE_FLOWER25
    29,  // UI_RES_IMAGE_FLOWER26
    30,  // UI_RES_IMAGE_FLOWER27
    31,  // UI_RES_IMAGE_FLOWER28
    32,  // UI_RES_IMAGE_FLOWER29
    34,  // UI_RES_IMAGE_FLOWER30
    35,  // UI_RES_IMAGE_FLOWER31
    36,  // UI_RES_IMAGE_FLOWER32
    37,  // UI_RES_IMAGE_FLOWER33
    38,  // UI_RES_IMAGE_FLOWER34
    39,  // UI_RES_IMAGE_FLOWER35
    40,  // UI_RES_IMAGE_FLOWER36
    41,  // UI_RES_IMAGE_FLOWER37
    42,  // UI_RES_IMAGE_FLOWER38
    43,  // UI_RES_IMAGE_FLOWER39
    45,  // UI_RES_IMAGE_FLOWER40
    46,  // UI_RES_IMAGE_FLOWER41
    47,  // UI_RES_IMAGE_FLOWER42
    48,  // UI_RES_IMAGE_FLOWER43
    49,  // UI_RES_IMAGE_FLOWER44
    50,  // UI_RES_IMAGE_FLOWER45
    51,  // UI_RES_IMAGE_FLOWER46
    52,  // UI_RES_IMAGE_FLOWER47
    53   // UI_RES_IMAGE_FLOWER48
};
//进度条页图片数组
uint8_t Array_PROGRESS[47] = {
    60,   // UI_RES_IMAGE_PROGRESS0
    61,   // UI_RES_IMAGE_PROGRESS1
    71,   // UI_RES_IMAGE_PROGRESS2
    82,   // UI_RES_IMAGE_PROGRESS3
    93,   // UI_RES_IMAGE_PROGRESS4
    103,  // UI_RES_IMAGE_PROGRESS5
    104,  // UI_RES_IMAGE_PROGRESS6
    105,  // UI_RES_IMAGE_PROGRESS7
    106,  // UI_RES_IMAGE_PROGRESS8
    107,  // UI_RES_IMAGE_PROGRESS9
    62,   // UI_RES_IMAGE_PROGRESS11
    64,   // UI_RES_IMAGE_PROGRESS13
    65,   // UI_RES_IMAGE_PROGRESS14
    66,   // UI_RES_IMAGE_PROGRESS15
    67,   // UI_RES_IMAGE_PROGRESS16
    68,   // UI_RES_IMAGE_PROGRESS17
    69,   // UI_RES_IMAGE_PROGRESS18
    70,   // UI_RES_IMAGE_PROGRESS19
    72,   // UI_RES_IMAGE_PROGRESS20
    73,   // UI_RES_IMAGE_PROGRESS21
    74,   // UI_RES_IMAGE_PROGRESS22
    75,   // UI_RES_IMAGE_PROGRESS23
    76,   // UI_RES_IMAGE_PROGRESS24
    77,   // UI_RES_IMAGE_PROGRESS25
    78,   // UI_RES_IMAGE_PROGRESS26
    79,   // UI_RES_IMAGE_PROGRESS27
    80,   // UI_RES_IMAGE_PROGRESS28
    81,   // UI_RES_IMAGE_PROGRESS29
    83,   // UI_RES_IMAGE_PROGRESS30
    84,   // UI_RES_IMAGE_PROGRESS31
    85,   // UI_RES_IMAGE_PROGRESS32
    86,   // UI_RES_IMAGE_PROGRESS33
    87,   // UI_RES_IMAGE_PROGRESS34
    88,   // UI_RES_IMAGE_PROGRESS35
    89,   // UI_RES_IMAGE_PROGRESS36
    90,   // UI_RES_IMAGE_PROGRESS37
    91,   // UI_RES_IMAGE_PROGRESS38
    92,   // UI_RES_IMAGE_PROGRESS39
    94,   // UI_RES_IMAGE_PROGRESS40
    95,   // UI_RES_IMAGE_PROGRESS41
    96,   // UI_RES_IMAGE_PROGRESS42
    97,   // UI_RES_IMAGE_PROGRESS43
    98,   // UI_RES_IMAGE_PROGRESS44
    99,   // UI_RES_IMAGE_PROGRESS45
    100,  // UI_RES_IMAGE_PROGRESS46
    101,  // UI_RES_IMAGE_PROGRESS47
    102   // UI_RES_IMAGE_PROGRESS48
};
//蜗牛页图片数组
uint8_t Array_SNAIL[20] = {
    108,  // UI_RES_IMAGE_SNAIL0
    109,  // UI_RES_IMAGE_SNAIL1
    120,  // UI_RES_IMAGE_SNAIL2
    121,  // UI_RES_IMAGE_SNAIL3
    122,  // UI_RES_IMAGE_SNAIL4
    123,  // UI_RES_IMAGE_SNAIL5
    124,  // UI_RES_IMAGE_SNAIL6
    125,  // UI_RES_IMAGE_SNAIL7
    126,  // UI_RES_IMAGE_SNAIL8
    127,  // UI_RES_IMAGE_SNAIL9
    110,  // UI_RES_IMAGE_SNAIL10
    111,  // UI_RES_IMAGE_SNAIL11
    112,  // UI_RES_IMAGE_SNAIL12
    113,  // UI_RES_IMAGE_SNAIL13
    114,  // UI_RES_IMAGE_SNAIL14
    115,  // UI_RES_IMAGE_SNAIL15
    116,  // UI_RES_IMAGE_SNAIL16
    117,  // UI_RES_IMAGE_SNAIL17
    118,  // UI_RES_IMAGE_SNAIL18
    119   // UI_RES_IMAGE_SNAIL19
};
//时间数字图片数组
uint8_t Array_TIME_NUMBER[10] = {
	129,  // UI_RES_IMAGE_TIME0
	130,  // UI_RES_IMAGE_TIME1
	131,  // UI_RES_IMAGE_TIME2	
	132,  // UI_RES_IMAGE_TIME3
	133,  // UI_RES_IMAGE_TIME4
	134,  // UI_RES_IMAGE_TIME5
	135,  // UI_RES_IMAGE_TIME6
	136,  // UI_RES_IMAGE_TIME7
	137,  // UI_RES_IMAGE_TIME8
	138,  // UI_RES_IMAGE_TIME9
};	
//时间页底板图片数组
uint8_t Array_TIME_PAGE[1] = {
	128,  // UI_RES_IMAGE_TIME_PAGE
};
//总功率页图片数据
uint8_t Array_TOTAL[30] = {
    139,  // UI_RES_IMAGE_TOTAL1
    150,  // UI_RES_IMAGE_TOTAL2
    161,  // UI_RES_IMAGE_TOTAL3
    163,  // UI_RES_IMAGE_TOTAL4
    164,  // UI_RES_IMAGE_TOTAL5
    165,  // UI_RES_IMAGE_TOTAL6
    166,  // UI_RES_IMAGE_TOTAL7
    167,  // UI_RES_IMAGE_TOTAL8
    168,  // UI_RES_IMAGE_TOTAL9
    140,  // UI_RES_IMAGE_TOTAL10
    141,  // UI_RES_IMAGE_TOTAL11
    142,  // UI_RES_IMAGE_TOTAL12
    143,  // UI_RES_IMAGE_TOTAL13
    144,  // UI_RES_IMAGE_TOTAL14
    145,  // UI_RES_IMAGE_TOTAL15
    146,  // UI_RES_IMAGE_TOTAL16
    147,  // UI_RES_IMAGE_TOTAL17
    148,  // UI_RES_IMAGE_TOTAL18
    149,  // UI_RES_IMAGE_TOTAL19
    151,  // UI_RES_IMAGE_TOTAL20
    152,  // UI_RES_IMAGE_TOTAL21
    153,  // UI_RES_IMAGE_TOTAL22
    154,  // UI_RES_IMAGE_TOTAL23
    155,  // UI_RES_IMAGE_TOTAL24
    156,  // UI_RES_IMAGE_TOTAL25
    157,  // UI_RES_IMAGE_TOTAL26
    158,  // UI_RES_IMAGE_TOTAL27
    159,  // UI_RES_IMAGE_TOTAL28
    160,  // UI_RES_IMAGE_TOTAL29
    162   // UI_RES_IMAGE_TOTAL30
};
//总功率数字图片数组
uint8_t Array_TOTAL_NUMBER[10]={
	169,
	170,
	171,
	172,
	173,
	174,
	175,
	176,
	177,
	178
};
//画板页图片
uint8_t Array_BOARD[1] = {
	0,  // UI_RES_IMAGE_BOARD_PAGE
};
//画板数字图片数组（+字母W为功率）
uint8_t Array_BOARD_NUMBER[11]={
	1,2,3,4,5,6,7,8,9,10,179		
};
/* 总功率页参数 */
#define TOTAL_PAGE_DIGIT_WIDTH      45U
#define TOTAL_PAGE_DIGIT_Y          85
#define TOTAL_PAGE_NUMBER_REFRESH_MS 500U
#define TOTAL_PAGE_FRAME_COUNT      30U
#define TOTAL_PAGE_MAX_VALUE        140U
#define TOTAL_PAGE_SCREEN_WIDTH     240U
#define TOTAL_PAGE_SCREEN_HEIGHT    240U

/* 中间行高度取数字图片高度62；上下动态刷新带取两位数字宽度（x=75..164） */
#define TOTAL_PAGE_SLOT_Y           TOTAL_PAGE_DIGIT_Y
#define TOTAL_PAGE_SLOT_H           62U
#define TOTAL_PAGE_MIDDLE_STATIC    1
#define TOTAL_PAGE_DYNAMIC_W        (2U * TOTAL_PAGE_DIGIT_WIDTH)
#define TOTAL_PAGE_DYNAMIC_X        ((TOTAL_PAGE_SCREEN_WIDTH - TOTAL_PAGE_DYNAMIC_W) / 2U)
static uint8_t s_full_drawn = 0U;
/* 背景分块：上行/中间行/下行 */
typedef struct {
    rect_t rc;
    uint8_t dynamic;    /* 1：每帧刷新；0：仅首帧绘制 */
} total_page_bg_part_t;

static const total_page_bg_part_t s_total_page_bg_parts[3] = {
    /* 上行 */
    { { (int16_t)TOTAL_PAGE_DYNAMIC_X, 0, TOTAL_PAGE_DYNAMIC_W, TOTAL_PAGE_SLOT_Y }, 1U },
    /* 中间行 */
    { { 0, TOTAL_PAGE_SLOT_Y, TOTAL_PAGE_SCREEN_WIDTH, TOTAL_PAGE_SLOT_H },
      (uint8_t)((TOTAL_PAGE_MIDDLE_STATIC != 0) ? 0U : 1U) },
    /* 下行 */
    { { (int16_t)TOTAL_PAGE_DYNAMIC_X, (int16_t)(TOTAL_PAGE_SLOT_Y + TOTAL_PAGE_SLOT_H),
        TOTAL_PAGE_DYNAMIC_W,
        (uint16_t)(TOTAL_PAGE_SCREEN_HEIGHT - TOTAL_PAGE_SLOT_Y - TOTAL_PAGE_SLOT_H) }, 1U },
};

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

/* ADC 端口 C5~C8、A1、A2 的插入/拔出消抖计数 */
static uint8_t s_adc_insert_cnt[PD_PORT_ADC_COUNT];
static uint8_t s_adc_remove_cnt[PD_PORT_ADC_COUNT];
static uint32_t s_pd_last_tick = 0U;

/**
 * @brief  端口功率换算：整数 W，四舍五入，超过 65535 饱和
 *         mV × mA = uW，/1000 = mW，/1000 = W；最大 65535×65535 不溢出 uint32
 */
static uint16_t pd_port_calc_power_w(uint32_t voltage_mv, uint32_t current_ma)
{
    uint32_t power_mw;
    uint32_t power_w;

    power_mw = ((voltage_mv * current_ma) + 500UL) / 1000UL;
    power_w = (power_mw + 500UL) / 1000UL;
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
 *         插入判定：对应电流 > 200mA 连续 2 次置插入，<= 200mA 连续 2 次置拔出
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
		/* 开机动画页 */
		gui_context_open_page(0);
		gui_context_run();
		HAL_Delay(4000);
	}
#if USER_PRINTF		
	printf(" init end \n");
#endif		
}
/**
 * @brief  总功率数字绘制：不补前导零，1~3 位按实际宽度水平居中，Y=85
 */
static void   total_page_draw_number(uint16_t value)
{
    uint8_t digits[3];
    uint8_t count;
    uint8_t i;
    uint16_t total_width;
    int16_t start_x;

    if (value > 999U)
    {
        value = 999U;
    }

    if (value >= 100U)
    {
        digits[0] = (uint8_t)(value / 100U);
        digits[1] = (uint8_t)((value / 10U) % 10U);
        digits[2] = (uint8_t)(value % 10U);
        count = 3U;
    }
    else if (value >= 10U)
    {
        digits[0] = (uint8_t)(value / 10U);
        digits[1] = (uint8_t)(value % 10U);
        count = 2U;
    }
    else
    {
        digits[0] = (uint8_t)value;
        count = 1U;
    }

    total_width = (uint16_t)count * TOTAL_PAGE_DIGIT_WIDTH;
    start_x = (int16_t)((TOTAL_PAGE_SCREEN_WIDTH - total_width) / 2U);

    for (i = 0U; i < count; i++)
    {
        g_gfx_op.fill_bmp((int16_t)(start_x + (int16_t)(i * TOTAL_PAGE_DIGIT_WIDTH)),
                          TOTAL_PAGE_DIGIT_Y,
                          NULL,
                          Array_TOTAL_NUMBER[digits[i]]);
    }
}


/* 刷新上下动态窄带 */
static void total_page_draw_bg_dynamic(uint8_t frame)
{
    uint8_t i;
    const total_page_bg_part_t *part;
    uint8_t part_count = (uint8_t)(sizeof(s_total_page_bg_parts) / sizeof(s_total_page_bg_parts[0]));

    for (i = 0U; i < part_count; i++)
    {
        part = &s_total_page_bg_parts[i];
        if ((part->dynamic != 0U) && (part->rc.w != 0U) && (part->rc.h != 0U))
        {
            g_gfx_op.fill_bmp(part->rc.x, part->rc.y, &part->rc, Array_TOTAL[frame]);
        }
    }
}

/* 总功率页任务 */
static void total_page_task( uint16_t s_value)
{
    static uint32_t s_number_last_tick = 0U;
    static uint8_t s_frame_idx = 0U;
   
    uint32_t now = HAL_GetTick();
    uint8_t number_changed = 0U;
    if (s_full_drawn == 0U)
    {
        /* 首帧 */
        g_gfx_op.fill_bmp(0, 0, NULL, Array_TOTAL[0]);
        s_full_drawn = 1U;
        s_frame_idx = 1U;
        s_number_last_tick = now;
        number_changed = 1U;
    }
    else
    {
        if ((uint32_t)(now - s_number_last_tick) >= TOTAL_PAGE_NUMBER_REFRESH_MS)
        {
            s_number_last_tick = now;
            number_changed = 1U;
        }
        total_page_draw_bg_dynamic(s_frame_idx);

        s_frame_idx = (uint8_t)((s_frame_idx + 1U) % TOTAL_PAGE_FRAME_COUNT);
    }

    /* 数值变化时直接覆盖绘制数字 */
    if (number_changed)
    {
        total_page_draw_number(s_value);
    }
}
/* ---------- UI 业务状态与布局 ---------- */
#define UI_MODE_CHARGE              0U   /* FLOWER/TOTAL */
#define UI_MODE_BOARD               1U   /* BOARD 画板页 */
#define UI_MODE_TIME                2U   /* TIME 计时页 */
#define UI_MODE_BLACK               3U   /* BLACK 黑屏页 */
#define UI_MODE_COUNT               4U

#define UI_FLOWER_FRAME_COUNT       48U
#define UI_PROGRESS_FRAME_COUNT     47U
#define UI_SNAIL_FRAME_COUNT        20U
#define UI_SNAIL_LOOP_COUNT         3U

#define BOARD_PORT_COUNT            10U
#define BOARD_CELL_WIDTH            55U
#define BOARD_DIGIT_WIDTH           15U
#define BOARD_DIGIT_MAX             999U
#define TOTAL_DIGIT_MAX             999U

typedef struct
{
    rect_t full;      /* 插入后描黑区域 */
    rect_t temp;      /* 拔出后底板恢复区域 */
    int16_t w_x;      /* 字母 W 位置 */
    int16_t w_y;
    int16_t digit_x;  /* 数字单元格左边界 */
    int16_t digit_y;  /* 数字行 y */
} board_port_layout_t;

static const board_port_layout_t s_board_layout[BOARD_PORT_COUNT] =
{
    /* C1 */ { { 55, 8, 55, 31 },    { 55, 5, 55, 35 },    75, 27,  55, 8   },
    /* C2 */ { { 175, 8, 55, 31 },   { 175, 5, 55, 35 },   195, 27, 175, 8  },
    /* C3 */ { { 55, 56, 55, 31 },   { 55, 56, 55, 35 },   75, 75,  55, 56  },
    /* C4 */ { { 175, 56, 55, 31 },  { 175, 56, 55, 35 },  195, 75, 175, 56 },
    /* C5 */ { { 55, 104, 55, 31 },  { 55, 104, 55, 35 },  75, 123, 55, 104 },
    /* C6 */ { { 175, 104, 55, 31 }, { 175, 104, 55, 35 }, 195, 123, 175, 104 },
    /* C7 */ { { 55, 152, 55, 31 },  { 55, 152, 55, 35 },  75, 171, 55, 152 },
    /* C8 */ { { 175, 152, 55, 31 }, { 175, 152, 55, 35 }, 195, 171, 175, 152 },
    /* A1 */ { { 55, 198, 55, 31 },  { 55, 198, 55, 35 },  75, 219, 55, 198 },
    /* A2 */ { { 175, 198, 55, 31 }, { 175, 198, 55, 35 }, 195, 219, 175, 198 },
};

static const int16_t s_time_digit_x[3] = { 40, 74, 107 };

static uint8_t s_ui_page = 0xFFU;       /* 当前已绘制页面，0xFF 表示尚未绘制 */
static uint8_t s_ui_page_dirty = 1U;    /* 1：需要整页重绘 */
static uint8_t s_ui_charge_total = 0U;  /* 模式0 当前是否显示 TOTAL */

static uint8_t s_prev_inserted[PD_PORT_COUNT];
static uint8_t s_have_prev_inserted = 0U;
static uint8_t s_any_inserted_prev = 0U;

static uint8_t s_board_prev_inserted[BOARD_PORT_COUNT];
static uint16_t s_board_prev_power[BOARD_PORT_COUNT];

static uint8_t s_flower_idx = 0U;

static uint8_t s_time_progress_idx = 0U;
static uint32_t s_time_start_tick = 0U;
static uint16_t s_time_shown_min = 0xFFFFU;

static uint8_t s_snail_active = 0U;
static uint8_t s_snail_loop = 0U;
static uint8_t s_snail_frame = 0U;

/**
 * @brief  汇总 10 个端口功率，整数 W，超过 999 钳位
 */
static uint16_t ui_total_power(void)
{
    uint32_t total = 0UL;
    uint8_t i;

    for (i = 0U; i < (uint8_t)PD_PORT_COUNT; i++)
    {
        total += (uint32_t)g_pd_port_data[i].power_w;
    }
    if (total > TOTAL_DIGIT_MAX)
    {
        total = TOTAL_DIGIT_MAX;
    }
    return (uint16_t)total;
}

/* ---------- BOARD 画板页 ---------- */

/**
 * @brief  绘制端口功率数字：最多 3 位，按位数在 55px 单元格内居中
 */
static void board_draw_port_digits(uint8_t port, uint16_t power_w)
{
    const board_port_layout_t *layout = &s_board_layout[port];
    uint8_t digits[3];
    uint8_t count;
    uint8_t i;
    uint16_t value = power_w;
    int16_t start_x;

    if (value > BOARD_DIGIT_MAX)
    {
        value = BOARD_DIGIT_MAX;
    }

    if (value >= 100U)
    {
        digits[0] = (uint8_t)(value / 100U);
        digits[1] = (uint8_t)((value / 10U) % 10U);
        digits[2] = (uint8_t)(value % 10U);
        count = 3U;
    }
    else if (value >= 10U)
    {
        digits[0] = (uint8_t)(value / 10U);
        digits[1] = (uint8_t)(value % 10U);
        count = 2U;
    }
    else
    {
        digits[0] = (uint8_t)value;
        count = 1U;
    }

    /* 数字图宽 15px：1/2/3 位起点相对单元格左边界偏移 20/12/5 */
    start_x = (int16_t)(layout->digit_x +
                        (int16_t)((BOARD_CELL_WIDTH - ((uint16_t)count * BOARD_DIGIT_WIDTH)) / 2U));

    for (i = 0U; i < count; i++)
    {
        g_gfx_op.fill_bmp((int16_t)(start_x + (int16_t)(i * BOARD_DIGIT_WIDTH)),
                          layout->digit_y,
                          NULL,
                          Array_BOARD_NUMBER[digits[i]]);
    }
}

/**
 * @brief  端口插入/功率变化时绘制：描黑 + 字母 W + 功率数字
 */
static void board_draw_port(uint8_t port, uint16_t power_w)
{
    const board_port_layout_t *layout = &s_board_layout[port];

    g_gfx_op.fill_rect(&layout->full, 0x0000);
    g_gfx_op.fill_bmp(layout->w_x, layout->w_y, NULL, Array_BOARD_NUMBER[10]);
    board_draw_port_digits(port, power_w);
}

/**
 * @brief  端口拔出时用底板区域恢复
 */
static void board_restore_port(uint8_t port)
{
    const board_port_layout_t *layout = &s_board_layout[port];

    g_gfx_op.fill_bmp(layout->temp.x, layout->temp.y, &layout->temp, Array_BOARD[0]);
}

/**
 * @brief  进入画板页：绘制底板并全量绘制当前已插入端口
 */
static void ui_board_enter(void)
{
    uint8_t port;
    uint8_t inserted;
    uint16_t power;

    g_gfx_op.fill_bmp(0, 0, NULL, Array_BOARD[0]);

    for (port = 0U; port < (uint8_t)BOARD_PORT_COUNT; port++)
    {
        inserted = g_pd_port_data[port].inserted;
        power = g_pd_port_data[port].power_w;
        if (inserted != 0U)
        {
            board_draw_port(port, power);
        }
        s_board_prev_inserted[port] = inserted;
        s_board_prev_power[port] = power;
    }
}

/**
 * @brief  画板页任务：仅在端口插入状态/功率变化时刷新对应区域
 */
static void ui_board_task(void)
{
    uint8_t port;
    uint8_t inserted;
    uint16_t power;

    for (port = 0U; port < (uint8_t)BOARD_PORT_COUNT; port++)
    {
        inserted = g_pd_port_data[port].inserted;
        power = g_pd_port_data[port].power_w;

        if ((inserted != 0U) && (s_board_prev_inserted[port] == 0U))
        {
            board_draw_port(port, power);
        }
        else if ((inserted != 0U) && (s_board_prev_inserted[port] != 0U) &&
                 (power != s_board_prev_power[port]))
        {
            board_draw_port(port, power);
        }
        else if ((inserted == 0U) && (s_board_prev_inserted[port] != 0U))
        {
            board_restore_port(port);
        }

        s_board_prev_inserted[port] = inserted;
        s_board_prev_power[port] = power;
    }
}

/* ---------- TIME 计时页 ---------- */

/**
 * @brief  已计时分钟数（无插入返回 0）
 */
static uint32_t ui_time_elapsed_minutes(uint8_t any_inserted)
{
    if (any_inserted == 0U)
    {
        return 0UL;
    }
    return (uint32_t)((HAL_GetTick() - s_time_start_tick) / 60000UL);
}

/**
 * @brief  绘制 3 位补零数字行（百/十/个位）
 */
static void time_draw_digit_row(uint16_t value, int16_t y)
{
    uint8_t d0;
    uint8_t d1;
    uint8_t d2;

    if (value > 999U)
    {
        value = 999U;
    }
    d0 = (uint8_t)(value / 100U);
    d1 = (uint8_t)((value / 10U) % 10U);
    d2 = (uint8_t)(value % 10U);

    g_gfx_op.fill_bmp(s_time_digit_x[0], y, NULL, Array_TIME_NUMBER[d0]);
    g_gfx_op.fill_bmp(s_time_digit_x[1], y, NULL, Array_TIME_NUMBER[d1]);
    g_gfx_op.fill_bmp(s_time_digit_x[2], y, NULL, Array_TIME_NUMBER[d2]);
}

/**
 * @brief  TIME 页整页绘制：底板 + 时/分数字 + 进度帧
 */
static void ui_time_draw_full(uint8_t any_inserted)
{
    uint32_t elapsed_min;
    uint16_t hours;
    uint16_t minutes;
    uint8_t frame;

    g_gfx_op.fill_bmp(0, 0, NULL, Array_TIME_PAGE[0]);

    elapsed_min = ui_time_elapsed_minutes(any_inserted);
    hours = (uint16_t)(elapsed_min / 60UL);
    if (hours > 999U)
    {
        hours = 999U;
    }
    minutes = (uint16_t)(elapsed_min % 60UL);
    s_time_shown_min = (uint16_t)(((uint32_t)hours * 60UL) + (uint32_t)minutes);
    time_draw_digit_row(hours, 64);
    time_draw_digit_row(minutes, 115);

    frame = (any_inserted != 0U) ? s_time_progress_idx : 0U;
    g_gfx_op.fill_bmp(20, 160, NULL, Array_PROGRESS[frame]);
}

/**
 * @brief  TIME 页任务：有插入时计时刷新数字并循环播放进度动画
 */
static void ui_time_task(uint8_t any_inserted)
{
    uint32_t elapsed_min;
    uint16_t hours;
    uint16_t minutes;
    uint16_t now_min;

    if (any_inserted == 0U)
    {
        return;
    }

    elapsed_min = ui_time_elapsed_minutes(1U);
    hours = (uint16_t)(elapsed_min / 60UL);
    if (hours > 999U)
    {
        hours = 999U;
    }
    minutes = (uint16_t)(elapsed_min % 60UL);
    now_min = (uint16_t)(((uint32_t)hours * 60UL) + (uint32_t)minutes);

    /* 小时/分钟变化时才重绘数字 */
    if (now_min != s_time_shown_min)
    {
        s_time_shown_min = now_min;
        time_draw_digit_row(hours, 64);
        time_draw_digit_row(minutes, 115);
    }

    /* 循环播放进度动画 */
    s_time_progress_idx++;
    if (s_time_progress_idx >= UI_PROGRESS_FRAME_COUNT)
    {
        s_time_progress_idx = 0U;
    }
    g_gfx_op.fill_bmp(20, 160, NULL, Array_PROGRESS[s_time_progress_idx]);
}

/* ---------- FLOWER/TOTAL 充电页 ---------- */

/**
 * @brief  模式0 任务：无插入循环 FLOWER；有插入显示 TOTAL 动画+总功率
 */
static void ui_charge_task(uint8_t any_inserted)
{
    if (any_inserted != 0U)
    {
        if (s_ui_charge_total == 0U)
        {
            s_ui_charge_total = 1U;
            s_full_drawn = 0U;
        }
        total_page_task(ui_total_power());
    }
    else
    {
        if (s_ui_charge_total != 0U)
        {
            s_ui_charge_total = 0U;
            s_flower_idx = 0U;
            s_full_drawn = 0U;
        }
        g_gfx_op.fill_bmp(0, 0, NULL, Array_FLOWER[s_flower_idx]);
        s_flower_idx++;
        if (s_flower_idx >= UI_FLOWER_FRAME_COUNT)
        {
            s_flower_idx = 0U;
        }
    }
}

/* ---------- SNAIL 动画 ---------- */

/**
 * @brief  蜗牛动画任务：20 帧 × 3 次循环，播完后标记整页重绘
 */
static void ui_snail_task(void)
{
    g_gfx_op.fill_bmp(0, 0, NULL, Array_SNAIL[s_snail_frame]);

    s_snail_frame++;
    if (s_snail_frame >= UI_SNAIL_FRAME_COUNT)
    {
        s_snail_frame = 0U;
        s_snail_loop++;
        if (s_snail_loop >= UI_SNAIL_LOOP_COUNT)
        {
            s_snail_loop = 0U;
            s_snail_active = 0U;
            s_ui_page_dirty = 1U;
        }
    }
}

/* ---------- 页面切换 ---------- */

/**
 * @brief  进入指定模式页面并完成整页绘制
 */
static void ui_enter_page(uint8_t mode, uint8_t any_inserted)
{
    switch (mode)
    {
    case UI_MODE_CHARGE:
        s_flower_idx = 0U;
        s_full_drawn = 0U;
        s_ui_charge_total = (any_inserted != 0U) ? 1U : 0U;
        ui_charge_task(any_inserted);
        break;

    case UI_MODE_BOARD:
        ui_board_enter();
        break;

    case UI_MODE_TIME:
        if (any_inserted == 0U)
        {
            s_time_progress_idx = 0U;
        }
        s_time_shown_min = 0xFFFFU;
        ui_time_draw_full(any_inserted);
        break;

    case UI_MODE_BLACK:
    default:
        {
            rect_t full = { 0, 0, 240, 240 };
            g_gfx_op.fill_rect(&full, 0x0000);
        }
        break;
    }
}

/**
 * @brief  主循环业务逻辑：采样任务 + 按键切页 + 各页面动画/刷新 + SNAIL 叠加
 */
void user_loop(void)
{
    uint8_t target_mode;
    uint8_t any_inserted;
    uint8_t c1c4_rising;
    uint8_t port;
    uint8_t inserted;

    APP_ADC_Task();
    // APP_I2C_Task();
    PD_Port_Task();

    /* 读取端口插入状态，检测 C1~C4 上升沿与任意插入状态 */
    any_inserted = 0U;
    c1c4_rising = 0U;
    for (port = 0U; port < (uint8_t)PD_PORT_COUNT; port++)
    {
        inserted = g_pd_port_data[port].inserted;
        if (inserted != 0U)
        {
            any_inserted = 1U;
        }
        if ((s_have_prev_inserted != 0U) && (port < (uint8_t)PD_PORT_C5) &&
            (s_prev_inserted[port] == 0U) && (inserted != 0U))
        {
            c1c4_rising = 1U;
        }
        s_prev_inserted[port] = inserted;
    }
    s_have_prev_inserted = 1U;

    /* 有/无插入状态变化：TIME 计时与进度动画复位 */
    if (any_inserted != s_any_inserted_prev)
    {
        s_time_start_tick = HAL_GetTick();
        s_time_progress_idx = 0U;
        s_time_shown_min = 0xFFFFU;
        if ((s_ui_page == UI_MODE_TIME) && (s_snail_active == 0U))
        {
            s_ui_page_dirty = 1U;
        }
        s_any_inserted_prev = any_inserted;
    }

    /* C1~C4 任一从 0 变 1：播放 3 次蜗牛动画，期间不响应按键切页 */
    if ((c1c4_rising != 0U) && (s_snail_active == 0U))
    {
        s_snail_active = 1U;
        s_snail_loop = 0U;
        s_snail_frame = 0U;
    }
    if (s_snail_active != 0U)
    {
        ui_snail_task();
        return;
    }

    /* 按键切页或页面失效：完整重绘目标页面 */
    target_mode = (uint8_t)(g_key_ui_mode % UI_MODE_COUNT);
    if ((target_mode != s_ui_page) || (s_ui_page_dirty != 0U))
    {
        ui_enter_page(target_mode, any_inserted);
        s_ui_page = target_mode;
        s_ui_page_dirty = 0U;
        return;
    }

    /* 当前页面持续逻辑 */
    switch (s_ui_page)
    {
    case UI_MODE_CHARGE:
        ui_charge_task(any_inserted);
        break;

    case UI_MODE_BOARD:
        ui_board_task();
        break;

    case UI_MODE_TIME:
        ui_time_task(any_inserted);
        break;

    case UI_MODE_BLACK:
    default:
        break;
    }
}
