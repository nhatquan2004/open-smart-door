#ifndef RELAY_H
#define RELAY_H

void Relay_setup();         // Gọi trong setup()
void Relay_unlock();        // Gọi khi muốn mở cửa
void Relay_loop();          // Gọi liên tục trong loop()

bool Relay_isUnlocked();    // Kiểm tra trạng thái đang mở cửa
bool Relay_isHoldOpen();    // Kiểm tra có đang giữ cửa mở hay không

#endif
