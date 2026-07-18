/*
Uses Adafruit Trinket Pro 5V: https://learn.adafruit.com/introducing-pro-trinket/pinouts 
*/

#include <Arduino.h>

#define LEDPin_PRT 4 //on Arduino Uno: 8, Trinket Pro 5V: 4
#define LEDPin_STBD 8 //on Arduino Uno: 9, Trinket Pro 5V: 8
#define RCPin 3 //interrupt pin on Arduino uno: 2, Trinket Pro 5V: 3  

volatile unsigned long pulseStart = 0;
volatile unsigned int pulseWidthISR = 1500;

unsigned int pulseWidth = 1500;

unsigned long previousFlashTime = 0;
bool flashState = false;

void setup() {
  Serial.begin(9600);

  //LEDs
  pinMode(LEDPin_PRT, OUTPUT);   //set LEDPin_PRT pin as an output
  pinMode(LEDPin_STBD, OUTPUT);  //set LEDPin_STBD pin as an output

  //RX PWM control
  pinMode(RCPin, INPUT_PULLUP);  //set RCPin as PWM control input
  attachInterrupt(digitalPinToInterrupt(RCPin), PulseTimer, CHANGE);
}

void loop() {
  // Interrupt-updated PWM
  noInterrupts();
  pulseWidth = pulseWidthISR;
  interrupts();

  // OFF mode
  if (pulseWidth > 1000 && pulseWidth < 1450) {
    digitalWrite(LEDPin_PRT, LOW);
    digitalWrite(LEDPin_STBD, LOW);

    Serial.print(pulseWidth);
    Serial.println(" lights OFF");
  }

  // FLASHING mode
  else if (pulseWidth > 1500 && pulseWidth < 1700) {
    unsigned long now = millis();

    if (now - previousFlashTime >= 1000) {
      previousFlashTime = now;
      flashState = !flashState;

      if (flashState) {
        digitalWrite(LEDPin_PRT, HIGH);
        digitalWrite(LEDPin_STBD, LOW);
      } else {
        digitalWrite(LEDPin_PRT, LOW);
        digitalWrite(LEDPin_STBD, HIGH);
      }

      Serial.print(pulseWidth);
      Serial.println(" lights ON - flashing");
    }
  }

  // SOLID mode
  else if (pulseWidth > 1750 && pulseWidth < 2100) {
    digitalWrite(LEDPin_PRT, HIGH);
    digitalWrite(LEDPin_STBD, HIGH);

    Serial.print(pulseWidth);
    Serial.println(" lights ON - solid");
  }
}

void PulseTimer() {
  if (digitalRead(RCPin) == HIGH) {
    pulseStart = micros();
  } else {
    unsigned long now = micros();
    unsigned long width = now - pulseStart;

    if (width >= 900 && width <= 2200) {
      pulseWidthISR = width;
    }
  }
}