#include <stdint.h>
#include "DAC.h"
#include "Sound.h"
#include "tm4c123gh6pm.h"
  void DisableInterrupts(void); // Disable interrupts
  void EnableInterrupts(void); // Enable interrupts
  long StartCritical (void); // previous I bit, disable interrupts
  void EndCritical(long sr); // restore I bit to previous value
  void WaitForInterrupt(void); // low power mode
// Define waveform data (example sine wave)
const uint8_t SineWave[32] = {
8, 9, 11, 12, 13, 14, 14, 15, 15, 15, 14, 14, 13, 112, 11, 9,
8, 7, 5, 4, 3, 2, 2, 1, 1, 1, 2, 2, 3, 4, 5, 7
};
static uint32_t currentNoteFrequency; // Current note frequency
static uint32_t currentWaveIndex = 0; // Current index in the waveform array
// Initialize SysTick timer
  void SysTick_Init(uint32_t reload) {
    NVIC_ST_CTRL_R = 0; // Disable SysTick during setup
    NVIC_ST_RELOAD_R = reload - 1; // Set reload value
    NVIC_ST_CURRENT_R = 0; // Clear the current counter
    NVIC_SYS_PRI3_R = (NVIC_SYS_PRI3_R & 0x00FFFFFF) | 0x20000000; // Set priority 1
    NVIC_ST_CTRL_R = 0x07; // Enable SysTick with interrupts and clock
    }
  void SysTickSetReload(uint32_t reload){
    NVIC_ST_RELOAD_R = reload - 1; // Set new reload value
    NVIC_ST_CURRENT_R = 0;
  }
// SysTick interrupt handler
  void SysTick_Handler(void) {
    currentWaveIndex = (currentWaveIndex + 1) % 32; // Increment waveform index
    DAC_Out(SineWave[currentWaveIndex]); // Output to DAC
  }
// Sound Initialization
  void Sound_Init(void) {
    SysTick_Init(80000000); // Initialize SysTick with default reload value
    currentNoteFrequency = 0; // Initially silent
    long sr = StartCritical();
    EnableInterrupts();
    EndCritical(sr);
  }
// Play a note with a given frequency
  void Sound_Play(uint32_t noteFrequency) {
    if (noteFrequency == 0) { // If noteFrequency is 0, silence the sound
      NVIC_ST_CTRL_R &= ~0x01; // Disable SysTick
    } else {
      uint32_t reload = 80000000 / (noteFrequency * 32); // Calculate reload value
    if (NVIC_ST_RELOAD_R != reload - 1){
      SysTickSetReload(reload); // Update SysTick reload value
      }
    }
  }
