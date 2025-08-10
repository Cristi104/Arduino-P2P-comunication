#define __AVR_ATmega328P__ 1
#include <Arduino.h>

void SPIInterupt() {
  // SS of other arduino high so that they are not both slaves waiting for the
  // other one
  digitalWrite(9, HIGH);

  // receive data
  while (!(SPSR & (1 << SPIF)))
    ;
  analogWrite(6, SPDR);

  // back to SPI master mode
  SPCR |= (1 << MSTR);
  SPCR |= (1 << SPR0);
  pinMode(MOSI, OUTPUT);
  pinMode(SCK, OUTPUT);
}

void setup() {
  // transmit value analog input
  pinMode(A0, INPUT);

  // transmit button;
  pinMode(A1, INPUT_PULLUP);

  // pwm led pin
  pinMode(6, OUTPUT);
  analogWrite(6, 0);

  // SPI master mode
  SPCR |= (1 << SPE);
  SPCR |= (1 << MSTR);
  SPCR |= (1 << SPR0);
  SPCR |= (1 << SPR1);
  pinMode(MOSI, OUTPUT);
  pinMode(SCK, OUTPUT);
  pinMode(SS, INPUT_PULLUP);

  // SS of other arduino
  pinMode(9, OUTPUT);

  // atach SPI interupt for changing form master to slave
  attachInterrupt(18, SPIInterupt, RISING);
}

uint8_t lastButtonState = 1;

void loop() {
  // transmit on falling edge
  uint8_t buttonState = digitalRead(A1);
  if (buttonState != lastButtonState) {
    lastButtonState = buttonState;
    if (buttonState == 0) {

      // transmit data
      SPDR = analogRead(A0);
      while (!(SPSR & 1 << SPIF))
        ;
    }
  }
}
