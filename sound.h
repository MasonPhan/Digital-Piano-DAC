// Sound.h
#ifndef SOUND_H
#define SOUND_H
#include <stdint.h>

// SysTick reload values for 32-sample sine wave at 80 MHz bus clock
#define NOTE_C5 4778  // 523.25 Hz
#define NOTE_D5 4257  // 587.33 Hz
#define NOTE_E5 3792  // 659.25 Hz

void Sound_Init(void);
void Sound_Play(uint32_t period);

#endif
