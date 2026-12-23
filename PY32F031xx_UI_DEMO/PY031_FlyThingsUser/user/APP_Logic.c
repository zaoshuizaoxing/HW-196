#include "APP_Logic.h"

/* 所有页面数字统一 500ms 刷新周期 */
#define UI_NUMBER_REFRESH_MS        500U
/* 总功率数字图片尺寸：45x62 */
#define TOTAL_PAGE_DIGIT_HEIGHT     62U
static uint32_t s_number_last_tick = 0U;

/* 总功率数字增量刷新缓存：上次显示的位数与各位数字 */
static uint8_t s_total_last_count = 0U;
static uint8_t s_total_last_digits[3];

/**
 * @brief  复位总功率数字增量刷新缓存（整页重绘后调用）
 */
static void total_page_reset_number_cache(void)
{
    s_total_last_count = 0U;
    s_total_last_digits[0] = 0U;
    s_total_last_digits[1] = 0U;
    s_total_last_digits[2] = 0U;
}

/**
 * @brief  用静态背景帧恢复残留窄条（Array_TOTAL[0] 中间带与各帧一致）
 */
static void total_page_restore_strip(uint16_t x, uint16_t width)
{
    rect_t rc;

    if (width == 0U)
    {
        return;
    }
    rc.x = (int16_t)x;
    rc.y = TOTAL_PAGE_DIGIT_Y;
    rc.w = width;
    rc.h = TOTAL_PAGE_DIGIT_HEIGHT;
    g_gfx_op.fill_bmp(rc.x, rc.y, &rc, Array_TOTAL[0]);
}
/*绘制总功率数字增量*/
static void total_page_draw_number(uint16_t value)
{
    uint8_t digits[3];
    uint8_t count;
    uint8_t i;
    uint16_t total_width;
    uint16_t old_width;
    uint16_t old_start;
    uint16_t old_end;
    int16_t start_x;
    uint16_t digit_step;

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
        digits[2] = 0U;
        count = 2U;
    }
    else
    {
        digits[0] = (uint8_t)value;
        digits[1] = 0U;
        digits[2] = 0U;
        count = 1U;
    }

    digit_step = (uint16_t)TOTAL_PAGE_DIGIT_WIDTH + TOTAL_PAGE_DIGIT_GAP;
    total_width = (uint16_t)(count * TOTAL_PAGE_DIGIT_WIDTH) +
                  (uint16_t)((count - 1U) * TOTAL_PAGE_DIGIT_GAP);
    start_x = (int16_t)((TOTAL_PAGE_SCREEN_WIDTH - total_width) / 2U);

    if ((s_total_last_count != 0U) && (count != s_total_last_count))
    {
        /* 位数变化：先恢复旧数字整段区域（含旧间隔，避免残留到新间隔中） */
        old_width = (uint16_t)(s_total_last_count * TOTAL_PAGE_DIGIT_WIDTH) +
                    (uint16_t)((s_total_last_count - 1U) * TOTAL_PAGE_DIGIT_GAP);
        old_start = (uint16_t)((TOTAL_PAGE_SCREEN_WIDTH - old_width) / 2U);
        old_end = (uint16_t)(old_start + old_width);
        total_page_restore_strip(old_start, (uint16_t)(old_end - old_start));
    }

    if (count == s_total_last_count)
    {
        /* 位数不变：仅重绘发生变化的位 */
        for (i = 0U; i < count; i++)
        {
            if (digits[i] != s_total_last_digits[i])
            {
                g_gfx_op.fill_bmp((int16_t)(start_x + (int16_t)(i * digit_step)),
                                  TOTAL_PAGE_DIGIT_Y,
                                  NULL,
                                  Array_TOTAL_NUMBER[digits[i]]);
            }
        }
    }
    else
    {
        /* 位数变化：绘制全部新数字（不透明 45x62 覆盖重叠区域） */
        for (i = 0U; i < count; i++)
        {
            g_gfx_op.fill_bmp((int16_t)(start_x + (int16_t)(i * digit_step)),
                              TOTAL_PAGE_DIGIT_Y,
                              NULL,
                              Array_TOTAL_NUMBER[digits[i]]);
        }
    }

    /* 更新缓存 */
    s_total_last_count = count;
    s_total_last_digits[0] = digits[0];
    s_total_last_digits[1] = digits[1];
    s_total_last_digits[2] = digits[2];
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

/* 总功率页任务：数字按 500ms 节拍刷新 */
static void total_page_task(uint16_t s_value, uint8_t number_due)
{
    static uint8_t s_frame_idx = 0U;
    uint8_t number_changed = 0U;

    if (s_full_drawn == 0U)
    {
        /* 首帧 */
        g_gfx_op.fill_bmp(0, 0, NULL, Array_TOTAL[0]);
        s_full_drawn = 1U;
        s_frame_idx = 1U;
        total_page_reset_number_cache();
        number_changed = 1U;
    }
    else
    {
        total_page_draw_bg_dynamic(s_frame_idx);

        s_frame_idx = (uint8_t)((s_frame_idx + 1U) % TOTAL_PAGE_FRAME_COUNT);

        if (number_due != 0U)
        {
            number_changed = 1U;
        }
    }

    /* 数值变化时直接覆盖绘制数字 */
    if (number_changed)
    {
        total_page_draw_number(s_value);
    }
}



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
 * @brief  画板页任务：插入/拔出立即刷新，功率数字按 500ms 节拍刷新
 */
static void ui_board_task(uint8_t number_due)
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
            s_board_prev_power[port] = power;
        }
        else if ((inserted != 0U) && (s_board_prev_inserted[port] != 0U))
        {
            if ((number_due != 0U) && (power != s_board_prev_power[port]))
            {
                board_draw_port(port, power);
                s_board_prev_power[port] = power;
            }
        }
        else if ((inserted == 0U) && (s_board_prev_inserted[port] != 0U))
        {
            board_restore_port(port);
        }

        s_board_prev_inserted[port] = inserted;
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
 * @brief  TIME 页任务：计时数字按 500ms 节拍刷新，进度动画每轮推进
 */
static void ui_time_task(uint8_t any_inserted, uint8_t number_due)
{
    uint32_t elapsed_min;
    uint16_t hours;
    uint16_t minutes;
    uint16_t now_min;

    if (any_inserted == 0U)
    {
        return;
    }

    if (number_due != 0U)
    {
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
static void ui_charge_task(uint8_t any_inserted, uint8_t number_due)
{
    if (any_inserted != 0U)
    {
        if (s_ui_charge_total == 0U)
        {
            s_ui_charge_total = 1U;
            s_full_drawn = 0U;
        }
        total_page_task(ui_total_power(), number_due);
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
        ui_charge_task(any_inserted, 0U);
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
 * @brief  业务逻辑初始化：清空 UI 状态并播放开机动画
 */
void APP_Logic_Init(void)
{
    uint8_t i;

    s_ui_page = 0xFFU;
    s_ui_page_dirty = 1U;
    s_ui_charge_total = 0U;
    s_have_prev_inserted = 0U;
    s_any_inserted_prev = 0U;
    s_flower_idx = 0U;
    s_time_progress_idx = 0U;
    s_time_start_tick = HAL_GetTick();
    s_time_shown_min = 0xFFFFU;
    s_snail_active = 0U;
    s_snail_loop = 0U;
    s_snail_frame = 0U;
    s_full_drawn = 0U; 
    s_number_last_tick = HAL_GetTick();
    total_page_reset_number_cache();

    for (i = 0U; i < (uint8_t)PD_PORT_COUNT; i++)
    {
        s_prev_inserted[i] = 0U;
    }
    for (i = 0U; i < (uint8_t)BOARD_PORT_COUNT; i++)
    {
        s_board_prev_inserted[i] = 0U;
        s_board_prev_power[i] = 0U;
    }

    /* 开机动画页 */
    gui_context_open_page(0);
    gui_context_run();
    HAL_Delay(3000);
}

/**
 * @brief  主循环业务逻辑：按键切页 + 各页面动画/刷新 + SNAIL 叠加
 */
void APP_Logic_Task(void)
{
    uint8_t target_mode;
    uint8_t any_inserted;
    uint8_t c1c4_rising;
    uint8_t port;
    uint8_t inserted;
    uint8_t number_due;
    uint32_t now;

    /* 所有页面数字统一 500ms 刷新节拍 */
    now = HAL_GetTick();
    number_due = 0U;
    if ((uint32_t)(now - s_number_last_tick) >= UI_NUMBER_REFRESH_MS)
    {
        s_number_last_tick = now;
        number_due = 1U;
    }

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
        ui_charge_task(any_inserted, number_due);
        break;

    case UI_MODE_BOARD:
        ui_board_task(number_due);
        break;

    case UI_MODE_TIME:
        ui_time_task(any_inserted, number_due);
        break;

    case UI_MODE_BLACK:
    default:
        break;
    }
}
