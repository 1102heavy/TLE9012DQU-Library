#include "adc_dma.h"

#define GPIOAEN				(1U << 0)
#define ADC1EN				(1U << 8) //Clock access
#define ADC_SCAN_MODE		(1U << 8)
#define ADC_CONT			(1U << 1) //Continuous Conversion mode
#define ADC_DMA_EN			(1U << 8)
#define ADC_DMA_DDS			(1U << 9)
#define ADC_ADON			(1U << 0)
#define ADC_SWSTART			(1U << 30)

#define DMA2EN				(1U << 22)
#define DMA2_SCEN			(1U << 0)
#define DMA2_CIRC			(1U << 8)
#define DMA2_MINC			(1U << 10)
#define DMA2_Stream0_TCIE 	(1U << 4)

#define TIM2EN				(1U << 0)
#define TIM2CR1CEN			(1U << 0)



uint16_t adc_raw_data[NUMBER_OF_SAMPLES];


void adc_tim_dma_init (void)
{
	/************Configure GPIO pins for ADC*************/

	//Enable Clock access to GPIO pins
	RCC -> AHB1ENR |= GPIOAEN;

	//Set PA0  to analog mode
	GPIOA -> MODER |= (1U << 0);
	GPIOA -> MODER |= (1U << 1);

	/************ADC configuration*************/

	//Enable clock access to ADC module
	RCC -> APB2ENR |= ADC1EN;


	//Select to use DMA
	ADC1 -> CR2 |= ADC_DMA_EN | ADC_DMA_DDS;

	// Select External Trigger on rising eddge
	ADC1 -> CR2 |=  (1U << 28);
	ADC1 -> CR2 &= ~(1U << 29);

	// Select the external event to start conversion
	ADC1 -> CR2 &= ~(1U << 27);
	ADC1 -> CR2 |=  (1U << 26);
	ADC1 -> CR2 |=  (1U << 25);
	ADC1 -> CR2 &= ~(1U << 24);

	/************DMA configuration*************/

	//Enable clock access to DMA module
	RCC -> AHB1ENR |= DMA2EN;

	//Disable DMA stream
	DMA2_Stream0 -> CR = 0;

	//Wait till DMA is disabled
	while (DMA2_Stream0 -> CR & DMA2_SCEN)
	{

	}

	// Enable circular mode
	DMA2_Stream0 -> CR |= DMA2_CIRC;

	//Set mem transfer size
	DMA2_Stream0 -> CR |=  (1U << 13);
	DMA2_Stream0 -> CR &= ~(1U << 14);

	//Set Periph Transfer Size
	DMA2_Stream0 -> CR |=  (1U << 11);
	DMA2_Stream0 -> CR &= ~(1U << 12);

	//Enable mem increment
	DMA2_Stream0 -> CR |= DMA2_MINC;

	// Set periph address
	DMA2_Stream0 -> PAR = (uint32_t)(&ADC1->DR);

	//Set mem address
	DMA2_Stream0 -> M0AR = (uint32_t)(&adc_raw_data);

	// Set number of transfer
	DMA2_Stream0 -> NDTR = NUMBER_OF_SAMPLES;

	//Enable DMA 2 Stream 0 Transfer complete Interrupt
	DMA2_Stream0 -> CR |= DMA2_Stream0_TCIE;


	/************Timer Configuration*************/

	// Give Clock access to timer
	RCC -> APB1ENR |= TIM2EN;

	//Set timer Prescaler Value
	TIM2 -> PSC = (16000 - 1); // Setting the prescaler to achieve 1 KHZ clock

	//Set the ARR value
	TIM2 -> ARR = (10 - 1); // Setting the ARR to achive 100Hz clock

	// Configure the master mode bit selection
	TIM2 -> CR2 &= ~(1U << 4);
	TIM2 -> CR2 |=  (1U << 5);
	TIM2 -> CR2 &= ~(1U << 6);

	/************Enable modules*************/

	//Switch on ADC
	ADC1 -> CR2 |= ADC_ADON;


	// Enable DMA stream
	DMA2_Stream0 -> CR |= DMA2_SCEN;

	//Enable timer module
	TIM2 -> CR1 |= TIM2CR1CEN;

	//Enable DMA Interrupt in NVIC
	NVIC_EnableIRQ(DMA2_Stream0_IRQn);

}

void adc_dma_init (void)
{
	/************Configure GPIO pins for ADC*************/

	//Enable Clock access to GPIO pins
	RCC -> AHB1ENR |= GPIOAEN;

	//Set PA0 and PA1 mode to analog mode
	GPIOA -> MODER |= (1U << 0);
	GPIOA -> MODER |= (1U << 1);
	GPIOA -> MODER |= (1U << 2);
	GPIOA -> MODER |= (1U << 3);

	/************ADC configuration*************/

	//Enable clock access to ADC module
	RCC -> APB2ENR |= ADC1EN;

	//Set sequence length (How many conversions)
	ADC1 -> SQR1 |=  (1U << 20);
	ADC1 -> SQR1 &= ~(1U << 21);
	ADC1 -> SQR1 &= ~(1U << 22);
	ADC1 -> SQR1 &= ~(1U << 23);

	//Set Seqeunce
	ADC1 -> SQR3 &= ~(1U << 0);
	ADC1 -> SQR3 |=  (1U << 5);

	//Enable scan mode
	ADC1 -> CR1 |= ADC_SCAN_MODE;

	//Select to use DMA
	ADC1 -> CR2 |= ADC_CONT | ADC_DMA_EN | ADC_DMA_DDS;

	/************DMA configuration*************/

	//Enable clock access to DMA module
	RCC -> AHB1ENR |= DMA2EN;

	//Disable DMA stream
	DMA2_Stream0 -> CR = 0;

	//Wait till DMA is disabled
	while (DMA2_Stream0 -> CR & DMA2_SCEN)
	{

	}

	// Enable circular mode
	DMA2_Stream0 -> CR |= DMA2_CIRC;

	//Set mem transfer size
	DMA2_Stream0 -> CR |=  (1U << 13);
	DMA2_Stream0 -> CR &= ~(1U << 14);

	//Set Periph Transfer Size
	DMA2_Stream0 -> CR |=  (1U << 11);
	DMA2_Stream0 -> CR &= ~(1U << 12);

	//Enable mem increment
	DMA2_Stream0 -> CR |= DMA2_MINC;

	// Set periph address
	DMA2_Stream0 -> PAR = (uint32_t)(&ADC1->DR);

	//Set mem address
	DMA2_Stream0 -> M0AR = (uint32_t)(&adc_raw_data);

	// Set number of transfer
	DMA2_Stream0 -> NDTR = NUMBER_OF_CHANNELS;

	// Enable DMA stream
	DMA2_Stream0 -> CR |= DMA2_SCEN;


	/************ADC configuration*************/

	//Switch on ADC
	ADC1 -> CR2 |= ADC_ADON;

	//Start ADC
	ADC1 -> CR2 |= ADC_SWSTART;

}
