
#include <stdio.h>
#include <stdlib.h>
#include "diag/trace.h"
#include "stm32f103xb.h"

#define GPIO_AF_PP_10Mhz (GPIO_CRL_CNF6_1 | GPIO_CRL_MODE6_0)
#define GPIO_CRL_PIN6_Msk (GPIO_CRL_MODE6_Msk | GPIO_CRL_CNF6_Msk)

#define TIM_ARR_50µs 399

#define TIM_PSC_500ms 1000
#define TIM_ARR_500ms 400

void start_timer(TIM_TypeDef *TIMER){
    TIMER->CR1 |= TIM_CR1_CEN;
}

void set_pulse_percentage_CH1(TIM_TypeDef *TIMER, int pourcentage){
    TIMER->CCR1 = TIMER->ARR*pourcentage/100;
}


void configure_TIM2_1KHz()
{
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

	TIM2->PSC = 0;
	TIM2->ARR = TIM_ARR_50µs;
}

void configure_gpio_PA6_alternate_push_pull()
{
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
	GPIOA->CRL &= ~GPIO_CRL_PIN6_Msk;
	GPIOA->CRL |= GPIO_AF_PP_10Mhz;
}

void configure_timer2_with_INT(){
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    TIM2->ARR = TIM_ARR_500ms;
    TIM2->PSC = TIM_PSC_500ms;

    //Enable interrupt
    TIM2->DIER |= TIM_DIER_UIE;
    NVIC->ISER[0] |= (1 << 28);
    NVIC->IP[28] |= (7 << 4);
}

void configure_TIM3_CH1_pwm_20khz() {
	//Config TIM3, periode 50µs / freq 20kHz
	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
	TIM3->PSC = 0;
	TIM3->ARR = TIM_ARR_50µs;

	// Config TIM3_CH1 to be PWM mode 1
	TIM3->CCMR1 &= ~TIM_CCMR1_OC1M_0;
	TIM3->CCMR1 |= TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2;

	// Enable TIM3_CH1 capture/compare
	TIM3->CCER |= TIM_CCER_CC1E;
}


void TIM2_IRQHandler(void) {
    static int pourcentage = 0;
    TIM2->SR &= ~TIM_SR_UIF;
    pourcentage = (pourcentage + 1) % 50;
    set_pulse_percentage_CH1(TIM3, pourcentage);
}

int main(void)
{
	configure_gpio_PA6_alternate_push_pull();
	configure_TIM3_CH1_pwm_20khz();
	configure_timer2_with_INT();

    start_timer(TIM3);
    start_timer(TIM2);

    while(1)
    {
    }
    return 0;

}
