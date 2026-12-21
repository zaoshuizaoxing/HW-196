#ifndef _APP_I2C_H_
#define _APP_I2C_H_

#include "main.h"

#define APP_I2C_SLAVE_COUNT        2U
/* 7 位从机地址 0x2c / 0x2d，PY32 HAL 需要左移 1 位后的 8 位格式 */
#define APP_I2C_SLAVE_ADDR_2C      ((uint16_t)(0x2CU << 1))
#define APP_I2C_SLAVE_ADDR_2D      ((uint16_t)(0x2DU << 1))

#define APP_I2C_REG_PORT_STATUS    0x30U   /* 读：C 口接入状态 */
#define APP_I2C_REG_VOLTAGE        0x10U   /* 读：C1/C2/A 口电压，6 字节小端 */
#define APP_I2C_REG_CURRENT        0x11U   /* 读：C1/C2/A 口电流，6 字节小端 */
#define APP_I2C_REG_STATUS_WR      0x40U   /* 写：回写 0x30 状态字节 */

#define APP_I2C_READ_ROUNDS        5U
#define APP_I2C_RETRY_MAX          3U      /* 每笔事务总尝试次数 */
#define APP_I2C_STEP_DELAY_MS      250U
#define APP_I2C_I2C_TIMEOUT_MS     10U

#define APP_I2C_PORT_C1            0x01U   /* 0x30 bit0：C1 口插入 */
#define APP_I2C_PORT_C2            0x02U   /* 0x30 bit1：C2 口插入 */

typedef struct
{
    uint8_t  port_status;              /* 0x30：bit0=C1 插入，bit1=C2 插入 */
    uint16_t voltage_c1_mv;
    uint16_t voltage_c2_mv;
    uint16_t current_c1_ma;
    uint16_t current_c2_ma;
    uint8_t  status_valid;
    uint8_t  voltage_valid;
    uint8_t  current_valid;
} app_i2c_slave_data_t;

typedef struct
{
    app_i2c_slave_data_t slave[APP_I2C_SLAVE_COUNT]; /* [0]=0x2c，[1]=0x2d */
} app_i2c_data_t;

extern volatile app_i2c_data_t g_app_i2c_data;

void APP_I2C_Init(void);   /* 配置 GPIO/I2C1 并使能状态机 */
void APP_I2C_Task(void);   /* 主循环周期调用，内部非阻塞状态机推进 */

#endif /* _APP_I2C_H_ */
