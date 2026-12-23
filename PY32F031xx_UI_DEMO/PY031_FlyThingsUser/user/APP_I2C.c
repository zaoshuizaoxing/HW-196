 #include "APP_I2C.h"

#define APP_I2C_CLOCK_SPEED_HZ     100000U
#define APP_I2C_PAYLOAD_SIZE       6U
#define APP_I2C_STATUS_SIZE        1U
#define APP_I2C_STEPS_PER_ROUND    6U
#define APP_I2C_TOTAL_STEPS        (APP_I2C_READ_ROUNDS * APP_I2C_STEPS_PER_ROUND)

typedef enum
{
    APP_I2C_STATE_READ = 0,     /* 3 轮读取中，每次 Task 完成一整轮（6 笔事务） */
    APP_I2C_STATE_WAIT_WRITE,   /* 读取+滤波完成 后时间戳等待 250ms */
    APP_I2C_STATE_WRITE,        /* 向 0x40 回写 0x30 状态，每次 Task 写完两个从机 */
    APP_I2C_STATE_WAIT_READ     /* 写入完成后时间戳等待 250ms 回到读取 */
} app_i2c_state_e;

typedef struct
{
    uint16_t v_c1[APP_I2C_READ_ROUNDS];
    uint16_t v_c2[APP_I2C_READ_ROUNDS];
    uint16_t i_c1[APP_I2C_READ_ROUNDS];
    uint16_t i_c2[APP_I2C_READ_ROUNDS];
    uint8_t  v_ok[APP_I2C_READ_ROUNDS];
    uint8_t  i_ok[APP_I2C_READ_ROUNDS];
    uint8_t  status[APP_I2C_READ_ROUNDS];    /* 每轮 0x30 状态值 */
    uint8_t  status_ok[APP_I2C_READ_ROUNDS]; /* 每轮 0x30 是否读取成功 */
    uint8_t  status_vote_val;                /* 本轮 3 轮多数表决结果（供 0x40 回写） */
    uint8_t  status_vote_valid;              /* 本轮多数表决是否得到严格多数 */
} app_i2c_raw_t;

static const uint16_t s_slave_addr[APP_I2C_SLAVE_COUNT] =
{
    APP_I2C_SLAVE_ADDR_2C,
    APP_I2C_SLAVE_ADDR_2D
};

volatile app_i2c_data_t g_app_i2c_data;

static I2C_HandleTypeDef s_i2c_handle;
static uint8_t s_i2c_ready = 0U;
static app_i2c_raw_t s_raw[APP_I2C_SLAVE_COUNT];
static app_i2c_state_e s_state = APP_I2C_STATE_READ;
static uint8_t s_read_step = 0U;
static uint8_t s_write_index = 0U;
static uint32_t s_state_tick = 0U;

/* 上次成功写入从机 0x40 的状态值，用于与本次多数表决结果比较，一致时跳过写入 */
static uint8_t s_last_status[APP_I2C_SLAVE_COUNT];
static uint8_t s_last_status_valid[APP_I2C_SLAVE_COUNT];

/**
 * @brief  I2C MSP 初始化：使能 GPIOF/I2C1 时钟，PF0=SDA、PF1=SCL 复用 AF12 开漏
 */
void HAL_I2C_MspInit(I2C_HandleTypeDef *hi2c)
{
    GPIO_InitTypeDef gpio_init = {0};

    if (hi2c->Instance == I2C1)
    {
        __HAL_RCC_GPIOF_CLK_ENABLE();
        __HAL_RCC_I2C1_CLK_ENABLE();

        /* PF0=I2C1_SDA、PF1=I2C1_SCL，AF12 */
        gpio_init.Mode = GPIO_MODE_AF_OD;
        gpio_init.Pull = GPIO_PULLUP;
        gpio_init.Speed = GPIO_SPEED_FREQ_HIGH;
        gpio_init.Alternate = GPIO_AF12_I2C1;
        gpio_init.Pin = GPIO_PIN_0 | GPIO_PIN_1;
        HAL_GPIO_Init(GPIOF, &gpio_init);
    }
}

/**
 * @brief  小端 16 位解析：byte0 为低字节，byte1 为高字节
 */
static uint16_t app_i2c_le16(const uint8_t *buf)
{
    return (uint16_t)((uint16_t)buf[0] | ((uint16_t)buf[1] << 8));
}

/**
 * @brief  带重试的寄存器读取，最多尝试 APP_I2C_RETRY_MAX 次
 * @return 1 成功，0 失败
 */
static uint8_t app_i2c_mem_read_retry(uint16_t dev_addr, uint16_t reg, uint8_t *buf, uint16_t len)
{
    uint8_t attempt;

    for (attempt = 0U; attempt < APP_I2C_RETRY_MAX; attempt++)
    {
        if (HAL_I2C_Mem_Read(&s_i2c_handle,
                             dev_addr,
                             reg,
                             I2C_MEMADD_SIZE_8BIT,
                             buf,
                             len,
                             APP_I2C_I2C_TIMEOUT_MS) == HAL_OK)
        {
            return 1U;
        }
    }
    return 0U;
}

/**
 * @brief  带重试的寄存器写入，最多尝试 APP_I2C_RETRY_MAX 次
 * @return 1 成功，0 失败
 */
static uint8_t app_i2c_mem_write_retry(uint16_t dev_addr, uint16_t reg, uint8_t value)
{
    uint8_t attempt;
    uint8_t data;

    data = value;
    for (attempt = 0U; attempt < APP_I2C_RETRY_MAX; attempt++)
    {
        if (HAL_I2C_Mem_Write(&s_i2c_handle,
                              dev_addr,
                              reg,
                              I2C_MEMADD_SIZE_8BIT,
                              &data,
                              APP_I2C_STATUS_SIZE,
                              APP_I2C_I2C_TIMEOUT_MS) == HAL_OK)
        {
            return 1U;
        }
    }
    return 0U;
}

/**
 * @brief  清零 3 轮采样缓存及本轮状态有效标志
 */
static void app_i2c_clear_samples(void)
{
    uint8_t i;
    uint8_t j;

    for (i = 0U; i < APP_I2C_SLAVE_COUNT; i++)
    {
        s_raw[i].status_vote_val = 0U;
        s_raw[i].status_vote_valid = 0U;
        for (j = 0U; j < APP_I2C_READ_ROUNDS; j++)
        {
            s_raw[i].v_c1[j] = 0U;
            s_raw[i].v_c2[j] = 0U;
            s_raw[i].i_c1[j] = 0U;
            s_raw[i].i_c2[j] = 0U;
            s_raw[i].v_ok[j] = 0U;
            s_raw[i].i_ok[j] = 0U;
            s_raw[i].status[j] = 0U;
            s_raw[i].status_ok[j] = 0U;
        }
    }
}

/**
 * @brief  3 轮中值滤波：对有效样本升序排序后取中位数
 *         有效样本为奇数时取中间值，为偶数（如 2 个）时取中间两值平均
 * @param  samples  3 轮样本
 * @param  ok       各轮采样是否有效
 * @param  out      滤波结果
 * @param  valid    输出 1 有效、0 无有效样本
 */
static void app_i2c_filter_u16(const uint16_t *samples, const uint8_t *ok, uint16_t *out, uint8_t *valid)
{
    uint16_t values[APP_I2C_READ_ROUNDS];
    uint16_t key;
    uint32_t sum;
    uint8_t count = 0U;
    uint8_t i;
    uint8_t j;

    for (i = 0U; i < APP_I2C_READ_ROUNDS; i++)
    {
        if (ok[i] != 0U)
        {
            values[count] = samples[i];
            count++;
        }
    }

    if (count == 0U)
    {
        *valid = 0U;
        return;
    }

    /* 升序排序 */
    for (i = 1U; i < count; i++)
    {
        key = values[i];
        j = i;
        while ((j > 0U) && (values[j - 1U] > key))
        {
            values[j] = values[j - 1U];
            j--;
        }
        values[j] = key;
    }

    if ((count & 1U) != 0U)
    {
        *out = values[count / 2U];
    }
    else
    {
        sum = (uint32_t)values[(count / 2U) - 1U] + (uint32_t)values[count / 2U];
        *out = (uint16_t)((sum + 1UL) / 2UL);
    }
    *valid = 1U;
}

/**
 * @brief  0x30 状态 3 轮多数表决：在成功读取的样本中，某值票数超过一半则采纳
 * @param  src    采样缓存
 * @param  out    表决结果
 * @param  valid  输出 1 得到严格多数、0 无有效样本或无严格多数
 */
static void app_i2c_vote_status(const app_i2c_raw_t *src, uint8_t *out, uint8_t *valid)
{
    uint8_t values[APP_I2C_READ_ROUNDS];
    uint8_t count = 0U;
    uint8_t best_val = 0U;
    uint8_t best_hits = 0U;
    uint8_t hits;
    uint8_t i;
    uint8_t j;

    for (i = 0U; i < APP_I2C_READ_ROUNDS; i++)
    {
        if (src->status_ok[i] != 0U)
        {
            values[count] = src->status[i];
            count++;
        }
    }

    if (count == 0U)
    {
        *valid = 0U;
        return;
    }

    for (i = 0U; i < count; i++)
    {
        hits = 0U;
        for (j = 0U; j < count; j++)
        {
            if (values[j] == values[i])
            {
                hits++;
            }
        }
        if (hits > best_hits)
        {
            best_hits = hits;
            best_val = values[i];
        }
    }

    /* 严格多数：票数 > 有效样本数的一半 */
    if (((uint16_t)best_hits * 2U) > (uint16_t)count)
    {
        *out = best_val;
        *valid = 1U;
    }
    else
    {
        *valid = 0U;
    }
}

/**
 * @brief  3 轮读取结束后滤波并提交到全局数据（无效字段保留上次值）
 */
static void app_i2c_commit(void)
{
    const app_i2c_raw_t *src;
    uint16_t value;
    uint8_t valid;
    uint8_t status;
    uint8_t i;

    for (i = 0U; i < APP_I2C_SLAVE_COUNT; i++)
    {
        src = &s_raw[i];

        app_i2c_vote_status(src, &status, &valid);
        if (valid != 0U)
        {
            s_raw[i].status_vote_val = status;
            s_raw[i].status_vote_valid = 1U;
            g_app_i2c_data.slave[i].port_status = status;
            g_app_i2c_data.slave[i].status_valid = 1U;
        }
        else
        {
            s_raw[i].status_vote_valid = 0U;
        }

        app_i2c_filter_u16(src->v_c1, src->v_ok, &value, &valid);
        if (valid != 0U)
        {
            g_app_i2c_data.slave[i].voltage_c1_mv = value;
            g_app_i2c_data.slave[i].voltage_valid = 1U;
        }

        app_i2c_filter_u16(src->v_c2, src->v_ok, &value, &valid);
        if (valid != 0U)
        {
            g_app_i2c_data.slave[i].voltage_c2_mv = value;
            g_app_i2c_data.slave[i].voltage_valid = 1U;
        }

        app_i2c_filter_u16(src->i_c1, src->i_ok, &value, &valid);
        if (valid != 0U)
        {
            g_app_i2c_data.slave[i].current_c1_ma = value;
            g_app_i2c_data.slave[i].current_valid = 1U;
        }

        app_i2c_filter_u16(src->i_c2, src->i_ok, &value, &valid);
        if (valid != 0U)
        {
            g_app_i2c_data.slave[i].current_c2_ma = value;
            g_app_i2c_data.slave[i].current_valid = 1U;
        }
    }
}

/**
 * @brief  READ 状态推进一步：执行一笔 I2C 事务
 *         步骤顺序（每轮 6 步）：2c@0x30 -> 2d@0x30 -> 2c@0x10 -> 2d@0x10 -> 2c@0x11 -> 2d@0x11
 *         由 APP_I2C_Task 每次调用循环执行一整轮 6 步
 */
static void app_i2c_handle_read_step(uint32_t now)
{
    uint8_t idx = (uint8_t)(s_read_step % APP_I2C_STEPS_PER_ROUND);
    uint8_t round = (uint8_t)(s_read_step / APP_I2C_STEPS_PER_ROUND);
    uint8_t slave = (uint8_t)(idx & 1U);
    uint8_t kind = (uint8_t)(idx >> 1);
    uint8_t buf[APP_I2C_PAYLOAD_SIZE];
    uint16_t addr = s_slave_addr[slave];

    if (kind == 0U)
    {
        /* 0x30：C 口接入状态，1 字节 */
        if (app_i2c_mem_read_retry(addr, APP_I2C_REG_PORT_STATUS, buf, APP_I2C_STATUS_SIZE) != 0U)
        {
            s_raw[slave].status[round] = buf[0];
            s_raw[slave].status_ok[round] = 1U;
        }
    }
    else if (kind == 1U)
    {
        /* 0x10：电压 6 字节 = C1(2B) + C2(2B) + A 口(2B)，小端，仅使用 C1/C2 */
        if (app_i2c_mem_read_retry(addr, APP_I2C_REG_VOLTAGE, buf, APP_I2C_PAYLOAD_SIZE) != 0U)
        {
            s_raw[slave].v_c1[round] = app_i2c_le16(&buf[0]);
            s_raw[slave].v_c2[round] = app_i2c_le16(&buf[2]);
            s_raw[slave].v_ok[round] = 1U;
        }
    }
    else
    {
        /* 0x11：电流 6 字节，布局同 0x10 */
        if (app_i2c_mem_read_retry(addr, APP_I2C_REG_CURRENT, buf, APP_I2C_PAYLOAD_SIZE) != 0U)
        {
            s_raw[slave].i_c1[round] = app_i2c_le16(&buf[0]);
            s_raw[slave].i_c2[round] = app_i2c_le16(&buf[2]);
            s_raw[slave].i_ok[round] = 1U;
        }
    }

    s_read_step++;
    if (s_read_step >= APP_I2C_TOTAL_STEPS)
    {
        app_i2c_commit();
        s_state = APP_I2C_STATE_WAIT_WRITE;
        s_state_tick = now;
    }
}

/**
 * @brief  WRITE 状态推进一步：向一个从机的 0x40 写入其本轮 0x30 多数表决结果
 *         本次表决结果与上次成功写入的状态一致时跳过写入
 *         由 APP_I2C_Task 在同一次调用内循环写完两个从机
 */
static void app_i2c_handle_write_step(uint32_t now)
{
    uint8_t status;
    uint8_t write_ok;

    if (s_write_index < APP_I2C_SLAVE_COUNT)
    {
        if (s_raw[s_write_index].status_vote_valid != 0U)
        {
            status = s_raw[s_write_index].status_vote_val;
            if ((s_last_status_valid[s_write_index] == 0U) ||
                (s_last_status[s_write_index] != status))
            {
                write_ok = app_i2c_mem_write_retry(s_slave_addr[s_write_index],
                                                   APP_I2C_REG_STATUS_WR,
                                                   status);
                if (write_ok != 0U)
                {
                    s_last_status[s_write_index] = status;
                    s_last_status_valid[s_write_index] = 1U;
                }
            }
        }
        s_write_index++;
    }

    if (s_write_index >= APP_I2C_SLAVE_COUNT)
    {
        app_i2c_clear_samples();
        s_state = APP_I2C_STATE_WAIT_READ;
        s_state_tick = now;
    }
}

/**
 * @brief  初始化 I2C1（PF0=SDA、PF1=SCL）与状态机
 */
void APP_I2C_Init(void)
{
    uint8_t i;
    uint8_t j;

    s_i2c_ready = 0U;

    for (i = 0U; i < APP_I2C_SLAVE_COUNT; i++)
    {
        g_app_i2c_data.slave[i].port_status = 0U;
        g_app_i2c_data.slave[i].voltage_c1_mv = 0U;
        g_app_i2c_data.slave[i].voltage_c2_mv = 0U;
        g_app_i2c_data.slave[i].current_c1_ma = 0U;
        g_app_i2c_data.slave[i].current_c2_ma = 0U;
        g_app_i2c_data.slave[i].status_valid = 0U;
        g_app_i2c_data.slave[i].voltage_valid = 0U;
        g_app_i2c_data.slave[i].current_valid = 0U;

        s_last_status[i] = 0U;
        s_last_status_valid[i] = 0U;

        s_raw[i].status_vote_val = 0U;
        s_raw[i].status_vote_valid = 0U;
        for (j = 0U; j < APP_I2C_READ_ROUNDS; j++)
        {
            s_raw[i].v_c1[j] = 0U;
            s_raw[i].v_c2[j] = 0U;
            s_raw[i].i_c1[j] = 0U;
            s_raw[i].i_c2[j] = 0U;
            s_raw[i].v_ok[j] = 0U;
            s_raw[i].i_ok[j] = 0U;
            s_raw[i].status[j] = 0U;
            s_raw[i].status_ok[j] = 0U;
        }
    }

    s_state = APP_I2C_STATE_READ;
    s_read_step = 0U;
    s_write_index = 0U;
    s_state_tick = HAL_GetTick();

    s_i2c_handle.Instance = I2C1;
    s_i2c_handle.Init.ClockSpeed = APP_I2C_CLOCK_SPEED_HZ;
    s_i2c_handle.Init.DutyCycle = I2C_DUTYCYCLE_2;
    s_i2c_handle.Init.DataHoldTimeSel = I2C_DATA_HOLD_TIME_HARDWARE;
    s_i2c_handle.Init.OwnAddress1 = 0U;
    s_i2c_handle.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    s_i2c_handle.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;

    if (HAL_I2C_Init(&s_i2c_handle) != HAL_OK)
    {
        return;
    }

    s_i2c_ready = 1U;
}

/**
 * @brief  周期任务：状态机推进
 *         每次调用完成一轮 6 笔读取，3 轮后滤波提交 -> 时间戳等待 250ms
 *         -> 单次调用写完两个从机的 0x40 -> 时间戳等待 250ms -> 重新读取
 */
void APP_I2C_Task(void)
{
    uint32_t now;

    if (s_i2c_ready == 0U)
    {
        return;
    }

    now = HAL_GetTick();

    switch (s_state)
    {
    case APP_I2C_STATE_READ:
        {
            uint8_t step;
            /* 每次调用完成一轮 6 笔事务（idx 0~5），3 轮共 3 次主循环调用 */
            for (step = 0U;
                 (step < APP_I2C_STEPS_PER_ROUND) && (s_state == APP_I2C_STATE_READ);
                 step++)
            {
                app_i2c_handle_read_step(now);
            }
        }
        break;

    case APP_I2C_STATE_WAIT_WRITE:
        if ((uint32_t)(now - s_state_tick) >= APP_I2C_STEP_DELAY_MS)
        {
            s_write_index = 0U;
            s_state = APP_I2C_STATE_WRITE;
        }
        break;

    case APP_I2C_STATE_WRITE:
        /* 单次调用内连续写完两个从机的 0x40，完成后进入 WAIT_READ */
        while (s_state == APP_I2C_STATE_WRITE)
        {
            app_i2c_handle_write_step(now);
        }
        break;

    case APP_I2C_STATE_WAIT_READ:
        if ((uint32_t)(now - s_state_tick) >= APP_I2C_STEP_DELAY_MS)
        {
            s_read_step = 0U;
            s_state = APP_I2C_STATE_READ;
        }
        break;

    default:
        s_state = APP_I2C_STATE_READ;
        break;
    }
}
