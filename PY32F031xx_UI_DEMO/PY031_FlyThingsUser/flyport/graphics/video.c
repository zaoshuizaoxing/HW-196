/*
 * SDL_video.c
 *
 *  Created on: Nov 29, 2020
 *      Author: ZKSWE Develop Team
 */
#include "py32f0xx.h"                   // Device header
#include "main.h"
#include "video.h"
#include "graphics/gfx.h"
#include "usermain.h"
#if 1



SPI_HandleTypeDef SpiLcdHandle; 								// FOR LCD



/********************************************************************************
Description:    LCD IO口配置
Input:
Output:
Return:
*********************************************************************************/
static void LcdGPIOInit(void)
{
	GPIO_InitTypeDef GPIO_InitStruct={0};

	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Pin = LCD_BL_PIN; 				//BL  
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	HAL_GPIO_Init(LCD_BL_PORT, &GPIO_InitStruct);
	
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Pin = LCD_CMD_PIN; 				//DC  
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	HAL_GPIO_Init(LCD_CMD_PORT, &GPIO_InitStruct);

	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Pin = LCD_RST_PIN;				//RES 
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	HAL_GPIO_Init(LCD_RST_PORT, &GPIO_InitStruct);

	GPIO_InitStruct.Pull = GPIO_PULLUP;			
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Pin = LCD_CS_PIN;				//NSS  
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	HAL_GPIO_Init(LCD_CS_PORT, &GPIO_InitStruct);

	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Pin = LCD_CLK_PIN; 				//SCK  
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Alternate = LCD_SPI_AF;
	HAL_GPIO_Init(LCD_CLK_PORT, &GPIO_InitStruct);

	GPIO_InitStruct.Pull = GPIO_PULLDOWN;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Pin = LCD_DAT_PIN;				//MOSI 
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Alternate = LCD_SPI_AF;
	HAL_GPIO_Init(LCD_DAT_PORT, &GPIO_InitStruct);	
}
static void LCD_SPI_DMA_Init(void)
{
	LCD_SPI_CLOCK_EN();

	SpiLcdHandle.Instance = LCD_SPI;									 // SPI2
	SpiLcdHandle.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2; // 4分频 48M->12M
	SpiLcdHandle.Init.Direction = SPI_DIRECTION_2LINES;			 // 全双共
	SpiLcdHandle.Init.CLKPolarity = SPI_POLARITY_LOW;				 // 空闲时SCK保持低电平
	SpiLcdHandle.Init.CLKPhase = SPI_PHASE_1EDGE;					 // 数据采样从第一个时钟边沿开始
	SpiLcdHandle.Init.DataSize = SPI_DATASIZE_8BIT;				 // 数据长度为 8BIT
	SpiLcdHandle.Init.FirstBit = SPI_FIRSTBIT_MSB;				 // 先发送MSB
	SpiLcdHandle.Init.NSS = SPI_NSS_SOFT;							 // 硬件控制NSS(使能SPI后则自动拉低,需要关闭SPE(SPI)才能恢复高) SPI_NSS_SOFT;       							// NSS软件模式(使能软件从设备管理)
	SpiLcdHandle.Init.Mode = SPI_MODE_MASTER;						 // 主机模式
	SpiLcdHandle.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE; // 关闭CRC发送
	HAL_SPI_DeInit(&SpiLcdHandle);
	HAL_SPI_Init(&SpiLcdHandle);
	
	__HAL_SPI_ENABLE(&SpiLcdHandle);

}

void LCD_WR_REG(uint8_t CMD)
{
	CLR_CS();
	SET_CMD();
	TFT_SPI_Write_Byte(CMD);
	SET_CS();
}

void LCD_WR_DATA(uint8_t DATA)
{
	CLR_CS();
	SET_DATA();
	TFT_SPI_Write_Byte(DATA);
	SET_CS();
}
void LCD_WR_DATA16(uint16_t DATA)
{
	SET_DATA();
	CLR_CS();

	TFT_SPI_Write_Byte(DATA>>8);
	TFT_SPI_Write_Byte(DATA&0xff);
	SET_CS();
}
#define delay_ms 				HAL_Delay
#define WriteData				LCD_WR_DATA
#define WriteComm 				LCD_WR_REG
#define TFT_WR_DATA8			LCD_WR_DATA
#define TFT_WR_REG 				LCD_WR_REG

	
#define LCD_DIR 0	//����
#define LCD_width 	240
#define LCD_height	240
#define LCD_wramcmd 0X2C
#define LCD_setxcmd 0X2A
#define LCD_setycmd 0X2B
void LCD_Clear(uint16_t color)
{
	LCD_Fill(0,0,LCD_width,LCD_height,color);
}  

bool video_init() {
	
	LcdGPIOInit();
	LCD_SPI_DMA_Init();

#if 0
//GC9307 172x320
	
	RST_HI();
	HAL_Delay(10);
	RST_LOW();
	HAL_Delay(50);
	RST_HI();
	HAL_Delay(120);	

	WriteComm(0xFE);     
	WriteComm(0xEF);
	WriteComm(0x36);    
	WriteData(0x48);   

	WriteComm(0x3A);     
	WriteData(0x05);   
	
	WriteComm(0x86);	
	WriteData(0x98);
	WriteComm(0x89);	
	WriteData(0x03);
	WriteComm(0x8b);	
	WriteData(0x80);	
	WriteComm(0x8d);	
	WriteData(0x33);
	WriteComm(0x8e);	 
	WriteData(0x0f);

	WriteComm(0xe8);
	WriteData(0x12);
	WriteData(0x00);

	WriteComm(0xc3);
	WriteData(0x31);
	WriteComm(0xc4);	
	WriteData(0x00);
	WriteComm(0xc9);	
	WriteData(0x0f);

	WriteComm(0xff);
	WriteData(0x62);

	WriteComm(0x99);	
	WriteData(0x3e);
	WriteComm(0x9d);	
	WriteData(0x4b);
	WriteComm(0x98);	
	WriteData(0x3e);
	WriteComm(0x9c);	
	WriteData(0x4b);	
	
	WriteComm(0xF0);
	WriteData(0x8a);//1_3f
	WriteData(0x0c);//2_3f
	WriteData(0x09);//4_1f
	WriteData(0x08);//6_1f
	WriteData(0x05);//0_f\13_f
	WriteData(0x2f);//20_7f

	WriteComm(0xF2);
	WriteData(0x8a);//1_3f
	WriteData(0x0c);//2_3f
	WriteData(0x09);//4_1f
	WriteData(0x08);//6_1f
	WriteData(0x06);//0_f\13_f
	WriteData(0x2f);//20_7f

	WriteComm(0xF1);
	WriteData(0x49);//43_7f
	WriteData(0x8f);//27\57
	WriteData(0x6f);//36\59
	WriteData(0x2C);//61
	WriteData(0x31);//62
	WriteData(0xff);//50_f\63_f

	WriteComm(0xF3);
	WriteData(0x46);//43_7f
	WriteData(0x7f);//27\57
	WriteData(0x5f);//36\59
	WriteData(0x17);//61
	WriteData(0x19);//62
	WriteData(0xff);//50_f\63_f

	WriteComm(0x11);
	HAL_Delay(120);
	WriteComm(0x29);
	HAL_Delay(60);
	WriteComm(0x2c);
	LED_ON();		//开背光
#else 
// 	SET_CS();
//     LED_OFF();
// 	RST_LOW();
// 	HAL_Delay(20);
// 	RST_HI();
// 	HAL_Delay(20);
 
// 	TFT_WR_REG(0x11);   //Sleep out         
// 	HAL_Delay(120);      //Delay 120ms 

// //7789 240x320	

// 	TFT_WR_REG(0x36);     
// 	TFT_WR_DATA8(0xC0);   

// 	TFT_WR_REG(0x3A);     
// 	TFT_WR_DATA8(0x05);   

// 	TFT_WR_REG(0xB2);     
// 	TFT_WR_DATA8(0x0C);   
// 	TFT_WR_DATA8(0x0C);   
// 	TFT_WR_DATA8(0x00);   
// 	TFT_WR_DATA8(0x33);   
// 	TFT_WR_DATA8(0x33);    

// 	TFT_WR_REG(0xB7);     
// 	TFT_WR_DATA8(0x35);   

// 	TFT_WR_REG(0xBB);     
// 	TFT_WR_DATA8(0x35);   

// 	TFT_WR_REG(0xC2);     
// 	TFT_WR_DATA8(0x01);  

// 	TFT_WR_REG(0xC3);     
// 	TFT_WR_DATA8(0x15);  

// 	TFT_WR_REG(0xC4);     
// 	TFT_WR_DATA8(0x20);  

// 	TFT_WR_REG(0xC6);     
// 	TFT_WR_DATA8(0x0F);  

// 	TFT_WR_REG(0xD0);     
// 	TFT_WR_DATA8(0xA4); 
// 	TFT_WR_DATA8(0xA1); 
	
// 	TFT_WR_REG(0xE0);
// 	TFT_WR_DATA8(0xD0);   
// 	TFT_WR_DATA8(0x08);   
// 	TFT_WR_DATA8(0x0E);   
// 	TFT_WR_DATA8(0x09);   
// 	TFT_WR_DATA8(0x09);   
// 	TFT_WR_DATA8(0x05);   
// 	TFT_WR_DATA8(0x31);   
// 	TFT_WR_DATA8(0x33);   
// 	TFT_WR_DATA8(0x48);   
// 	TFT_WR_DATA8(0x17);   
// 	TFT_WR_DATA8(0x14);   
// 	TFT_WR_DATA8(0x15);   
// 	TFT_WR_DATA8(0x31);   
// 	TFT_WR_DATA8(0x34);   
	

// 	TFT_WR_REG(0xE1);     
// 	TFT_WR_DATA8(0xD0);   
// 	TFT_WR_DATA8(0x08);   
// 	TFT_WR_DATA8(0x0E);   
// 	TFT_WR_DATA8(0x09);   
// 	TFT_WR_DATA8(0x09);   
// 	TFT_WR_DATA8(0x15);   
// 	TFT_WR_DATA8(0x31);   
// 	TFT_WR_DATA8(0x33);   
// 	TFT_WR_DATA8(0x48);   
// 	TFT_WR_DATA8(0x17);   
// 	TFT_WR_DATA8(0x14);   
// 	TFT_WR_DATA8(0x15);   
// 	TFT_WR_DATA8(0x31);   
// 	TFT_WR_DATA8(0x34);
	
// 	TFT_WR_REG(0x21);     //Display on
// 	TFT_WR_REG(0x29);     //Display on

// 	LED_ON();		//开背光	
LED_OFF();
SET_CS();

RST_HI();
HAL_Delay(5U);
RST_LOW();
HAL_Delay(20U);
RST_HI();
HAL_Delay(120U);

TFT_WR_REG(0x01U);
HAL_Delay(20U);

TFT_WR_REG(0xDFU);
TFT_WR_DATA8(0x98U);
TFT_WR_DATA8(0x53U);

TFT_WR_REG(0xDEU);
TFT_WR_DATA8(0x00U);

TFT_WR_REG(0xB2U);
TFT_WR_DATA8(0x32U);

TFT_WR_REG(0xB7U);
TFT_WR_DATA8(0x00U);
TFT_WR_DATA8(0x2DU);
TFT_WR_DATA8(0x00U);
TFT_WR_DATA8(0x55U);

TFT_WR_REG(0xBBU);
TFT_WR_DATA8(0x4CU);
TFT_WR_DATA8(0x31U);
TFT_WR_DATA8(0x46U);
TFT_WR_DATA8(0x71U);
TFT_WR_DATA8(0x73U);
TFT_WR_DATA8(0xF0U);

TFT_WR_REG(0xC0U);
TFT_WR_DATA8(0x26U);
TFT_WR_DATA8(0xA6U);

TFT_WR_REG(0xC1U);
TFT_WR_DATA8(0x16U);

TFT_WR_REG(0xC3U);
TFT_WR_DATA8(0x7DU);
TFT_WR_DATA8(0x08U);
TFT_WR_DATA8(0x0AU);
TFT_WR_DATA8(0x0CU);
TFT_WR_DATA8(0xC4U);
TFT_WR_DATA8(0x73U);
TFT_WR_DATA8(0x22U);
TFT_WR_DATA8(0x77U);

TFT_WR_REG(0xC4U);
TFT_WR_DATA8(0x00U);
TFT_WR_DATA8(0x00U);
TFT_WR_DATA8(0xA0U);
TFT_WR_DATA8(0x79U);
TFT_WR_DATA8(0x0BU);
TFT_WR_DATA8(0x0BU);
TFT_WR_DATA8(0x16U);
TFT_WR_DATA8(0x79U);
TFT_WR_DATA8(0x0BU);
TFT_WR_DATA8(0x0BU);
TFT_WR_DATA8(0x16U);
TFT_WR_DATA8(0x82U);

TFT_WR_REG(0xC8); //G2.0	G2.5	G2.8
TFT_WR_DATA8(0x3F); //0x3F	0x3F	0x3F
TFT_WR_DATA8(0x38); //0x38	0x37	0x36
TFT_WR_DATA8(0x33); //0x33	0x31	0x2F
TFT_WR_DATA8(0x31); //0x31	0x2A	0x29
TFT_WR_DATA8(0x35); //0x35	0x31	0x2E
TFT_WR_DATA8(0x39); //0x39	0x34	0x31
TFT_WR_DATA8(0x34); //0x34	0x2E	0x2B
TFT_WR_DATA8(0x35); //0x35	0x30	0x2C
TFT_WR_DATA8(0x34); //0x34	0x2D	0x2A
TFT_WR_DATA8(0x33); //0x33	0x2C	0x28
TFT_WR_DATA8(0x31); //0x31	0x27	0x22
TFT_WR_DATA8(0x26); //0x26	0x1B	0x15
TFT_WR_DATA8(0x23); //0x23	0x18	0x13
TFT_WR_DATA8(0x1d); //0x1D	0x15	0x13
TFT_WR_DATA8(0x1b); //0x1B	0x17	0x16
TFT_WR_DATA8(0x00); //0x00	0x00	0x00
TFT_WR_DATA8(0x3F); //0x3F	0x3F	0x3F
TFT_WR_DATA8(0x38); //0x38	0x37	0x36
TFT_WR_DATA8(0x33); //0x33	0x31	0x2F
TFT_WR_DATA8(0x21); //0x31	0x2A	0x29
TFT_WR_DATA8(0x35); //0x35	0x31	0x2E
TFT_WR_DATA8(0x39); //0x39	0x34	0x31
TFT_WR_DATA8(0x34); //0x34	0x2E	0x2B
TFT_WR_DATA8(0x35); //0x35	0x30	0x2C
TFT_WR_DATA8(0x34); //0x34	0x2D	0x2A
TFT_WR_DATA8(0x33); //0x33	0x2C	0x28
TFT_WR_DATA8(0x31); //0x31	0x27	0x22
TFT_WR_DATA8(0x26); //0x26	0x1B	0x15
TFT_WR_DATA8(0x23); //0x23	0x18	0x13
TFT_WR_DATA8(0x1d); //0x1D	0x15	0x13
TFT_WR_DATA8(0x1b); //0x1B	0x17	0x16
TFT_WR_DATA8(0x00); //0x00	0x00	0x00

TFT_WR_REG(0xD0);
TFT_WR_DATA8(0x04);
TFT_WR_DATA8(0x04);
TFT_WR_DATA8(0x6e);
TFT_WR_DATA8(0x1C);
TFT_WR_DATA8(0x03);

TFT_WR_REG(0xD7);
TFT_WR_DATA8(0x00);
TFT_WR_DATA8(0x20);

TFT_WR_REG(0xE6);
TFT_WR_DATA8(0x10);

TFT_WR_REG(0xDE);
TFT_WR_DATA8(0x01);

TFT_WR_REG(0xB7);
TFT_WR_DATA8(0x03);
TFT_WR_DATA8(0x13);
TFT_WR_DATA8(0xE5);
TFT_WR_DATA8(0x38);
TFT_WR_DATA8(0x38);

TFT_WR_REG(0xC1);
TFT_WR_DATA8(0x14);
TFT_WR_DATA8(0x15);
TFT_WR_DATA8(0xC0);

TFT_WR_REG(0xC2);
TFT_WR_DATA8(0x06);
TFT_WR_DATA8(0x3A);

TFT_WR_REG(0xC4);
TFT_WR_DATA8(0x72);
TFT_WR_DATA8(0x12);

TFT_WR_REG(0xBE);
TFT_WR_DATA8(0x00);

TFT_WR_REG(0xDE);
TFT_WR_DATA8(0x00);

TFT_WR_REG(0x35);
TFT_WR_DATA8(0x00);

TFT_WR_REG(0x36);
TFT_WR_DATA8(0x60); //00=FW; 03=BW

TFT_WR_REG(0x3A);
TFT_WR_DATA8(0x05); //06=RGB666; 05=RGB565

TFT_WR_REG(0x2A);
TFT_WR_DATA8(0x00);
TFT_WR_DATA8(0x00); //Start_X=0
TFT_WR_DATA8(0x00);
TFT_WR_DATA8(0xEF); //End_X=239

TFT_WR_REG(0x2B);
TFT_WR_DATA8(0x00);
TFT_WR_DATA8(0x00); //Start_Y=0
TFT_WR_DATA8(0x00);
TFT_WR_DATA8(0xEF); //End_Y=239

TFT_WR_REG(0x21);
HAL_Delay(10);

TFT_WR_REG(0x11);
HAL_Delay(120);

TFT_WR_REG(0x29);
HAL_Delay(10);
LED_ON();
#endif	

	return true;
}

void video_deinit() {
}

void video_flip() {
	
}
#endif
