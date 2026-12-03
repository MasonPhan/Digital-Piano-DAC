# Digital-Piano-DAC

Demo: https://youtu.be/Zb9CAznKOMo

This project implements a 4-bit Digital-to-Analog Converter (DAC) and a 3-key digital piano. Using a binary-weighted resistor network and periodic SysTick timer
interrupts, the microcontroller plays clean analog sine waves corresponding to musical notes
The DAC converts a 4-bit digital value (0 to 15) driven by Port B into an analog voltage ranging from 0V to 3.3V. 
Each bit weight is inversely proportional to its resistor value (R, 2R, 4R, 8R)
These resistors are joined at a single node which connects to an audio output jack

Analog output voltage equation:
  Vout = Vcc * D/15 = 3.3 * ((8b3 + 4b2 + 2b1 + 1b0)/15)
Resolution:
  3.3V/15 = 0.22V per step

DAC driver controls the digital outputs

Piano.c is the input driver for the buttons

Sounds.c creates the waveforms using a systick timer and interrupts to change the pitch

Main.c continuously polls for inputs and to either keep the same note or play a different key
