#include "uart.h"

#define GPIOAEN (1U << 0)
#define PIN2    (1U << 2)
#define UART2EN (1U << 17)

#define CR1_TE	(1U << 3)
#define CR1_RE 	(1U << 2)
#define CR1_UE	(1U << 13)
#define SR_TXE	(1U << 7)

#define UART_BAUDRATE 115200
#define CLK			  16000000

static uint16_t compute_uart_bd (uint32_t periph_clk, uint32_t baudrate);
static void uart_set_baudrate (uint32_t periph_clk, uint32_t baudrate);
static void uart2_write (int ch);

int __io_putchar(int ch){

	uart2_write(ch);
	return ch;
}

void uart2_tx_init(void){

	/***************Configure GPIO A**************/

	//1. Give Clock access to GPIO A
	RCC -> AHB1ENR |= GPIOAEN;

	//2.Set the GPIOA pin 2 mode as TX for USART2 which is alternate function of 7
	GPIOA -> MODER &= ~(1U << 4);
	GPIOA -> MODER |= (1U << 5);

	//3.Set GPIOA alternate function mode for USART2
	GPIOA ->AFR[0] |=  (1U << 8);
	GPIOA ->AFR[0] |=  (1U << 9);
	GPIOA ->AFR[0] |=  (1U << 10);
	GPIOA ->AFR[0] &= ~(1U << 11);

	/***********Configure UART Module************/

	//1. Give Clock access to uart 2 module
	RCC -> APB1ENR |= UART2EN;

	//2. Set Baudrate
	uart_set_baudrate(CLK, UART_BAUDRATE);

	//3. Set Transfer Direction
	USART2 -> CR1 = CR1_TE;

	//4. Enable UART module
	USART2 -> CR1 |= CR1_UE;
}

void uart2_write (int ch){

	//make sure transmit data register is empty
	while (!(USART2->SR & SR_TXE)){}

	//Write to transmit data register
	USART2->DR = (ch & 0xFF);
}

static uint16_t compute_uart_bd (uint32_t periph_clk, uint32_t baudrate){

	return (periph_clk + (baudrate / 2U)) / baudrate;
}

static void uart_set_baudrate (uint32_t periph_clk, uint32_t baudrate){

	USART2 -> BRR = compute_uart_bd(periph_clk, baudrate);
}

