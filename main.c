*
 * uart.c
 *
 *  Created on: 23 Nov 2025
 *      Author: rafid
 */

#include "uart.h"


#define GPI0A_EN	 (1U<<0)
#define	USARTEN		(1U<<17)
#define SYS_FRQ		16000000
#define APB1_CLK	SYS_FRQ
#define UART_BaudRate 1152000
#define CR1_TE		(1U<<3)
#define CR1_RE		(1U<<2)
#define UART_EN		(1U<<13)
#define SR_TXE		(1U<<17)
#define SR_RXNE		(1U<<7)


static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphCLK, uint32_t BaudRate);
static uint16_t compute_uart_div(uint32_t PeriphCLK,uint32_t Baudrate);
void uart2_write(int ch);


int__io_putchar(int ch){
	uart2_write(ch);
	return ch;
}


void uart2_write(int ch){
	/*TX DATA REGISTER IS EMPTY*/
	while((!USART2->SR & SR_TXE)){}
	/*WRITE DATA*/
	USART2->DR = (ch & 0xFF);
}

void uart2_txrx_init(void){

	/******Configure uart gpio pin******/
	/*Enable clock access to gpioa*/
	RCC->AHB1ENR |= GPIOA_EN;
	/*Set PA2 mode to alternate function*/
	GPIOA->MODER &= ~(1U<<4);
	GPIOA->MODER |=  (1U<<5);
	/*Set PA2 alternate function to AF07*/
	GPIOA->AFR[0] |= (1U<<8);
	GPIOA->AFR[0] |= (1U<<9);
	GPIOA->AFR[0] |= (1U<<10);
	GPIOA->AFR[0] &=~(1U<<11);

	/*Set PA3 mode to alternate function*/
	GPIOA->MODER &= ~(1U<<6);
	GPIOA->MODER |=  (1U<<7);
	/*Set PA3 alternate function to AF07 RX*/
	GPIOA->AFR[0] |= (1U<<12);
	GPIOA->AFR[0] |= (1U<<13);
	GPIOA->AFR[0] |= (1U<<14);
	GPIOA->AFR[0] &=~(1U<<15);


	/*****Configure uart module********/
	/*Enable clock access to uart2*/
	RCC->APB1ENR |= USARTEN;
	/*Configure baudrate*/
	uart_set_baudrate(USART2,APB1_CLK,UART_BaudRate);
	/*Configure the transfer direction*/
	USART2->CR1 = CR1_TE |  CR1_RE ;
	/*Enable uart module*/
	USART2->CR1 |= UART_EN;

}

char uart_rx(void){
	/*RX DATA REGISTER IS NOT EMPTY*/
	while((!USART2->SR & SR_RXNE)){}
	/*READ DATA*/
	return USART2->DR;
}



void uart2_tx_init(void){

	/******Configure uart gpio pin******/
	/*Enable clock access to gpioa*/
	RCC->AHB1ENR |= GPIOA_EN;
	/*Set PA2 mode to alternate function*/
	GPIOA->MODER &= ~(1U<<4);
	GPIOA->MODER |=  (1U<<5);
	/*Set PA2 alternate function to AF07*/
	GPIOA->AFR[0] |= (1U<<8);
	GPIOA->AFR[0] |= (1U<<9);
	GPIOA->AFR[0] |= (1U<<10);
	GPIOA->AFR[0] &=~(1U<<11);

	/*****Configure uart module********/
	/*Enable clock access to uart2*/
	RCC->APB1ENR |= USARTEN;
	/*Configure baudrate*/
	uart_set_baudrate(USART2,APB1_CLK,UART_BaudRate);
	/*Configure the transfer direction*/
	USART2->CR1 = CR1_TE;
	/*Enable uart module*/
	USART2->CR1 |= UART_EN;

}

static void uart_set_baudrate(USART_TypeDef *USARTx, uint32_t PeriphCLK, uint32_t BaudRate){
	USARTx ->BRR = compute_uart_div(PeriphCLK,BaudRate);
}

static uint16_t compute_uart_div(uint32_t PeriphCLK,uint32_t Baudrate){
	return((PeriphCLK+(Baudrate/2U))/Baudrate);
}
