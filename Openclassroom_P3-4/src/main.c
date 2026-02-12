#include <stdio.h>
#include <stdlib.h>
#include "diag/trace.h"
#include "stm32f103xb.h"


int main(void)
{

	// Configuration RCC
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

	// Configuration TIM2

	/*
	 *
	 * (ARR+1)*(PSC+1) = f_TIM2(Hz) * t_overflow(s)
	 *
	 *     (ARR+1) ×(PSC+1) = 8 000 000 × 1
	 * =>  (7999+1)×(999+1) = 8 000 000
	 * */

	TIM2->ARR = 7999;
	TIM2->PSC = 999;

	//-- Activation TIM2
	TIM2->CR1 |= TIM_CR1_CEN;

	// Configuration LED on PA5

	GPIOA->CRL &= ~(0xF << 20); // PA5, les 4bits à 0
	GPIOA->CRL |= (0x1 << 20); // PA5 output push-pull


	// Infinite loop
	while (1)
    {
		if(TIM2->SR & TIM_SR_UIF) {
			TIM2->SR &= ~(TIM_SR_UIF);
			GPIOA->ODR ^= (1 << 5);
		}
    }
}
