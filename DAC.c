#include <stdint.h>
#include "DAC.h"
#include "tm4c123gh6pm.h"
  void DAC_Init(void){
    SYSCTL_RCGCGPIO_R |= 0x02; // Enable clock for Port B
    while ((SYSCTL_PRGPIO_R & 0x02) == 0) {};
      GPIO_PORTB_DIR_R |= 0x0F; // PB3-0 as output
      GPIO_PORTB_DEN_R |= 0x0F; // Enable digital on PB3-0
    }
  void DAC_Out(uint32_t data){
    GPIO_PORTB_DATA_R = (GPIO_PORTB_DATA_R & ~0x0F) | (data & 0x0F);
  }
