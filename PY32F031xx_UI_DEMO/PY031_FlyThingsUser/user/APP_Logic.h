#ifndef _APP_LOGIC_H_
#define _APP_LOGIC_H_
#include "context/guicontext.h"
#include "main.h"
#include "graphics/gfx.h"
#include "usermain.h"
#include "Key_APP.h"
//花页图片数组
static const uint8_t Array_FLOWER[48] = {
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
static const uint8_t Array_PROGRESS[47] = {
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
static const uint8_t Array_SNAIL[20] = {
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
static const uint8_t Array_TIME_NUMBER[10] = {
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
static const uint8_t Array_TIME_PAGE[1] = {
	128,  // UI_RES_IMAGE_TIME_PAGE
};
//总功率页图片数据
static const uint8_t Array_TOTAL[30] = {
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
static const uint8_t Array_TOTAL_NUMBER[10]={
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
static const uint8_t Array_BOARD[1] = {
	0,  // UI_RES_IMAGE_BOARD_PAGE
};
//画板数字图片数组（+字母W为功率）
static const uint8_t Array_BOARD_NUMBER[11]={
	1,2,3,4,5,6,7,8,9,10,179		
};

/* 总功率页参数 */
#define TOTAL_PAGE_DIGIT_WIDTH      45U
#define TOTAL_PAGE_DIGIT_GAP        5U  /* 相邻数字之间的像素间隔 */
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
void APP_Logic_Init(void);   /* 业务逻辑初始化：清空 UI 状态并播放开机动画 */
void APP_Logic_Task(void);   /* 主循环调用：页面切换、动画与数据刷新 */

#endif /* _APP_LOGIC_H_ */
