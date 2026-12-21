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
//时间页图片数组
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
uint8_t sign=0;

/* 总功率页测试参数 */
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
	//测试spi读取flash和写入显示屏数据
	//rect_t full = { 0, 0, 240, 240 };
    // g_gfx_op.fill_rect(&full, 0xF800);
    // HAL_Delay(300);
	//g_gfx_op.fill_bmp(0, 0, NULL, UI_RES_IMAGE_W);
#if USER_PRINTF			
		printf("open page");
#endif		
		// gui_context_open_page(0);
		// gui_context_run();
		// HAL_Delay(4000);
	}
#if USER_PRINTF		
	printf(" init end \n");
#endif		
}


/**
 * @brief  总功率数字绘制：0~140 不补前导零，1~3 位按实际宽度水平居中，Y=85
 */
static void   total_page_draw_number(uint16_t value)
{
    uint8_t digits[3];
    uint8_t count;
    uint8_t i;
    uint16_t total_width;
    int16_t start_x;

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

/* 总功率页测试任务 */
static void total_page_test_task(void)
{
    static uint32_t s_number_last_tick = 0U;
    static uint8_t s_frame_idx = 0U;
    static uint16_t s_value = 0U;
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
            if (s_value < TOTAL_PAGE_MAX_VALUE)
            {
                s_value++;
                number_changed = 1U;
            }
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
uint16_t sign1=0;
//画板页对应10组底板恢复(对应调用 g_gfx_op.fill_bmp(TEMP4.x,TEMP4.y,&TEMP4,Array_BOARD[0]);)
// rect_t TEMP1={55,5,55,35};
//  rect_t TEMP2={175,5,55,35};
//rect_t TEMP3={55,56,55,35};
// rect_t TEMP4={175,56,55,35};
// rect_t TEMP5={55,104,55,35};
// rect_t TEMP6={175,104,55,35};
// rect_t TEMP7={55,152,55,35};
// rect_t TEMP8={175,152,55,35};
// rect_t TEMP9={55,198,55,35};
// rect_t TEMP10={175,198,55,35};
void user_loop(void){
	// APP_ADC_Task();
	// APP_I2C_Task();
    // if(g_key_ui_mode==0)
    // {
    //   total_page_test_task();
    //     if(g_key_ui_mode!=0)
    //     {
    //         s_full_drawn = 0U;    
    //     } 
    // }
    // else if(g_key_ui_mode==1)
    // {
        // if(sign1==0)
        // {
        //     g_gfx_op.fill_bmp(0, 0, NULL,Array_BOARD[0]);
            //画板页对应位置描黑
            // rect_t full1 = {55,8,55,31};
            // g_gfx_op.fill_rect(&full1, 0x0000);
            // rect_t full2={175,8,55,31};
            // g_gfx_op.fill_rect(&full2, 0x0000);

            // rect_t full3={55,56,55,31};
            // g_gfx_op.fill_rect(&full3, 0x0000);
            // rect_t full4={175,56,55,31};
            // g_gfx_op.fill_rect(&full4, 0x0000);

            // rect_t full5={55,104,55,31};
            // g_gfx_op.fill_rect(&full5, 0x0000);
            // rect_t full6={175,104,55,31};
            // g_gfx_op.fill_rect(&full6, 0x0000);

            // rect_t full7={55,152,55,31}; 
            // g_gfx_op.fill_rect(&full7, 0x0000);
            // rect_t full8={175,152,55,31};
            // g_gfx_op.fill_rect(&full8, 0x0000);

            // rect_t full9={55,198,55,31};
            // g_gfx_op.fill_rect(&full9, 0x0000);
            // rect_t full10={175,198,55,31};
            // g_gfx_op.fill_rect(&full10, 0x0000);
            //画板页字母w对应位置显示
            // g_gfx_op.fill_bmp(75,27,NULL, Array_BOARD_NUMBER[10]);
            // g_gfx_op.fill_bmp(195,27,NULL, Array_BOARD_NUMBER[10]);

            // g_gfx_op.fill_bmp(75,75,NULL, Array_BOARD_NUMBER[10]);
            // g_gfx_op.fill_bmp(195,75,NULL, Array_BOARD_NUMBER[10]);

            // g_gfx_op.fill_bmp(75,123,NULL, Array_BOARD_NUMBER[10]);
            // g_gfx_op.fill_bmp(195,123,NULL, Array_BOARD_NUMBER[10]);

            // g_gfx_op.fill_bmp(75,171,NULL, Array_BOARD_NUMBER[10]);
            // g_gfx_op.fill_bmp(195,171,NULL, Array_BOARD_NUMBER[10]);

            // g_gfx_op.fill_bmp(75,219,NULL, Array_BOARD_NUMBER[10]);
            // g_gfx_op.fill_bmp(195,219,NULL, Array_BOARD_NUMBER[10]);
        //     sign1=1;
        // }
        //画板页对应数字位置显示
        // g_gfx_op.fill_bmp(75,8,NULL,Array_BOARD_NUMBER[9]);
        // g_gfx_op.fill_bmp(195,8,NULL, Array_BOARD_NUMBER[8]);

        // g_gfx_op.fill_bmp(75,56,NULL, Array_BOARD_NUMBER[7]);
        // g_gfx_op.fill_bmp(195,56,NULL, Array_BOARD_NUMBER[6]);

        // g_gfx_op.fill_bmp(75,104,NULL, Array_BOARD_NUMBER[5]);
        // g_gfx_op.fill_bmp(195,104,NULL, Array_BOARD_NUMBER[4]);

        // g_gfx_op.fill_bmp(75,152,NULL, Array_BOARD_NUMBER[3]);
        // g_gfx_op.fill_bmp(195,152,NULL, Array_BOARD_NUMBER[2]);

        // g_gfx_op.fill_bmp(75,198,NULL, Array_BOARD_NUMBER[1]);
        // g_gfx_op.fill_bmp(195,198,NULL, Array_BOARD_NUMBER[0]);
    // } 
    // else if(g_key_ui_mode==2)
    // {
        if(sign1==0)
        {
            g_gfx_op.fill_bmp(0, 0, NULL,Array_TIME_PAGE[0]);
            sign1=1; 
        }
        //时间页数字对应位置显示
        // g_gfx_op.fill_bmp(40,64,NULL, Array_TIME_NUMBER[1]);//百位
        // g_gfx_op.fill_bmp(74,64,NULL, Array_TIME_NUMBER[1]);//十位
        g_gfx_op.fill_bmp(107,64,NULL, Array_TIME_NUMBER[1]);//个位

        g_gfx_op.fill_bmp(40,115,NULL, Array_TIME_NUMBER[1]);//百位
        // g_gfx_op.fill_bmp(74,115,NULL, Array_TIME_NUMBER[1]);//十位
        // g_gfx_op.fill_bmp(107,115,NULL, Array_TIME_NUMBER[1]);//个位

        
        for(uint8_t i=0;i<47;i++)
        {
            g_gfx_op.fill_bmp(20, 160, NULL, Array_PROGRESS[i]);
        }

    // }
    // else{
    //     rect_t full = { 0, 0, 240, 240 };
    //     g_gfx_op.fill_rect(&full, 0x0000);  
    // } 
                     
}
