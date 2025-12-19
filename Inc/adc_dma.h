#ifndef __ADC_DMA_H__
#define __ADC_DMA_H__

#include <stdint.h>
#include <stm32f411xe.h>

#define NUMBER_OF_SAMPLES 10
#define NUMBER_OF_CHANNELS 2

#define DMA2_Stream0_TCIFO 	(1U << 5)
#define DMA2_Stream0_CTCIFO (1U << 5);

void adc_dma_init (void);
void adc_tim_dma_init (void);

#endif
