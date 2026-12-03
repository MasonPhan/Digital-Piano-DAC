#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "PLL.h"
#include "DAC.h"
#include "piano.h"
#include "sound.h"

void main(void) {
uint32_t keys;
PLL_Init(Bus80MHz); // set system clock to 80 MHz
Piano_Init();
DAC_Init();
Sound_Init();
while(1) {
  keys = Piano_In();
  if (keys == 0x01){
    Sound_Play(262); // C note 262 Hz
  }
  else if (keys == 0x02){
    Sound_Play(330); // E note 330 Hz
  }
  else if (keys == 0x04){
    Sound_Play(392); // G note 392 Hz
  }
else
  { DAC_Out(0); }
    }
  }
