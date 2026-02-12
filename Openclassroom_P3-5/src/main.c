
#include <stdio.h>
#include <stdlib.h>
#include "diag/trace.h"

#include "stm32f103xb.h"
#include "core_cm3.h"

void TIM2_IRQHandler(void)
{
	TIM2->SR &= ~(TIM_SR_UIF);
	GPIOA->ODR = GPIOA->ODR ^ (1 << 5);
}

int main(int argc, char* argv[])
{

	//Config led on PA5
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	GPIOA->CRL &= ~(0xF << 4*5); // Clean
	GPIOA->CRL |= (0x1<< 4*5); // cnf5:00 mode5:01 - output push pull

	//Config TIM2 on 1 second
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
	TIM2->ARR = 7999;
	TIM2->PSC = 999;

	// Enable Update interrupt
	TIM2->DIER |= TIM_DIER_UIE;

	NVIC->ISER[0] |= (1 << 28);
	NVIC->IP[28] |= (7 << 4);

	//Start timer TIM2
	TIM2->CR1 |= TIM_CR1_CEN;



	// Infinite loop
	while (1)
    {
       // Add your code here.
    }
}
