
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// =========================
// LED
// =========================

int ledPin = 7;

// =========================
// VARIABEL OLED
// =========================

bool blinkState = false;
bool mouthOpen = false;
bool isTalking = false;

unsigned long lastBlink = 0;
unsigned long lastTalk = 0;

// =========================
// SETUP
// =========================

void setup() {

  Serial.begin(9600);

  pinMode(ledPin, OUTPUT);

  digitalWrite(ledPin, LOW);

  if(!display.begin(
      SSD1306_SWITCHCAPVCC,
      OLED_ADDR
  )) {

    while(true);
  }

  display.clearDisplay();
  display.display();
}

// =========================
// LOOP
// =========================

void loop() {

  unsigned long now = millis();

  // =========================
  // SERIAL DATA
  // =========================

  if (Serial.available()) {

    char data = Serial.read();

    // OLED TALKING
    if (data == '1') {

      isTalking = true;
    }

    if (data == '0') {

      isTalking = false;
    }

    // LED ON
    if (data == 'L') {

      digitalWrite(ledPin, HIGH);
    }

    // LED OFF
    if (data == 'D') {

      digitalWrite(ledPin, LOW);
    }
  }

  // =========================
  // BLINK
  // =========================

  if(now - lastBlink > 3000) {

    blinkState = true;
  }

  if(now - lastBlink > 3150) {

    blinkState = false;

    lastBlink = now;
  }

  // =========================
  // TALKING MOUTH
  // =========================

  if(isTalking) {

    if(now - lastTalk > 180) {

      mouthOpen = !mouthOpen;

      lastTalk = now;
    }

  } else {

    mouthOpen = false;
  }

  // =========================
  // DRAW OLED
  // =========================

  display.clearDisplay();

  if(blinkState) {

    // CLOSED EYES

    display.fillRect(
      18,
      30,
      38,
      4,
      SSD1306_WHITE
    );

    display.fillRect(
      72,
      30,
      38,
      4,
      SSD1306_WHITE
    );

  } else {

    // EYEBROWS

    display.fillRoundRect(
      8,
      10,
      42,
      8,
      4,
      SSD1306_WHITE
    );

    display.fillRoundRect(
      78,
      10,
      42,
      8,
      4,
      SSD1306_WHITE
    );

    // EYES

    display.fillRoundRect(
      15,
      20,
      40,
      24,
      6,
      SSD1306_WHITE
    );

    display.fillRoundRect(
      73,
      20,
      40,
      24,
      6,
      SSD1306_WHITE
    );

    display.fillRoundRect(
      18,
      23,
      34,
      18,
      5,
      SSD1306_BLACK
    );

    display.fillRoundRect(
      76,
      23,
      34,
      18,
      5,
      SSD1306_BLACK
    );

    // PUPILS

    display.fillCircle(
      35,
      32,
      5,
      SSD1306_WHITE
    );

    display.fillCircle(
      93,
      32,
      5,
      SSD1306_WHITE
    );
  }

  // =========================
  // MOUTH
  // =========================

  if(mouthOpen) {

    display.fillRoundRect(
      48,
      50,
      32,
      10,
      3,
      SSD1306_WHITE
    );

    display.fillRoundRect(
      52,
      53,
      24,
      4,
      2,
      SSD1306_BLACK
    );

  } else {

    display.drawLine(
      50,
      55,
      78,
      55,
      SSD1306_WHITE
    );
  }

  display.display();
}

