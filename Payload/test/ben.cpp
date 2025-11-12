#include <Arduino.h>
#include "2024_C_AV_INTRANET/intranet_commands.h"
#define CAMERA_SERIAL Serial1

int tensionPin = A0;

// put function declarations here:
int myFunction(int, int);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  // CAMERA_SERIAL.begin(9600);
  // pinMode(A0, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  // Serial.println("Hello Joker");
  // delay(1000);
  if (CAMERA_SERIAL.available()){
    Serial.write(CAMERA_SERIAL.read());
  }

  uint16_t tensionValue = analogRead(tensionPin);
  // Serial.printf("Tension %hu\n");
  Serial.println("Tension  " + String(tensionValue));

  if (tensionValue<= 1000) {
    Serial.println("Camera Off");
  }else if (tensionPin > 0.300 & tensionPin <=0.375){
    Serial.println("Camera not Recording"); 
  }else{
    
    Serial.println("Camera Recording");
  }
  Serial.println("Hello");
 
  // digitalWrite(A0, HIGH);
  // delay(3000);
  //   digitalWrite(A0, LOW);
  delay(500);

}