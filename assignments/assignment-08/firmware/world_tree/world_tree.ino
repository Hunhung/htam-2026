#include <Arduino.h>

// D2 使用板上的下拉电阻，按下时应读到 HIGH。
constexpr uint8_t BUTTON_PIN = 2;
constexpr unsigned long DEBOUNCE_MS = 25;
constexpr unsigned long STAGE_INTERVAL_MS = 800;

// 按树干到树冠排列。D9 同时控制三颗绿灯。
constexpr uint8_t STAGE_PINS[] = {3, 5, 9};
constexpr uint8_t STAGE_COUNT = sizeof(STAGE_PINS) / sizeof(STAGE_PINS[0]);

bool rawPressed = false;
bool pressed = false;
unsigned long rawChangedAt = 0;
unsigned long stageChangedAt = 0;
uint8_t litStages = 0;

void reportStage() {
  Serial.print(F("stage="));
  Serial.println(litStages);
}

void setup() {
  pinMode(BUTTON_PIN, INPUT);
  for (uint8_t pin : STAGE_PINS) {
    digitalWrite(pin, LOW);
    pinMode(pin, OUTPUT);
  }

  Serial.begin(115200);
  Serial.print(F("D2 at boot="));
  Serial.println(digitalRead(BUTTON_PIN));
  reportStage();
}

void loop() {
  const unsigned long now = millis();
  const bool reading = digitalRead(BUTTON_PIN) == HIGH;

  if (reading != rawPressed) {
    rawPressed = reading;
    rawChangedAt = now;
  }

  const bool buttonChanged = rawPressed != pressed && now - rawChangedAt >= DEBOUNCE_MS;
  if (buttonChanged) {
    pressed = rawPressed;
    stageChangedAt = now;
    Serial.print(F("D2="));
    Serial.println(pressed ? 1 : 0);
  }

  if (rawPressed != pressed) {
    return;
  }

  const bool intervalPassed = now - stageChangedAt >= STAGE_INTERVAL_MS;
  if (pressed && litStages < STAGE_COUNT && (litStages == 0 || intervalPassed)) {
    digitalWrite(STAGE_PINS[litStages], HIGH);
    ++litStages;
  } else if (!pressed && litStages > 0 && (buttonChanged || intervalPassed)) {
    --litStages;
    digitalWrite(STAGE_PINS[litStages], LOW);
  } else {
    return;
  }

  stageChangedAt = now;
  reportStage();
}
