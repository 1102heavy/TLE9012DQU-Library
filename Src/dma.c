#include "dma.h"

#define DMA2EN			(1U << 22)	// DMA clock access
#define DMA_SCR_EN 		(1U << 0)	// Stream enable
#define DMA_SCR_MINC	(1U << 10)	// Memory address increment
#define DMA_SCR_PINC	(1U << 9)  	// Peripheral Address increment
#define DMA_SCR_TCIE	(1U << 4)  	//Transfer Complete interrupt
#define DMA_SCR_TEIE	(1U << 2)  	//Transfer Error interrupt
#define DMA_SFCR_DMDIS  (1U << 2)   // Disable direct mode when 1

void dma2_mem2mem_config(void){

	//Enable clock access to DMA module
	RCC -> AHB1ENR |= DMA2EN;

	//Disable DMA stream
	DMA2_Stream0->CR |= 0x00;

	//Wait until stream is disabled
	while (DMA2_Stream0->CR & DMA_SCR_EN) {}

	//Configure dma parameters --> go to DMA SxCR register
		//Set memsize to halfword
	DMA2_Stream0->CR |=  (1U << 13);
	DMA2_Stream0->CR &= ~(1U << 14);

		//Set peripheral data size
	DMA2_Stream0->CR |=  (1U << 11);
	DMA2_Stream0->CR &= ~(1U << 12);

		//Enable Memory Increment
	DMA2_Stream0->CR |= DMA_SCR_MINC;

		//Enable Peripheral addrss increment
	DMA2_Stream0->CR |= DMA_SCR_PINC;

		//Select transfer direction (mem to mem)
	DMA2_Stream0->CR |=  (1U << 7);
	DMA2_Stream0->CR &= ~(1U << 6);

		// Enable transfer complete interrupt
	DMA2_Stream0->CR |= DMA_SCR_TCIE;

		//Enable transfer error interrupt
	DMA2_Stream0->CR |= DMA_SCR_TEIE;

	//Disable direct mode --> Go to DMA fifo control register to disable direct mode --> DMA_SxFCR
	DMA2_Stream0->FCR |= (DMA_SFCR_DMDIS);

	//Set DMA FIFO threshold
	DMA2_Stream0->FCR |= (1U << 1);
	DMA2_Stream0->FCR |= (1U << 0);

	//Enable DMA interrupt in NVIC
	NVIC_EnableIRQ(DMA2_Stream0_IRQn);
}

void dma2_transfer_start(uint32_t src_buff, uint32_t dest_buff, uint32_t len){

	//Set the peripheral address
	DMA2_Stream0->PAR = src_buff;

	//Set memory address
	DMA2_Stream0 -> M0AR = dest_buff;

	//Set transfer length
	DMA2_Stream0 -> NDTR = len;

	//Enable DMA stream
	DMA2_Stream0 -> CR |= DMA_SCR_EN;
}


