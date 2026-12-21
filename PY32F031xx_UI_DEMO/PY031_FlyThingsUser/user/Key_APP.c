#include "Key_APP.h"

volatile uint8_t g_key_ui_mode = 0U;

static volatile uint32_t s_last_key_tick = 0U;

/**
 * @brief  按键初始化：PB2 配置为上拉输入、下降沿中断，并使能 EXTI2_3 中断
 */
void KEY_APP_Init(void)
{
    GPIO_InitTypeDef gpio_init = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();

    gpio_init.Pin = KEY_APP_PIN;
    gpio_init.Mode = GPIO_MODE_IT_FALLING;
    gpio_init.Pull = GPIO_PULLUP;
    gpio_init.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(KEY_APP_PORT, &gpio_init);

    /* 清除初始化阶段可能产生的挂起标志 */
    __HAL_GPIO_EXTI_CLEAR_IT(KEY_APP_PIN);

    HAL_NVIC_SetPriority(KEY_APP_EXTI_IRQ, 2U, 0U);
    HAL_NVIC_EnableIRQ(KEY_APP_EXTI_IRQ);

    g_key_ui_mode = 0U;
    s_last_key_tick = HAL_GetTick() - KEY_APP_DEBOUNCE_MS;
}

/**
 * @brief  按键 EXTI 中断服务函数
 */
void KEY_APP_EXTI_HANDLER(void)
{
    HAL_GPIO_EXTI_IRQHandler(KEY_APP_PIN);
}

/**
 * @brief  EXTI 回调：按键消抖后递增 UI 模式变量 
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    uint32_t now;

    if (GPIO_Pin == KEY_APP_PIN)
    {
        now = HAL_GetTick();
        if ((uint32_t)(now - s_last_key_tick) >= KEY_APP_DEBOUNCE_MS)
        {
            s_last_key_tick = now;
            if(g_key_ui_mode<=2)
            {
                g_key_ui_mode++;
            }
            else
            {
                g_key_ui_mode=0;
            }
        }
    }
    //充电页/画板页/时间页/黑屏页
}
