
#include <MD_MAX72xx.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1
#define CLK_PIN  23
#define DATA_PIN 18
#define CS_PIN   19

MD_MAX72XX mx = MD_MAX72XX(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);
void displayPattern(const byte* pattern) {
  for (int i = 0; i < 8; i++) {
    mx.setRow(i, pattern[i]);
  }
}
//For North
void animateUp(const byte frame[8]) {
  for (int shift = 0; shift < 8; shift++) {
    mx.clear();
    for (int r = 0; r < 8; r++) {
      int sourceRow = r + shift;
      if (sourceRow < 8) {
        mx.setRow(r, frame[sourceRow]);
      }
    }
    delay(100); 
  }              
}                
void animateFromBottom(const byte frame[8]) {
  for (int i = 0; i < 8; i++) {
    mx.clear();
    for (int r = 7; r >= 7-i; r--) {
      mx.setRow(r, frame[i+r-7]);
    }
    delay(100);
  }
}
void fullAnimateNorth(const byte frame[8]) {
  animateFromBottom(frame);  
  animateUp(frame);          
}
  
//For East
void animateFromLeft(const byte frame[8]) {
  for (int shift = 7; shift >= 0; shift--) {
    mx.clear();
    for (int r = 0; r < 8; r++) {
      mx.setRow(r, frame[r] << shift);
    }
    delay(100);
  }  
}    
void animateEast(const byte frame[8]) {
  for (int shift = 0; shift < 8; shift++) {
    mx.clear();
    for (int r = 0; r < 8; r++) {
      mx.setRow(r, frame[r] >> shift);
    }
    delay(100);
  }
}
void fullAnimateEast(const byte frame[8]) {
  animateFromLeft(frame);  
  animateEast(frame);      
}

//For West
void animateFromRight(const byte frame[8]) {
  for (int shift = 7; shift >= 0; shift--) {
    mx.clear();
    for (int r = 0; r < 8; r++) {
      mx.setRow(r, frame[r] >> shift);
    }
    delay(100);
  }  
}
void animateWest(const byte frame[8]) {
  for (int shift = 0; shift < 8; shift++) {
    mx.clear();
    for (int r = 0; r < 8; r++) {
      mx.setRow(r, frame[r] << shift);
    }
    delay(100);
  }
}
void fullAnimateWest(const byte frame[8]) {
  animateFromRight(frame);  
  animateWest(frame);      
}

//For South
void animateDown(const byte frame[8]) {
  for (int shift = 0; shift < 8; shift++) {
    mx.clear();
    for (int r = 0; r < 8; r++) {
      int sourceRow = r - shift;
      if (sourceRow >=0) {
        mx.setRow(r, frame[sourceRow]);
      }
    }
    delay(100);
  }
}
void animateFromTop(const byte frame[8]) {
  for (int i = 0; i < 8; i++) {
    mx.clear();
    for (int r = 0; r <=i; r++) {
      mx.setRow(r, frame[7-i+r]);
    }
    delay(100);
  }
}
void fullAnimateSouth(const byte frame[8]) {
  animateFromTop(frame); 
  animateDown(frame);          
}
  

const byte north[8] = {
  0b00011000,
  0b00111100,
  0b01111110,
  0b00011000,
  0b00011000,
  0b00011000,
  0b00011000,
  0b00011000
};

const byte south[8] = {
  0b00011000,
  0b00011000,
  0b00011000,
  0b00011000,
  0b00011000,
  0b01111110,
  0b00111100,
  0b00011000
};

const byte east[8] = {
  0b00000000,
  0b00000100,
  0b00000110,
  0b11111111,
  0b11111111,
  0b00000110,
  0b00000100,
  0b00000000
};

const byte west[8] = {
  0b00000000,
  0b00100000,
  0b01100000,
  0b11111111,
  0b11111111,
  0b01100000,
  0b00100000,
  0b00000000
};

const byte circle[8] = {
  0b00111100,
  0b01000010,
  0b10000001,
  0b10000001,
  0b10000001,
  0b10000001,
  0b01000010,
  0b00111100
};
void setup() {
  // put your setup code here, to run once:
  mx.begin();
  delay(1000);
  mx.control(MD_MAX72XX::INTENSITY, 8);
  mx.clear();

}

void loop() {
  // put your main code here, to run repeatedly:
  int x = analogRead(34);  // reads VRX
  int y = analogRead(35);  // reads VRY
 if (y <= 1747) {
  fullAnimateSouth(south);
} else if (y >= 2547) {
  fullAnimateNorth(north);
} else if (x <= 1747) {
  fullAnimateEast(east);
} else if (x >= 2547) {
  fullAnimateWest(west);
} else {
  displayPattern(circle);
}
}
