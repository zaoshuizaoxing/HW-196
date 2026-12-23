#include "APP_ADC.h" 

#define APP_ADC_VREF_MV             3300UL
#define APP_ADC_ADC_MAX             4095UL
#define APP_ADC_SHUNT_MOHM          50UL
#define APP_ADC_FILTER_SAMPLES      10U
#define APP_ADC_FILTER_USED         (APP_ADC_FILTER_SAMPLES - 2U)
#define APP_ADC_PERIOD_MS           500U
#define APP_ADC_CONV_TIMEOUT_MS     2U
#define APP_ADC_SAMPLE_TIME         ADC_SAMPLETIME_134CYCLES_5
#define APP_ADC_VOLTAGE_GAIN        11UL//电压增益

/* 两点线性校准：V = K*S + B，S 为采样值，偏移量单位与输出一致（电压 mV、电流 mA），K 采用 Q16 定点 */
typedef struct
{
    int32_t k_q16;
    int32_t b_offset;
} app_adc_cal_t;

/* 电压：由 5V(5335mV)、20V(20438mV) 两点拟合：K = 15000/15103 ≈ 0.99318，B ≈ -298.6mV */
#define APP_ADC_VOL_CAL_K_Q16       65089L
#define APP_ADC_VOL_CAL_B_MV        (-299L)

static const app_adc_cal_t s_voltage_cal[APP_ADC_VOLTAGE_COUNT] =
{
    {APP_ADC_VOL_CAL_K_Q16, APP_ADC_VOL_CAL_B_MV},   /* PA1 电压校准参数 */
    {APP_ADC_VOL_CAL_K_Q16, APP_ADC_VOL_CAL_B_MV},   /* PA2 暂用同一组，可按通道单独标定 */
    {APP_ADC_VOL_CAL_K_Q16, APP_ADC_VOL_CAL_B_MV}    /* PA3 暂用同一组，可按通道单独标定 */
};

/* 电流：由 1A(1145mA)、3A(3291mA) 两点拟合：
 * K = (3000-1000)/(3291-1145) = 2000/2146 ≈ 0.931966，Q16 = 61077
 * B = 1000 - K*1145 ≈ -55.1mA → -55mA */
#define APP_ADC_CUR_CAL_K_Q16       61077L
#define APP_ADC_CUR_CAL_B_MA        (-50L)

static const app_adc_cal_t s_current_cal[APP_ADC_CURRENT_COUNT] =
{
    {APP_ADC_CUR_CAL_K_Q16, APP_ADC_CUR_CAL_B_MA},   /* PA4 电流校准参数 */
    {APP_ADC_CUR_CAL_K_Q16, APP_ADC_CUR_CAL_B_MA},   /* PA5 暂用同一组，可按通道单独标定 */
    {65000, -10},   /* PA6 暂用同一组，可按通道单独标定 */
    {65000,  -10L},   /* PA7 暂用同一组，可按通道单独标定 */
    {APP_ADC_CUR_CAL_K_Q16, APP_ADC_CUR_CAL_B_MA},   /* PB0 暂用同一组，可按通道单独标定 */
    {APP_ADC_CUR_CAL_K_Q16, APP_ADC_CUR_CAL_B_MA}    /* PB1 暂用同一组，可按通道单独标定 */
};
typedef enum
{
    APP_ADC_VOLT_PA1 = 0,   /* ADC_IN1 */
    APP_ADC_VOLT_PA2,       /* ADC_IN2 */
    APP_ADC_VOLT_PA3,       /* ADC_IN3 */
    APP_ADC_CURR_PA4,       /* ADC_IN4 */
    APP_ADC_CURR_PA5,       /* ADC_IN5 */
    APP_ADC_CURR_PA6,       /* ADC_IN6 */
    APP_ADC_CURR_PA7,       /* ADC_IN7 */
    APP_ADC_CURR_PB0,       /* ADC_IN8 */
    APP_ADC_CURR_PB1        /* ADC_IN9 */
} app_adc_channel_index_e;

static const uint32_t s_adc_channels[APP_ADC_VOLTAGE_COUNT + APP_ADC_CURRENT_COUNT] =
{
    ADC_CHANNEL_1,
    ADC_CHANNEL_2,
    ADC_CHANNEL_3,
    ADC_CHANNEL_4,
    ADC_CHANNEL_5,
    ADC_CHANNEL_6,
    ADC_CHANNEL_7,
    ADC_CHANNEL_8,
    ADC_CHANNEL_9
};

volatile app_adc_data_t g_app_adc_data;

static ADC_HandleTypeDef s_adc_handle;
static uint8_t s_adc_ready = 0U;
static uint32_t s_last_sample_tick = 0U;

/**
 * @brief  ADC MSP 初始化：配置采样引脚为模拟输入并使能 ADC 时钟
 */
void HAL_ADC_MspInit(ADC_HandleTypeDef *hadc)
{
    GPIO_InitTypeDef gpio_init = {0};

    if (hadc->Instance == ADC1)
    {
        __HAL_RCC_GPIOA_CLK_ENABLE();
        __HAL_RCC_GPIOB_CLK_ENABLE();
        __HAL_RCC_ADC_CLK_ENABLE();

        gpio_init.Mode = GPIO_MODE_ANALOG;
        gpio_init.Pull = GPIO_NOPULL;
        gpio_init.Speed = GPIO_SPEED_FREQ_LOW;

        /* PA1~PA3 电压采样，PA4~PA7 电流采样 */
        gpio_init.Pin = GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3 |
                        GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;
        HAL_GPIO_Init(GPIOA, &gpio_init);

        /* PB0、PB1 电流采样（ADC_IN8、ADC_IN9） */
        gpio_init.Pin = GPIO_PIN_0 | GPIO_PIN_1;
        HAL_GPIO_Init(GPIOB, &gpio_init);
    }
}

/**
 * @brief  单次读取指定 ADC 通道的原始值
 * @param  channel   ADC 通道编号
 * @param  raw       输出的 12 位原始值
 * @return 1 成功，0 失败
 */
static uint8_t app_adc_read_single(uint32_t channel, uint16_t *raw)
{
    ADC_ChannelConfTypeDef channel_conf = {0};

    channel_conf.Channel = channel;
    channel_conf.Rank = ADC_REGULAR_RANK_1;
    channel_conf.SamplingTime = APP_ADC_SAMPLE_TIME;

    if (HAL_ADC_ConfigChannel(&s_adc_handle, &channel_conf) != HAL_OK)
    {
        return 0U;
    }  

    if (HAL_ADC_Start(&s_adc_handle) != HAL_OK)
    {
        return 0U;
    }

    if (HAL_ADC_PollForConversion(&s_adc_handle, APP_ADC_CONV_TIMEOUT_MS) != HAL_OK)
    {
        (void)HAL_ADC_Stop(&s_adc_handle);
        return 0U;
    }

    *raw = (uint16_t)HAL_ADC_GetValue(&s_adc_handle);
    return 1U;
}

/**
 * @brief  单通道连续采样 10 次，去掉 1 个最大值和 1 个最小值后取剩余 8 次平均
 * @param  channel   ADC 通道编号
 * @param  avg_raw   输出的去极值平均值（原始 ADC 值）
 * @return 1 成功，0 失败
 */
static uint8_t app_adc_measure_filtered(uint32_t channel, uint16_t *avg_raw)
{
    uint16_t samples[APP_ADC_FILTER_SAMPLES];
    uint16_t key;
    uint8_t i;
    uint8_t j;
    uint32_t sum = 0UL;

    for (i = 0U; i < APP_ADC_FILTER_SAMPLES; i++)
    {
        if (app_adc_read_single(channel, &samples[i]) == 0U)
        {
            return 0U;
        }
    }

    /* 升序排序，samples[0] 为最小值，samples[9] 为最大值 */
    for (i = 1U; i < APP_ADC_FILTER_SAMPLES; i++)
    {
        key = samples[i];
        j = i;
        while ((j > 0U) && (samples[j - 1U] > key))
        {
            samples[j] = samples[j - 1U];
            j--;
        }
        samples[j] = key;
    }

    for (i = 2U; i < (APP_ADC_FILTER_SAMPLES - 2U); i++)
    {
        sum += samples[i];
    }

    *avg_raw = (uint16_t)(sum / (APP_ADC_FILTER_USED-2));
    return 1U;
}

/**
 * @brief  ADC 原始值换算为电压值（mV），V = raw * 3300 / 4095
 */
static uint16_t app_adc_raw_to_mv(uint16_t raw)
{
    return (uint16_t)((((uint32_t)raw * APP_ADC_VREF_MV)) / APP_ADC_ADC_MAX);
}

/**
 * @brief  电压换算为单向电流值（mA），I = V / 50mΩ
 */
static uint32_t app_adc_mv_to_ma(uint16_t mv)
{
    return ((uint32_t)mv * 1000UL) / APP_ADC_SHUNT_MOHM;
}

/**
 * @brief  通用两点线性校准：Out = K*S + B（Q16 定点），负值钳位到 0
 * @param  cal       校准参数
 * @param  sample    采样值
 * @return 校准后的值
 */
static int32_t app_adc_linear_calibrate(const app_adc_cal_t *cal, int32_t sample)
{
    int32_t value;

    value = (int32_t)((((int64_t)sample * cal->k_q16) + 32768) >> 16);
    value += cal->b_offset;
    if (value < 0)
    {
        value = 0;
    }
    return value;
}

/**
 * @brief  电压通道两点线性校准，输出钳位到 0~65535mV
 * @param  index     电压通道序号
 * @param  sample_mv 采样值（mV）
 * @return 校准后的电压值（mV）
 */
static uint16_t app_adc_voltage_calibrate(uint8_t index, int32_t sample_mv)
{
    int32_t value;

    value = app_adc_linear_calibrate(&s_voltage_cal[index], sample_mv);
    if (value > 65535)
    {
        value = 65535;
    }
    return (uint16_t)value;
}

/**
 * @brief  电流通道两点线性校准，输出单位 mA
 * @param  index     电流通道序号
 * @param  sample_ma 采样值（mA）
 * @return 校准后的电流值（mA）
 */
static uint32_t app_adc_current_calibrate(uint8_t index, int32_t sample_ma)
{
    return (uint32_t)app_adc_linear_calibrate(&s_current_cal[index], sample_ma);
}

/**
 * @brief  初始化 ADC1、采样 GPIO 与校准
 */
void APP_ADC_Init(void)
{
    uint8_t i;

    s_adc_ready = 0U;
    for (i = 0U; i < APP_ADC_VOLTAGE_COUNT; i++)
    {
        g_app_adc_data.voltage_mv[i] = 0U;
    }
    for (i = 0U; i < APP_ADC_CURRENT_COUNT; i++)
    {
        g_app_adc_data.current_ma[i] = 0UL;
    }

    s_adc_handle.Instance = ADC1;
    s_adc_handle.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV8;
    s_adc_handle.Init.Resolution = ADC_RESOLUTION_12B;
    s_adc_handle.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    s_adc_handle.Init.ScanConvMode = 0U;
    s_adc_handle.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
    s_adc_handle.Init.LowPowerAutoWait = DISABLE;
    s_adc_handle.Init.ContinuousConvMode = DISABLE;
    s_adc_handle.Init.DiscontinuousConvMode = DISABLE;
    s_adc_handle.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    s_adc_handle.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
    s_adc_handle.Init.DMAContinuousRequests = DISABLE;
    s_adc_handle.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;

    if (HAL_ADC_Init(&s_adc_handle) != HAL_OK)
    {
        return;
    }

    if (HAL_ADCEx_Calibration_Start(&s_adc_handle) != HAL_OK)
    {
        return;
    }

    s_adc_ready = 1U;
    s_last_sample_tick = HAL_GetTick() - APP_ADC_PERIOD_MS;
}

/**
 * @brief  执行一轮 9 路 ADC 采样并更新全局缓冲区
 */
void APP_ADC_Sample(void)
{
    uint16_t avg_raw;
    uint16_t voltage_mv;
    uint32_t port_mv;
    uint8_t i;

    if (s_adc_ready == 0U)
    {
        return;
    }

    for (i = 0U; i < APP_ADC_VOLTAGE_COUNT; i++)
    {
        if (app_adc_measure_filtered(s_adc_channels[i], &avg_raw) != 0U)
        {
            voltage_mv = app_adc_raw_to_mv(avg_raw);
            port_mv = (uint32_t)voltage_mv * APP_ADC_VOLTAGE_GAIN;
            g_app_adc_data.voltage_mv[i] = app_adc_voltage_calibrate(i, (int32_t)port_mv);
        }
    }

    for (i = 0U; i < APP_ADC_CURRENT_COUNT; i++)
    {
        if (app_adc_measure_filtered(s_adc_channels[APP_ADC_VOLTAGE_COUNT + i], &avg_raw) != 0U)
        {
            voltage_mv = app_adc_raw_to_mv(avg_raw);
            g_app_adc_data.current_ma[i] = app_adc_current_calibrate(i, (int32_t)app_adc_mv_to_ma(voltage_mv));
        }
    }
}

/**
 * @brief  周期任务：每 100ms 执行一轮采样
 */
void APP_ADC_Task(void)
{
    uint32_t now = HAL_GetTick();

    if ((uint32_t)(now - s_last_sample_tick) >= APP_ADC_PERIOD_MS)
    {
        s_last_sample_tick = now;
        APP_ADC_Sample();
    }
}
