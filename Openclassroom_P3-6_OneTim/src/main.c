
#include <stdio.h>
#include <stdlib.h>
#include "diag/trace.h"
#include "stm32f103xb.h"

#define TIM2_IP (28)

#define TIM_ARR_200_MS 1599
#define TIM_PSC_200_MS 999

#define GPIO_CR_OUT_PP (0x1) // CNF:00 MODE:01 - ouput push-pull
#define GPIO_CR_IN_FL  (0x4) // CNF:01 MODE:00 - input floating

#define PC13_IDR (1<<13)

enum State {
	LED_OFF,
	LED_ON,
	BLINKING,
};
enum State state = BLINKING;

int curr_cnt = 0;
int wait_rng = 5;

void reset_rng_state(void)
{
	curr_cnt = 0;
	wait_rng = 3 + (rand() % 8);
	GPIOA->ODR &= ~(1<<5);
}

enum State state_led_off(void) {
	if (curr_cnt < wait_rng) return LED_OFF;

	curr_cnt = 0;
	GPIOA->ODR |= (1<<5);
	return LED_ON;
}

enum State state_led_on(void) {
	reset_rng_state();
	return LED_OFF;
}

enum State state_blinking(void) {
	GPIOA->ODR ^= (1<<5);
	if (curr_cnt >= 7 ) {
		reset_rng_state();
		return LED_OFF;
	}
	return BLINKING;
}

void TIM2_IRQHandler(void)
{
	TIM2->SR &= ~TIM_SR_UIF;

	curr_cnt++;
	switch (state) {
		case LED_OFF:
			state = state_led_off();
			break;
		case LED_ON:
			state = state_led_on();
			break;
		case BLINKING:
			state = state_blinking();
			break;
		default:
			break;
	}
}

int main(void)
{
	//Config LED on PA5 (output push-pull)
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	GPIOA->CRL   &= ~(0xF << 4*5);
	GPIOA->CRL 	 |= (GPIO_CR_OUT_PP << 4*5);

	//Config BTN usr on PC13 (floating input)
	RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
	GPIOC->CRH   &= ~(0xF << 4* (13-8) );
	GPIOC->CRH	 |=  (GPIO_CR_IN_FL << 4* (13-8) );

	// Config timer to 200ms
	RCC->APB1ENR 	|= RCC_APB1ENR_TIM2EN;
	TIM2->ARR 		=  TIM_ARR_200_MS;
	TIM2->PSC 		=  TIM_PSC_200_MS;

	// Enable Interrupt on TIM2 overflow
	NVIC->ISER[0]		|= (1 << TIM2_IP);
	NVIC->IP[TIM2_IP] 	|= (7 << 4);
	TIM2->DIER 			|= TIM_DIER_UIE;

	srand(0);

	// Activate TIM2
	TIM2->CR1 |= TIM_CR1_CEN;

	while (1)
    {
		// Ecoute active du bouton
       if( (GPIOC->IDR & (1<<13)) == 0 && state == LED_ON)
       {
    	   curr_cnt = 0;
    	   state = BLINKING;
       }
    }
}
