#include <Arduino.h>

uint8_t LB_12_Last_State = HIGH; 
uint8_t LB_13_Last_State = HIGH;
unsigned long Last_12_press = 0;
unsigned long Last_13_press = 0;

void setup() {
  Serial.begin(115200);
  
  DDRD &= ~((1 << 2) | (1 << 3));
  PORTD |= (1 << 2) | (1 << 3);
  DDRB |= (1 << 4) | (1 << 5);
  PORTB &= ~((1 << 4) | (1 << 5));

  Serial.println("Setup Conplete");
}

void loop() {
  unsigned long TTime = millis();
  uint8_t raw_2_Reading = (PIND & (1 << 2)) ? HIGH : LOW;
  uint8_t raw_3_Reading = (PIND & (1 << 3)) ? HIGH : LOW;

  // Green Button Manipulation
  if (raw_2_Reading == LOW){
    if(TTime - Last_12_press >300){
      if(LB_12_Last_State == HIGH){
        PORTB ^= (1 << 4);
        LB_12_Last_State = LOW;
        Serial.println("Green Button Pressed");
      }
    }
  }
  if (raw_2_Reading == HIGH){
    LB_12_Last_State = HIGH;
  }

  //Red Button Manipulation
  if (raw_3_Reading == LOW){
    if(TTime - Last_13_press >300){
      if(LB_13_Last_State == HIGH){
        PORTB ^= (1 << 5);
        LB_13_Last_State = LOW;
        Serial.println("Red Button Pressed");
      }
    }
  }
  if (raw_3_Reading == HIGH){
    LB_13_Last_State = HIGH;
  }
}