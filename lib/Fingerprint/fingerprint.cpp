#include "fingerprint.h"
#include <Adafruit_Fingerprint.h>

// Sử dụng UART2 (GPIO16 = TX2, GPIO17 = RX2)
HardwareSerial mySerial(2);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

int failedCount = 0;
const int maxFails = 5;

bool enrollMode = false;
uint8_t idToEnroll = 1;

void (*unlockCallback)() = nullptr;

void Fingerprint_setup() {
  Serial.println("[Fingerprint] Khởi tạo UART2 (GPIO17-RX, GPIO16-TX)...");
  mySerial.begin(57600); // Điều chỉnh baud rate
  finger.begin(57600);

  if (finger.verifyPassword()) {
    Serial.println("[Fingerprint] Kết nối thành công với cảm biến vân tay.");
  } else {
    Serial.println("[Fingerprint] LỖI: Không thể kết nối với cảm biến vân tay.");
  }
}

void Fingerprint_setUnlockCallback(void (*callback)()) {
  unlockCallback = callback;
}

bool Fingerprint_isInEnrollMode() {
  return enrollMode;
}

void Fingerprint_setEnrollMode(bool mode) {
  enrollMode = mode;
  Serial.printf("[Fingerprint] Chế độ thêm vân tay: %s\n", mode ? "BẬT" : "TẮT");
}

int Fingerprint_getFailedCount() {
  return failedCount;
}

void Fingerprint_resetFailedCount() {
  failedCount = 0;
}

bool Fingerprint_detected() {
  return finger.getImage() == FINGERPRINT_OK;
}

bool Fingerprint_verify() {
  if (finger.image2Tz() != FINGERPRINT_OK) return false;

  if (finger.fingerFastSearch() != FINGERPRINT_OK) {
    Serial.println("[Fingerprint] Vân tay không đúng.");
    failedCount++;
    if (failedCount >= maxFails) {
      Serial.println("[Fingerprint] CẢNH BÁO: Quét sai quá nhiều lần.");
    }
    return false;
  }

  Serial.printf("[Fingerprint] Mở cửa thành công. ID: %d\n", finger.fingerID);
  failedCount = 0;
  if (unlockCallback != nullptr) unlockCallback();
  return true;
}

bool Fingerprint_enroll() {
  bool success = enrollFingerprint(idToEnroll);
  if (success) {
    Serial.println("[Fingerprint] Thêm vân tay thành công.");
    idToEnroll++;
  } else {
    Serial.println("[Fingerprint] Thêm vân tay thất bại.");
  }
  return success;
}

bool enrollFingerprint(uint8_t id) {
  Serial.println("[Fingerprint] Đặt ngón tay lần 1...");
  while (finger.getImage() != FINGERPRINT_OK);

  if (finger.image2Tz(1) != FINGERPRINT_OK) return false;

  Serial.println("[Fingerprint] Nhấc ngón tay ra...");
  delay(2000);

  Serial.println("[Fingerprint] Đặt lại ngón tay...");
  while (finger.getImage() != FINGERPRINT_OK);

  if (finger.image2Tz(2) != FINGERPRINT_OK) return false;
  if (finger.createModel() != FINGERPRINT_OK) return false;
  if (finger.storeModel(id) != FINGERPRINT_OK) return false;

  Serial.println("[Fingerprint] Đã lưu mẫu vân tay.");
  return true;
}

void Fingerprint_clearAll() {
  Serial.println("[Fingerprint] Đang xóa toàn bộ dữ liệu vân tay...");
  for (int id = 1; id < 127; id++) {
    finger.deleteModel(id);
  }
  Serial.println("[Fingerprint] Xóa hoàn tất.");
}
void Fingerprint_loop() {
  // Để trống - xử lý từ main
}