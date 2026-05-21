
#include <MD_MAX72xx.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1
#define CLK_PIN  23
#define DATA_PIN 18
#define CS_PIN   19

MD_MAX72XX mx = MD_MAX72XX(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

void setup() {
  // put your setup code here, to run once:
  mx.begin();
  delay(1000);
  mx.control(MD_MAX72XX::INTENSITY, 8);
  mx.clear();

}

void loop() {
  // put your main code here, to run repeatedly:
  mx.setRow(0,0b00000000);
  mx.setRow(1,0b00100100);
  mx.setRow(2,0b01011010);
  mx.setRow(3,0b00000000);
  mx.setRow(4,0b00100100);
  mx.setRow(5,0b00011000);
  mx.setRow(6,0b00000000);
  mx.setRow(7,0b00000000);

}
