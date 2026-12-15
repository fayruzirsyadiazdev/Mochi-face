
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);

#define BTN_PIN 2
#define BUZZER_PIN 8

unsigned long lastAnimation = 0;
unsigned long animationStart = 0;
unsigned long happyStart = 0;

int animationState = 0;
bool happyMode = false;
bool lastButtonState = HIGH;

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for (;;);
  }

  display.clearDisplay();
  mataNormal(0);
}

void loop() {

  unsigned long now = millis();

  bool buttonState = digitalRead(BTN_PIN);

   if (buttonState == LOW && lastButtonState == HIGH) {
    happyMode = true;
    happyStart = now;

    playSoundHappy();
  }

  lastButtonState = buttonState;

  if (happyMode) {

    if (now - happyStart < 1200) {
      mataSenang();
    } else {
      happyMode = false;
      animationStart = now;
      lastAnimation = now;
      animationState = 0;
      mataNormal(0);
    }

    return;
  }

  switch (animationState) {

    case 0:
      mataNormal(0);

      if (now - lastAnimation >= 2500) {
        animationState = 1;
        animationStart = now;
      }
      break;

    case 1:
      mataKedip();

      if (now - animationStart >= 200) {
        animationState = 2;
        animationStart = now;
      }
      break;

    case 2:
      mataNormal(0);

      if (now - animationStart >= 1500) {
        animationState = 3;
        animationStart = now;
      }
      break;

    case 3:
      mataNormal(-8);

      if (now - animationStart >= 500) {
        animationState = 4;
        animationStart = now;
      }
      break;

    case 4:
      mataNormal(8);

      if (now - animationStart >= 500) {
        animationState = 0;
        lastAnimation = now;
      }
      break;
  }
}

void mataNormal(int offset) {
  display.clearDisplay();

  display.fillRoundRect(
    30 + offset, 20, 20, 30, 8, SSD1306_WHITE
  );

  display.fillRoundRect(
    78 + offset, 20, 20, 30, 8, SSD1306_WHITE
  );

  display.display();
}

void mataKedip() {
  display.clearDisplay();

  display.fillRect(30, 33, 20, 4, SSD1306_WHITE);
  display.fillRect(78, 33, 20, 4, SSD1306_WHITE);

  display.display();
}

void mataSenang() {
  display.clearDisplay();

  display.fillCircle(40, 35, 12, SSD1306_WHITE);
  display.fillCircle(40, 39, 12, SSD1306_BLACK);

  display.fillCircle(88, 35, 12, SSD1306_WHITE);
  display.fillCircle(88, 39, 12, SSD1306_BLACK);

  display.display();
}

void playSoundHappy() {
  tone(BUZZER_PIN, 523, 100);
  delay(100);

  tone(BUZZER_PIN, 659, 100);
  delay(100);

  tone(BUZZER_PIN, 784, 150);
  delay(150);

  noTone(BUZZER_PIN);
}
