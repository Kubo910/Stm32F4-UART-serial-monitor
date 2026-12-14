	#include "serial_monitor.h"
	#include "stm32f4xx.h"
	#include <stdio.h>

	void uartInit(uint32_t baudrate) {

		SystemCoreClockUpdate();
		uint32_t prescalerAPB = (RCC->CFGR & RCC_CFGR_PPRE1) >> (RCC_CFGR_PPRE1_Pos);
		uint32_t prescalerAHB = (RCC->CFGR & RCC_CFGR_HPRE) >> (RCC_CFGR_HPRE_Pos);

		uint32_t apb1Div = (prescalerAPB & 0x4) ? 2u << (prescalerAPB & 0x3) : 1U;
		uint32_t ahbDiv = (prescalerAHB & 0x8) ? 2u << (prescalerAHB & 0x7) : 1U;

		if(ahbDiv >= 32) {
			ahbDiv <<= 1;
		}

		RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
		RCC->APB1ENR |= RCC_APB1ENR_USART2EN;



		GPIOA->MODER &= ~GPIO_MODER_MODE2;
		GPIOA->MODER |= GPIO_MODER_MODE2_1;
		GPIOA->AFR[0] &= ~GPIO_AFRL_AFRL2;
		GPIOA->AFR[0] |= (GPIO_AFRL_AFRL2_0 | GPIO_AFRL_AFRL2_1 | GPIO_AFRL_AFRL2_2);

		USART2->CR1 &= ~(USART_CR1_UE);
		while(USART2->CR1 & USART_CR1_UE);



		USART2->BRR = (SystemCoreClock / apb1Div / ahbDiv + baudrate / 2 ) / baudrate;
		USART2->CR1 = (USART_CR1_TE | USART_CR1_UE);
	}

	int _write(int file, char* ptr, int len) {
		(void)file;
		for(int i = 0; i < len; i++) {
			while(!(USART2->SR & USART_SR_TXE));
			USART2->DR = (uint8_t)ptr[i];
		}
		return len;
	}
