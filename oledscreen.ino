#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Fonts/FreeSerifItalic9pt7b.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1        // no reset pin
#define SCREEN_ADDRESS 0x3C  // address we found earlier
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
void setup(){
  display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
  display.setFont(&FreeSerifItalic9pt7b);
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setCursor(0,13);
  display.println("Elecfest to\nUniverse\nHello!");
  display.drawRect(0, 0, 128, 64, WHITE);
  display.display();
}
void loop(){



}
