#ifndef _APP_ADC_H_
#define _APP_ADC_H_

#include "main.h"

#define APP_ADC_VOLTAGE_COUNT   3U
#define APP_ADC_CURRENT_COUNT   6U

typedef struct
{
    uint16_t voltage_mv[APP_ADC_VOLTAGE_COUNT];   /* PA1, PA2, PA3 电压 采样数据*/
    uint32_t current_ma[APP_ADC_CURRENT_COUNT];   /* PA4, PA5, PA6, PA7, PB0, PB1电流采样数据*/
} app_adc_data_t;

extern volatile app_adc_data_t g_app_adc_data;

void APP_ADC_Init(void);
void APP_ADC_Sample(void);
void APP_ADC_Task(void);

#endif /* _APP_ADC_H_ */
