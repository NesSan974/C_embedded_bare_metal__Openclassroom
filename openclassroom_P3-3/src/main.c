// ----- main() ---------------------------------------------------------------
#include "stm32f103xb.h"

#define CONTROL_BIT_PER_PIN (4)
#define PA5_CRL_OFFSET (5)
#define PC13_CRH_OFFSET (13-8)

#define BTN_PRESSED (0)
#define BTN_RELEASED (1)

int main(void)
{

  RCC->APB2ENR = RCC->APB2ENR | RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPCEN;

  //GPIO PA5
  GPIOA->CRL = GPIOA->CRL & ~(0xF << CONTROL_BIT_PER_PIN*PA5_CRL_OFFSET); // Met 0 		au 4bits de config du GPIOA.5 (bit 20 à 23)
  GPIOA->CRL = GPIOA->CRL | (0x1 << CONTROL_BIT_PER_PIN*PA5_CRL_OFFSET); // Met 0b0001 	au 4bits de config du GPIOA.5 (output push-pull)

  //GPIO PC13
  GPIOC->CRH = GPIOC->CRH & ~(0xF << CONTROL_BIT_PER_PIN*PC13_CRH_OFFSET); // Met 0 		au 4bits de config du GPIOC.13 (bit 20 à 23) - en CRH, 8 = offset de 0, donc 13 = offset de 5
  GPIOC->CRH = GPIOC->CRH | (0x4 << CONTROL_BIT_PER_PIN*PC13_CRH_OFFSET); // Met 0b0100 	au 4bits de config du GPIOC.13 (input floating)

  // default value
  int old_state = BTN_RELEASED;
  int curr_state = BTN_RELEASED;

  while (1)
  {
	  // Reading btn on PC13
	  curr_state = GPIOC->IDR & (0x1 << 13) >> 13;

	  if( curr_state == BTN_PRESSED && old_state == BTN_RELEASED ){
		  // if btn just pressed

		  // switch led on PA5
		  GPIOA->ODR = GPIOA->ODR ^(0x1 << PA5_CRL_OFFSET);
	  }

	  //Maj old state for the next iter
	  old_state = curr_state;
  }
}

#pragma GCC diagnostic pop

// ----------------------------------------------------------------------------
