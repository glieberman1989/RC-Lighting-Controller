/*
Uses Adafruit Trinket Pro 5V: https://learn.adafruit.com/introducing-pro-trinket/pinouts 
*/

#include <Arduino.h>

#define LEDPin_PRT 4 //on Arduino Uno: 8, Trinket Pro 5V: 4
#define LEDPin_STBD 8 //on Arduino Uno: 9, Trinket Pro 5V: 8
#define RCPin 3 //interrupt pin on Arduino uno: 2, Trinket Pro 5V: 3  

volatile long StartTime = 0;
volatile long CurrentTime = 0;
volatile long Pulses = 0;
int PulseWidth = 0;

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
  delay(100);
  if (Pulses < 2100){
    PulseWidth = Pulses;
  }
  if ((Pulses > 1500)&&(Pulses < 1700)) {
    digitalWrite(LEDPin_PRT, HIGH);
    digitalWrite(LEDPin_STBD, LOW);
    delay (1000);
    digitalWrite(LEDPin_PRT, LOW);
    digitalWrite(LEDPin_STBD, HIGH);
    delay(1000);
    Serial.print(Pulses);
    Serial.print(" lights ON - flashing");
    Serial.println();
  } 
  else if ((Pulses > 1750)&&(Pulses < 2100)){
    digitalWrite(LEDPin_PRT, HIGH);
    digitalWrite(LEDPin_STBD, HIGH);
    delay(500);
    Serial.print(Pulses);
    Serial.print(" lights ON - solid");
    Serial.println();
  }
  else if ((Pulses < 1450)&&(Pulses > 1000)){
    digitalWrite(LEDPin_PRT, LOW);
    digitalWrite(LEDPin_STBD, LOW);
    Serial.print(Pulses);
    Serial.print(" lights OFF");
    Serial.println();
  }
}
void PulseTimer(){
  CurrentTime = micros();
  if (CurrentTime > StartTime){
    Pulses = CurrentTime - StartTime;
    StartTime = CurrentTime;
  }
}
