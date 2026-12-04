#include "SPIslave.h"
#include <avr/io.h>
#include <avr/interrupt.h>

#define dataInPin PB0
#define dataOutPin PB1
#define serialClockPin PB2
#define chipSelectPin PB3

void SPIslaveClass::begin(void (*function)()) {
  PORTB = 0; // all outputs low
  DDRB = 1<<dataOutPin; // data out as ouput, all others as input
  USICR = (1<<USIWM0) | (1<<USICS1); // 3-wire mode, external clock, positive edge, external clock for 4-bit counter
  GIMSK = 1<<PCIE; // enable pin change interrupt
  PCMSK = 1<<chipSelectPin; // enable pin change interrupt on chip select pin
  interruptFunction = function; // set user defined function
  sei(); // enable interrupts
}

uint8_t SPIslaveClass::transfer(uint8_t data) {
  USIDR = data; // put data into data register
  USISR = (1 << USIOIF); // clear Overflow Interrupt Flag
  while (!(USISR & (1<<USIOIF))); // wait for Overflow Interrupt Flag to be set (after 16 clock changes)
  return USIDR; // return data in data register
}

void SPIslaveClass::sleep() {
  MCUCR |= SLEEP_MODE_PWR_DOWN; // select power down as sleep mode
  MCUCR |= (1 << SE); // enable selected sleep mode
  asm("sleep"); // enter sleep mode
}

// pin change interrupt handler
ISR(PCINT0_vect) {
  if (PINB & (1<<chipSelectPin)) return; // check if chip select pin is low
  SPIslave.interruptFunction(); // call user defined function
}

SPIslaveClass SPIslave;