#ifndef _USERMAIN_H_
#define _USERMAIN_H_

#include "main.h"

//printf 
#define USER_PRINTF   0      //需要打印功能开启

//flash size 
#define ADDR4_MODE   0       //flash大于128Mbit需要进入4地址模式

//LCD IO Define
/***
RESET:    PA12
DC		  PA11
CS		  PA15
BL  	  PA9
SPI:      SPI2
CLK:      PA0
MOSI/DAT: PA10
****/

#define LCD_SPI_CLOCK_EN()    __HAL_RCC_SPI2_CLK_ENABLE()                   

#define LCD_RST_PORT		GPIOA
#define LCD_RST_PIN			GPIO_PIN_12

#define LCD_CMD_PORT		GPIOA
#define LCD_CMD_PIN			GPIO_PIN_11

#define LCD_CS_PORT			GPIOA
#define LCD_CS_PIN			GPIO_PIN_15

#define LCD_BL_PORT			GPIOA
#define LCD_BL_PIN			GPIO_PIN_9

#define LCD_CLK_PORT		GPIOA
#define LCD_CLK_PIN			GPIO_PIN_0

#define LCD_DAT_PORT		GPIOA
#define LCD_DAT_PIN			GPIO_PIN_10

#define LCD_SPI				SPI2

#define LCD_SPI_AF          GPIO_AF0_SPI2


#define RST_LOW()	HAL_GPIO_WritePin(LCD_RST_PORT,LCD_RST_PIN,GPIO_PIN_RESET)
#define RST_HI()	HAL_GPIO_WritePin(LCD_RST_PORT,LCD_RST_PIN,GPIO_PIN_SET)


#define LED_OFF() 	HAL_GPIO_WritePin(LCD_BL_PORT,LCD_BL_PIN,GPIO_PIN_RESET)
#define LED_ON() 	HAL_GPIO_WritePin(LCD_BL_PORT,LCD_BL_PIN,GPIO_PIN_SET)

#define SWAP(x) (x>>8)|(x<<8)

//RS
#define SET_CMD()	HAL_GPIO_WritePin(LCD_CMD_PORT,LCD_CMD_PIN,GPIO_PIN_RESET)
#define SET_DATA()	HAL_GPIO_WritePin(LCD_CMD_PORT,LCD_CMD_PIN,GPIO_PIN_SET)


#define CLR_CS()	HAL_GPIO_WritePin(LCD_CS_PORT,LCD_CS_PIN,GPIO_PIN_RESET)
#define SET_CS()	HAL_GPIO_WritePin(LCD_CS_PORT,LCD_CS_PIN,GPIO_PIN_SET)


#define TFT_SPI_Write_Byte(num)		{\
	while(((LCD_SPI->SR) & (SPI_FLAG_TXE)) != (SPI_FLAG_TXE));\
	 *((__IO uint8_t*)&LCD_SPI->DR) = num;\
	 while(((LCD_SPI->SR) & SPI_FLAG_BSY) == SPI_FLAG_BSY); }

/******************************************************************************************/

//ExFlash IO Define	 
/***
SPI:      SPI1
CS		  PB6
CLK  	  PB3
MISO:     PB4
MOSI: 	  PB5

****/
#define FLASH_SPI_CLOCK_EN()  __HAL_RCC_SPI1_CLK_ENABLE() 	 
	 
#define FLASH_CS_PORT		GPIOB
#define FLASH_CS_PIN		GPIO_PIN_6

#define FLASH_CLK_PORT		GPIOB
#define FLASH_CLK_PIN		GPIO_PIN_3

#define FLASH_MOSI_PORT		GPIOB
#define FLASH_MOSI_PIN		GPIO_PIN_5	 
	 
#define FLASH_MISO_PORT		GPIOB
#define FLASH_MISO_PIN		GPIO_PIN_4		 
	 
#define FLASH_SPI			SPI1	 

#define FLASH_SPI_AF        GPIO_AF0_SPI1

#define FLASH_CS_H() 		HAL_GPIO_WritePin(FLASH_CS_PORT, FLASH_CS_PIN, GPIO_PIN_SET);
#define FLASH_CS_L()		HAL_GPIO_WritePin(FLASH_CS_PORT, FLASH_CS_PIN, GPIO_PIN_RESET);





#endif

