Piano.c
#include <stdint.h>
#include "piano.h"
#include "tm4c123gh6pm.h"
  void Piano_Init(void) {
    SYSCTL_RCGCGPIO_R |= 0x10;
    while ((SYSCTL_PRGPIO_R & 0x10) == 0) {};
      GPIO_PORTE_DIR_R &= ~0x07;
      GPIO_PORTE_DEN_R |= 0x07;
    }
// Piano_In: Read the state of the piano keys.
  uint8_t Piano_In(void) {
    return GPIO_PORTE_DATA_R;
  }
