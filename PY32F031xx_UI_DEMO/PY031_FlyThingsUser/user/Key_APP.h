#ifndef _KEY_APP_H_
#define _KEY_APP_H_

#include "main.h"

/* 按键接 PB2，按下为低电平（内部上拉，下降沿触发中断） */
#define KEY_APP_PORT            GPIOB
#define KEY_APP_PIN             GPIO_PIN_2
#define KEY_APP_EXTI_IRQ        EXTI2_3_IRQn
#define KEY_APP_EXTI_HANDLER    EXTI2_3_IRQHandler
#define KEY_APP_DEBOUNCE_MS     20U

/*
 * 每次有效按键按下后递增，供 UI 读取切换模式。咩咩咩咩咩咩咩咩咩咩咩咩咩咩咩咩咩咩咩               
 * UI 可按实际模式数量取模，例如：
 * mode = g_key_ui_mode % UI_MODE_COUNT;
 */
extern volatile uint8_t g_key_ui_mode;

void KEY_APP_Init(void);

#endif /* _KEY_APP_H_ */
