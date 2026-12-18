#include <main.h>
#include "SerialFlash.h"
#include "context/guicontext.h"
#include "usermain.h"

#define CMD_RDID 0x9F
#define CMD_READ 0x03
#define CMD_WREN 0x06
#define CMD_PP   0x02
#define CMD_RDSR 0x05
#define CMD_SE   0x20//0xD8
#define STATUS_WIP 0x01

#define W25X_ChipErase			            0xC7

SPI_HandleTypeDef FlashSpiHandle;								//FOR P25QXX
DMA_HandleTypeDef HdmaCh2;
DMA_HandleTypeDef HdmaCh3;




/**
SPI Flash 

CS: 		PB6
CLK:		PB3
MOSI:		PB5
MISO:		PB4

***/

//extern prototypes
void Error_Handler(void);

//private variables
//DMA handle for reading pixels from SPI peripheral

//Status flag. Non-zero when receiving data
static volatile uint8_t isReceivingData = 0;

/* Chip Select macro definition */

extern GPIO_TypeDef* FLASHCS_GPIO ;
extern uint16_t FLASHCS_PIN;
extern SPI_TypeDef* FlashSPI;
#define SPI_FLASHID							FlashSPI
#define FLASHDMA_SPI2			
#define FLASH_CS_LOW()                     {FLASHCS_GPIO->BRR = FLASHCS_PIN;}//HAL_GPIO_WritePin(FLASH_CS_GPIO_PORT, FLASH_CS_PIN, GPIO_PIN_RESET)
#define FLASH_CS_HIGH()                    {FLASHCS_GPIO->BSRR = FLASHCS_PIN;}//HAL_GPIO_WritePin(FLASH_CS_GPIO_PORT, FLASH_CS_PIN, GPIO_PIN_SET)
#define SPI_FLASH   						FlashSpiHandle.Instance
static void enter4addrmode();
/********************************************************************************************************
**函数信息 :
**功能描述 :
**输入参数 :
**输出参数 :
**    备注 :
********************************************************************************************************/
static void P25QXX_SPI_DMA_Init(void)
{
	FLASH_SPI_CLOCK_EN();    

	/*De-Initialize the SPI peripheral*/
	FlashSpiHandle.Instance               = FlashSPI;                       /* SPI1 */
	FlashSpiHandle.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;  /* prescaler :256 */
	FlashSpiHandle.Init.Direction         = SPI_DIRECTION_2LINES;       /* full duplex */
	FlashSpiHandle.Init.CLKPolarity       = SPI_POLARITY_HIGH;           /* SPI Clock Polarity: low */
	FlashSpiHandle.Init.CLKPhase          = SPI_PHASE_2EDGE ;           /* Data sampling starts at the first clock edge */
	FlashSpiHandle.Init.DataSize          = SPI_DATASIZE_8BIT;          /* SPI Data Size is 8 bit */
	FlashSpiHandle.Init.FirstBit          = SPI_FIRSTBIT_MSB;           /* SPI MSB Transmission */
	FlashSpiHandle.Init.NSS               = SPI_NSS_SOFT;         /* NSS Software Mode */
	FlashSpiHandle.Init.Mode = SPI_MODE_MASTER;                          /* Configure as slave */
	FlashSpiHandle.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;    /* The CRC check is disabled */
	/* Spi1Handle.Init.CRCPolynomial = 1; */                              /* CRC polynomial value */
	if (HAL_SPI_DeInit(&FlashSpiHandle) != HAL_OK)                      /*  De-Initialize the SPI */
	{

	}

	/* Initialize SPI peripheral */
	if (HAL_SPI_Init(&FlashSpiHandle) != HAL_OK)
	{
		APP_ErrorHandler();
		return ;
	}
	//======================================================================//
	__HAL_RCC_DMA_CLK_ENABLE();
	
	HdmaCh2.Instance 					= DMA1_Channel2;					// DMA_CH2
	HdmaCh2.Init.Direction  			= DMA_MEMORY_TO_PERIPH;				// 内存往外设方向
	HdmaCh2.Init.PeriphInc  			= DMA_PINC_DISABLE;					// 外设增量模式 关闭
	HdmaCh2.Init.MemInc     			= DMA_MINC_DISABLE;					// 内存增量模式 开启
	HdmaCh2.Init.PeriphDataAlignment 	= DMA_PDATAALIGN_BYTE;				// 外设数据格式: BYTE
	HdmaCh2.Init.MemDataAlignment    	= DMA_MDATAALIGN_BYTE;				// 内存数据格式: BYTE
	HdmaCh2.Init.Mode                	= DMA_NORMAL;						// 禁止循环模式
	HdmaCh2.Init.Priority            	= DMA_PRIORITY_MEDIUM;				// 优先级: 中
	HAL_DMA_Init(&HdmaCh2);
	__HAL_LINKDMA(&FlashSpiHandle, hdmatx, HdmaCh2);							// DMA_CH2 关联 SPI1
	if(SPI_FLASHID == SPI1){
	HAL_DMA_ChannelMap(&HdmaCh2, DMA_CHANNEL_MAP_SPI1_TX); 					// SPI1_TX DMA_CH2
	}else{
	HAL_DMA_ChannelMap(&HdmaCh2, DMA_CHANNEL_MAP_SPI2_TX); 					// SPI1_TX DMA_CH2
	}
	//======================================================================//
	HdmaCh3.Instance 					= DMA1_Channel3;					// DMA CH3
	HdmaCh3.Init.Direction  			= DMA_PERIPH_TO_MEMORY;				// 内存往外设方向
	HdmaCh3.Init.PeriphInc  			= DMA_PINC_DISABLE;					// 外设增量模式 关闭
	HdmaCh3.Init.MemInc     			= DMA_MINC_ENABLE;					// 内存增量模式 开启
	HdmaCh3.Init.PeriphDataAlignment 	= DMA_PDATAALIGN_BYTE;				// 外设数据格式: BYTE
	HdmaCh3.Init.MemDataAlignment    	= DMA_MDATAALIGN_BYTE;				// 内存数据格式: BYTE
	HdmaCh3.Init.Mode                	= DMA_NORMAL;						// 禁止循环模式
	HdmaCh3.Init.Priority            	= DMA_PRIORITY_HIGH;				// 优先级: 高
	HAL_DMA_Init(&HdmaCh3);
	__HAL_LINKDMA(&FlashSpiHandle, hdmarx, HdmaCh3);							// DMA_CH3 关联 SPI1
	if(SPI_FLASHID == SPI1){	
	HAL_DMA_ChannelMap(&HdmaCh3, DMA_CHANNEL_MAP_SPI1_RX); 					// SPI1_RX DMA_CH3
	}else{
	HAL_DMA_ChannelMap(&HdmaCh3, DMA_CHANNEL_MAP_SPI2_RX); 					// SPI1_RX DMA_CH3
	}
	//======================================================================//

	HAL_NVIC_SetPriority(DMA1_Channel2_3_IRQn, 1, 0);
	HAL_NVIC_EnableIRQ(DMA1_Channel2_3_IRQn);


	__HAL_SPI_ENABLE(&FlashSpiHandle);

	#if ADDR4_MODE	
	
	enter4addrmode();
	
	#endif
}

uint8_t __readwritebyte(uint8_t data){
	
	while((SPI_FLASH->SR & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	 *((__IO uint8_t*)&SPI_FLASH->DR) = data;

	while((SPI_FLASH->SR & SPI_FLAG_RXNE) != SPI_FLAG_RXNE);
	return  *((__IO uint8_t*)&SPI_FLASH->DR);
}

	
uint32_t readDeviceId(void)
{
    FLASH_CS_LOW();

    *((__IO uint8_t*)&SPI_FLASH->DR) = CMD_RDID;
    while((SPI_FLASH->SR & SPI_FLAG_TXE) != SPI_FLAG_TXE);
    while((SPI_FLASH->SR & SPI_FLAG_RXNE) != SPI_FLAG_RXNE);
    uint8_t data0 =  *((__IO uint8_t*)&SPI_FLASH->DR);
     *((__IO uint8_t*)&SPI_FLASH->DR) = 0;
	
    while((SPI_FLASH->SR & SPI_FLAG_TXE) != SPI_FLAG_TXE);
    while((SPI_FLASH->SR & SPI_FLAG_RXNE) != SPI_FLAG_RXNE);
    uint8_t data1 =  *((__IO uint8_t*)&SPI_FLASH->DR);
	
     *((__IO uint8_t*)&SPI_FLASH->DR) = 0;
    while((SPI_FLASH->SR & SPI_FLAG_TXE) != SPI_FLAG_TXE);
    while((SPI_FLASH->SR & SPI_FLAG_RXNE) != SPI_FLAG_RXNE);
    uint8_t data2 =  *((__IO uint8_t*)&SPI_FLASH->DR);
	
     *((__IO uint8_t*)&SPI_FLASH->DR) = 0;
    while((SPI_FLASH->SR & SPI_FLAG_TXE) != SPI_FLAG_TXE);
    while((SPI_FLASH->SR & SPI_FLAG_RXNE) != SPI_FLAG_RXNE);
    uint8_t data3 =  *((__IO uint8_t*)&SPI_FLASH->DR);
		
    FLASH_CS_HIGH();
    return data1<<16 | data2<<8 | data3;
}

static uint32_t readStatusRegister()
{
    FLASH_CS_LOW();
    *((__IO uint8_t*)&SPI_FLASH->DR) = CMD_RDSR; //0x05, 0x00
    while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
    *((__IO uint8_t*)&SPI_FLASH->DR) = 0;

    /* Wait until the bus is ready before releasing Chip select */
    while(((SPI_FLASH->SR) & SPI_FLAG_BSY) != RESET) { }
    FLASH_CS_HIGH();

    //combine bytes
    uint8_t data0 = *((__IO uint8_t*)&SPI_FLASH->DR);
    uint8_t data1 = *((__IO uint8_t*)&SPI_FLASH->DR);

		
    return data1;
}

static void sendWriteEnable()
{
     FLASH_CS_LOW();
    *((__IO uint8_t*)&SPI_FLASH->DR) = CMD_WREN; //0x06

    while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
    /* Wait until the bus is ready before releasing Chip select */
    while(((SPI_FLASH->SR) & SPI_FLAG_BSY) != RESET) { }
		
    FLASH_CS_HIGH();

    //read dummy byte
    uint8_t data0 = *((__IO uint8_t*)&SPI_FLASH->DR);

}

static void enter4addrmode()
{
     FLASH_CS_LOW();
    *((__IO uint8_t*)&SPI_FLASH->DR) = 0XB7; 

    while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
    /* Wait until the bus is ready before releasing Chip select */
    while(((SPI_FLASH->SR) & SPI_FLAG_BSY) != RESET) { }
		
    FLASH_CS_HIGH();

    //read dummy byte
    uint8_t data0 = *((__IO uint8_t*)&SPI_FLASH->DR);

}


static void sendSectorErase(uint32_t address24)
{
    FLASH_CS_LOW();
	
    __readwritebyte(0xD8);

    //clock out address
		__readwritebyte(address24 >> 16);
		__readwritebyte(address24 >> 8);
		__readwritebyte(address24&0xff);
    FLASH_CS_HIGH();

}
static void sendSector4KErase(uint32_t address24)
{
    FLASH_CS_LOW();
	
    __readwritebyte(0x20);

    //clock out address
		__readwritebyte(address24 >> 16);
		__readwritebyte(address24 >> 8);
		__readwritebyte(address24&0xff);
    FLASH_CS_HIGH();

}

static void cmd_Erase()
{
	 FLASH_CS_LOW();
	__readwritebyte(W25X_ChipErase);
	//SPI_FLASH->DR;

    FLASH_CS_HIGH();
}
static void sendPageProgram(uint32_t address24, const uint8_t* data, uint32_t length)
{
    FLASH_CS_LOW();
    *((__IO uint8_t*)&SPI_FLASH->DR) = CMD_PP;

    //clock out address
    while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
    *((__IO uint8_t*)&SPI_FLASH->DR) = (address24 >> 16) & 0xFF;

    while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
    *((__IO uint8_t*)&SPI_FLASH->DR) = (address24 >> 8) & 0xFF;

    while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
    *((__IO uint8_t*)&SPI_FLASH->DR) = address24 & 0xFF;

    //now write data bytes
    while(length > 0)
    {
        while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
        *((__IO uint8_t*)&SPI_FLASH->DR) = *data;
        data++;
        length--;
    }

    /* Wait until the bus is ready before releasing Chip select */
    while(((SPI_FLASH->SR) & SPI_FLAG_BSY) != RESET) { }

    FLASH_CS_HIGH();

    //read dummy bytes
    while(((SPI_FLASH->SR) & SPI_FLAG_RXNE) == SPI_FLAG_RXNE)
    {
        *((__IO uint8_t*)&SPI_FLASH->DR);
    }
}
static uint8_t dummy;
const uint32_t addr128MB = 0x1000000;  //16MB

void readData(uint32_t address24, uint8_t* buffer, uint32_t length)
{
	FLASH_CS_LOW();
	
	#if ADDR4_MODE
	
	*((__IO uint8_t*)&SPI_FLASH->DR) = 0x13;//CMD_READ;

	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
			dummy =	*((__IO uint8_t*)&SPI_FLASH->DR);

	//clock out address
	*((__IO uint8_t*)&SPI_FLASH->DR) = (address24 >> 24) & 0xFF;

	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	*((__IO uint8_t*)&SPI_FLASH->DR) = (address24 >> 16) & 0xFF;

	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	*((__IO uint8_t*)&SPI_FLASH->DR) = (address24 >> 8) & 0xFF;

	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	*((__IO uint8_t*)&SPI_FLASH->DR) = address24 & 0xFF;

	#else 

	*((__IO uint8_t*)&SPI_FLASH->DR) = CMD_READ;

	//clock out address
	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	*((__IO uint8_t*)&SPI_FLASH->DR) = (address24 >> 16) & 0xFF;

	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	*((__IO uint8_t*)&SPI_FLASH->DR) = (address24 >> 8) & 0xFF;

	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	*((__IO uint8_t*)&SPI_FLASH->DR) = address24 & 0xFF;

	#endif
	
    switch (length)
    {
        default:
            while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
						dummy =	*((__IO uint8_t*)&SPI_FLASH->DR);
            *((__IO uint8_t*)&SPI_FLASH->DR) = 0 ;
        case 3:
            while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
            dummy =	*((__IO uint8_t*)&SPI_FLASH->DR);
            *((__IO uint8_t*)&SPI_FLASH->DR) = 0;
        case 2:
            while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
						dummy =	*((__IO uint8_t*)&SPI_FLASH->DR);
            *((__IO uint8_t*)&SPI_FLASH->DR) = 0;
        case 1:
            while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
            dummy =	*((__IO uint8_t*)&SPI_FLASH->DR);
            *((__IO uint8_t*)&SPI_FLASH->DR) = 0;
        case 0:
            break;
    }
    switch (length)
    {
        case 1:
        dummy =	*((__IO uint8_t*)&SPI_FLASH->DR);
        case 2:
        dummy =	*((__IO uint8_t*)&SPI_FLASH->DR);
        case 3:
        dummy =	*((__IO uint8_t*)&SPI_FLASH->DR);
        default:
            break;
    }

    uint8_t* const buf_end = buffer + length - 4;
    while ((buf_end - buffer) > 3)
    {
        while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
        *buffer++ = *((__IO uint8_t*)&SPI_FLASH->DR);
		*((__IO uint8_t*)&SPI_FLASH->DR) = 0;
		while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
					*buffer++ = *((__IO uint8_t*)&SPI_FLASH->DR);
		*((__IO uint8_t*)&SPI_FLASH->DR) = 0;
		while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
					*buffer++ = *((__IO uint8_t*)&SPI_FLASH->DR);
		*((__IO uint8_t*)&SPI_FLASH->DR) = 0;
		while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
					*buffer++ = *((__IO uint8_t*)&SPI_FLASH->DR);
		*((__IO uint8_t*)&SPI_FLASH->DR) = 0;
    }

    while (buffer < buf_end)
    {
        while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
        *buffer++ = *((__IO uint8_t*)&SPI_FLASH->DR);
	*((__IO uint8_t*)&SPI_FLASH->DR) = 0;
    }

    /* Wait until the bus is ready before releasing Chip select */
    while(((SPI_FLASH->SR) & SPI_FLAG_BSY) != RESET) { }

    FLASH_CS_HIGH();
    const int rest = length < 4 ? length : 4;
    for (int i = 0; i<rest; i++)
    {
        *buffer++ = *((__IO uint8_t*)&SPI_FLASH->DR);
    }
	isReceivingData = 0;
}
static uint8_t dumydata=0xff;
void readDataDMA(uint32_t address24, uint8_t* buffer, uint32_t length)
{
	
     // Pull Flash CS pin low
   isReceivingData = 1;
    FLASH_CS_LOW();

	#if ADDR4_MODE

	*((__IO uint8_t*)&SPI_FLASH->DR) = 0x13;//CMD_READ;

	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
			dummy =	*((__IO uint8_t*)&SPI_FLASH->DR);

	//clock out address
	*((__IO uint8_t*)&SPI_FLASH->DR) = (address24 >> 24) & 0xFF;

	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	*((__IO uint8_t*)&SPI_FLASH->DR) = (address24 >> 16) & 0xFF;

	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	*((__IO uint8_t*)&SPI_FLASH->DR) = (address24 >> 8) & 0xFF;

	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	*((__IO uint8_t*)&SPI_FLASH->DR) = address24 & 0xFF;

	#else

	*((__IO uint8_t*)&SPI_FLASH->DR) = CMD_READ;

	//clock out address
	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	*((__IO uint8_t*)&SPI_FLASH->DR) = (address24 >> 16) & 0xFF;

	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	*((__IO uint8_t*)&SPI_FLASH->DR) = (address24 >> 8) & 0xFF;

	while(((SPI_FLASH->SR) & SPI_FLAG_TXE) != SPI_FLAG_TXE);
	*((__IO uint8_t*)&SPI_FLASH->DR) = address24 & 0xFF;

	#endif

    /* Wait until the bus is ready before reading 4 dummy bytes */
    while((SPI_FLASH->SR & SPI_FLAG_BSY) != RESET) { }
   dummy =  *((__IO uint8_t*)&SPI_FLASH->DR);
   dummy = 	*((__IO uint8_t*)&SPI_FLASH->DR);
   dummy =  *((__IO uint8_t*)&SPI_FLASH->DR);
   dummy =  *((__IO uint8_t*)&SPI_FLASH->DR);
		
		
    /* Reset the threshold bit */
    //CLEAR_BIT(Spi1Handle.Instance->CR2, SPI_CR2_TXDMAEN | SPI_CR2_RXDMAEN);

	HdmaCh2.DmaBaseAddress->IFCR = (DMA_ISR_GIF1 <<HdmaCh2.ChannelIndex);
	HdmaCh3.DmaBaseAddress->IFCR = (DMA_ISR_GIF1 <<HdmaCh3.ChannelIndex);
    /* Set RX Fifo threshold according the reception data length: 8bit */
    SET_BIT(SPI_FLASH->CR2, SPI_CR2_CLRTXFIFO);

		
    __HAL_SPI_DISABLE(&FlashSpiHandle);

    /******** TX ****************/
    /* Disable the peripheral */
    __HAL_DMA_DISABLE(&HdmaCh2);

    /* Clear all flags */
    __HAL_DMA_CLEAR_FLAG(&HdmaCh2, (DMA_ISR_GIF1 << (HdmaCh2.ChannelIndex)));

    /* Configure DMA Channel data length */
    HdmaCh2.Instance->CNDTR = length;

    /* Configure DMA Channel destination address */
    HdmaCh2.Instance->CPAR = (uint32_t)&(SPI_FLASH->DR);

    /* Configure DMA Channel source address */
    HdmaCh2.Instance->CMAR = (uint32_t)&dumydata;

    /* Enable the Peripheral */
    __HAL_DMA_ENABLE(&HdmaCh2);

    /* Enable Tx DMA Request */
    SET_BIT(FlashSpiHandle.Instance->CR2, SPI_CR2_TXDMAEN);
		
 /******** RX ****************/
    /* Disable the peripheral */
    __HAL_DMA_DISABLE(&HdmaCh3);

	
    /* Clear all flags */
    __HAL_DMA_CLEAR_FLAG(&HdmaCh3, (DMA_ISR_GIF1 << (HdmaCh3.ChannelIndex )));

    /* Configure DMA Channel data length */
    HdmaCh3.Instance->CNDTR = length;

    /* Configure DMA Channel destination address */
    HdmaCh3.Instance->CPAR = (uint32_t)&(SPI_FLASH->DR);

    /* Configure DMA Channel source address */
    HdmaCh3.Instance->CMAR = (uint32_t)buffer;

      __HAL_DMA_DISABLE_IT(&HdmaCh3, DMA_IT_HT | DMA_IT_TE);
      __HAL_DMA_ENABLE_IT(&HdmaCh3, (DMA_IT_TC));

    /* Enable the Peripheral */
    __HAL_DMA_ENABLE(&HdmaCh3);

    /* Enable Rx DMA Request */
    SET_BIT(FlashSpiHandle.Instance->CR2, SPI_CR2_RXDMAEN);

		

    /* Enable SPI peripheral */
    __HAL_SPI_ENABLE(&FlashSpiHandle);
	//	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,1);
	
	
}

void DataReader_DMACallback()
{
	//	printf("==>dma  end:%x \n",DMA1->ISR);
	//	
	//	return ;
	/* Transfer Complete Interrupt management ***********************************/
	//  if ((0U != (DMA1->ISR & (DMA_FLAG_GL2)))/* && (0U != (HdmaCh3.Instance->CCR & DMA_IT_TC))*/)
	// {

	uint32_t flag_it = DMA1->ISR;
	uint32_t source_it = HdmaCh3.Instance->CCR;

	//			HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,0);
	/* Half Transfer Complete Interrupt management ******************************/
	if ((0U != (DMA1->ISR & (DMA_FLAG_TC1 << (HdmaCh3.ChannelIndex)))) && (0U != (HdmaCh3.Instance->CCR & DMA_IT_TC)))
	{
		FLASH_CS_HIGH();
		/* Disable the transfer complete and error interrupt */
		__HAL_DMA_DISABLE_IT(&HdmaCh3, DMA_IT_TE | DMA_IT_TC);
		/* Clear the transfer complete flag */
		__HAL_DMA_CLEAR_FLAG(&HdmaCh3, __HAL_DMA_GET_TC_FLAG_INDEX(&HdmaCh3));
		CLEAR_BIT(FlashSpiHandle.Instance->CR2, SPI_CR2_RXDMAEN);
		CLEAR_BIT(FlashSpiHandle.Instance->CR2, SPI_CR2_TXDMAEN);


		// Wait until the bus is not busy before changing configuration
		// SPI is busy in communication or Tx buffer is not empty
		//while(((SPI_FLASH->SR) & SPI_FLAG_BSY) != RESET) { }
		//Spi1Handle.State = HAL_SPI_STATE_READY;
		//FLASH_CS_GPIO_Port->BSRR = FLASH_CS_Pin;
		isReceivingData = 0;
	} 
	else if (( RESET != (flag_it & (DMA_FLAG_TE1 << HdmaCh3.ChannelIndex))) && (RESET != (source_it & DMA_IT_TE)))
	{
		/* When a DMA transfer error occurs */
		/* A hardware clear of its EN bits is performed */
		/* Disable ALL DMA IT */
		__HAL_DMA_DISABLE_IT(&HdmaCh3, (DMA_IT_TC | DMA_IT_HT | DMA_IT_TE));

		/* Clear all flags */
		HdmaCh3.DmaBaseAddress->IFCR = (DMA_ISR_GIF1 <<HdmaCh3.ChannelIndex);

	}
	//	DMA1->IFCR = 0xff0; //clear dma2,1

}

volatile uint32_t statusReg = 0;

void SerialFlash_ChipErase(){
	uint32_t address = 0x000000;
	sendWriteEnable();
	cmd_Erase();
	uint32_t status;
	do
	{
		status = readStatusRegister();
	} while (status & STATUS_WIP);
}
void SerialFlash_EraseSize(uint32_t startaddr,uint32_t size){
	uint32_t address = startaddr;
	uint32_t sizeOfBitmaps = address+size;
	
	uint8_t flash_id = (uint8_t)fy_flash_readid();
	uint32_t maxsize =  0x1F8000;
	switch(flash_id) {
		case 0x16: //25q16 //32M
			maxsize = 0x3FF000;
			break;
		case 0x15: //25q16 //2M
			maxsize = 0x1FF000;
			break;
		case 0x14: //25q80 //2M
			maxsize = 0xFF000;
			break;
	}
	
	do
	{
		if(address < maxsize){
			sendWriteEnable();
			sendSectorErase(address);

			//wait until WIP is cleared
			uint32_t status;
			do
			{
				status = readStatusRegister();
			} while (status & STATUS_WIP);

			address += 0x8000; // 64K earser
		}else{
			sendWriteEnable();
			sendSector4KErase(address);

			//wait until WIP is cleared
			uint32_t status;
			do
			{
				status = readStatusRegister();
			} while (status & STATUS_WIP);

			address += 0x1000; //4K Earser
		}
	} while (address < sizeOfBitmaps);
}
void SerialFlash_ProgramInfo(uint32_t addr,uint8_t* data,uint32_t size){
	sendWriteEnable();
	sendPageProgram(addr, data, size);
	//wait until WIP is cleared
	uint32_t status;
	do
	{
		status = readStatusRegister();
	} while (status & STATUS_WIP);
}


uint32_t SerialFlash_IsReceivingData(void)
{
  return isReceivingData;
}

void SerialFlash_WaitForReceiveDone(void)
{
   while (isReceivingData)
   {
		if(READ_BIT(DMA1_Channel2->CNDTR,DMA_CNDTR_NDT)==0 && (READ_BIT(DMA1_Channel3->CNDTR,DMA_CNDTR_NDT)==0))
		{
			FLASH_CS_HIGH();
			/* Disable the transfer complete and error interrupt */
			__HAL_DMA_DISABLE_IT(&HdmaCh3, DMA_IT_TE | DMA_IT_TC);
			/* Clear the transfer complete flag */
			__HAL_DMA_CLEAR_FLAG(&HdmaCh3, __HAL_DMA_GET_TC_FLAG_INDEX(&HdmaCh3));
			CLEAR_BIT(FlashSpiHandle.Instance->CR2, SPI_CR2_RXDMAEN);
			CLEAR_BIT(FlashSpiHandle.Instance->CR2, SPI_CR2_TXDMAEN);
			isReceivingData = 0;
			break;	   
		}
   }
}

void fly_flash_init(void){

	P25QXX_SPI_DMA_Init();
}
uint32_t fy_flash_readid(void)
{
	return readDeviceId();
}
void fy_flash_read(uint32_t address24, uint8_t* buffer, uint32_t length)
{
	if(length <= 0){
		return;
	}
	readData(address24,buffer,length);
}

void fy_flash_readdma(uint32_t address24, uint8_t* buffer, uint32_t length)
{

	if(length <= 0){
		return;
	}
readDataDMA(address24,buffer,length);
}

void fy_flash_erase(){
	SerialFlash_ChipErase();

}
void fy_flash_erase_block(uint32_t start,uint32_t sizeOfBitmaps){
	SerialFlash_EraseSize(start,sizeOfBitmaps);
}
void fy_flash_page_write(uint32_t addr,uint8_t* data,uint32_t size){
	SerialFlash_ProgramInfo(addr,data,size);
}

uint32_t fy_flash_isreceiveing(void)
{
	return SerialFlash_IsReceivingData();
}

void fy_flash_waitreceive_done(void)
{
	SerialFlash_WaitForReceiveDone();
}

void fy_flash_dmainit(void)
{
  
}

const flythings_flash	m_flash ={
  .flash_init = fly_flash_init,
  .flash_deinit = fy_flash_dmainit,
  .flash_readdata = fy_flash_read,
  .flash_readdata_dma = fy_flash_readdma,
  .flash_wait_dma_end = fy_flash_waitreceive_done, 
  .flash_isreading = fy_flash_isreceiveing
};
