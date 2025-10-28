#ifndef RFID_H
#define RFID_H

#include <Arduino.h>

extern void (*unlockCallback)();
extern int failedCount;

void RFID_setup();
String RFID_readCard();
bool RFID_checkValid(String cardID);
bool RFID_enroll();
void RFID_clearAll();
void RFID_setAddMode(bool state);
bool RFID_isInAddMode();
bool RFID_addCard(uint8_t *uid, uint8_t len);
void RFID_loop();
void RFID_setUnlockCallback(void (*callback)());
int RFID_getFailedCount();
void RFID_resetFailedCount();

#endif
