#include "relay_control.h"
#include <Arduino.h>

#define RELAY_PIN 26
#define RELAY_TIME 5000       // 5 giây tự động đóng
#define HOLD_BUTTON_PIN 25    // Nút giữ cửa mở

unsigned long unlockTime = 0;
bool isUnlocked = false;
bool holdOpen = false;
bool lastButtonState = HIGH;

void Relay_setup() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  pinMode(HOLD_BUTTON_PIN, INPUT_PULLUP); // Nút nối GND
}

void Relay_unlock() {
  Serial.println("[Relay] Mở khóa");
  digitalWrite(RELAY_PIN, HIGH);
  unlockTime = millis();
  isUnlocked = true;
  holdOpen = false; // Mặc định không giữ mở
}

void Relay_loop() {
  // Đọc trạng thái nút nhấn
  bool buttonState = digitalRead(HOLD_BUTTON_PIN);
  if (buttonState == LOW && lastButtonState == HIGH) { // Phát hiện nhấn
    if (isUnlocked) {
      holdOpen = !holdOpen;
      if (holdOpen) {
        Serial.println("[Relay] Đã bật chế độ giữ cửa mở");
      } else {
        digitalWrite(RELAY_PIN, LOW);
        isUnlocked = false;
        Serial.println("[Relay] Đã tắt chế độ giữ cửa và đóng cửa");
      }
    }
    delay(200); // Chống dội nút
  }
  lastButtonState = buttonState;

  // Tự động đóng cửa nếu không giữ
  if (isUnlocked && !holdOpen && millis() - unlockTime > RELAY_TIME) {
    digitalWrite(RELAY_PIN, LOW);
    isUnlocked = false;
    Serial.println("[Relay] Đóng khóa tự động");
  }
}

bool Relay_isUnlocked() {
  return isUnlocked;
}

bool Relay_isHoldOpen() {
  return holdOpen;
}
