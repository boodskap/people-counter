// Just enough of Arduino to run the sketch on a computer. Time passes only in delay().
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, D0 = 0, D6 = 6, D7 = 7 };
extern uint32_t fakeMs;
inline uint32_t millis() { return fakeMs; }
inline void delay(uint32_t ms) { fakeMs += ms; }
inline void delayMicroseconds(uint32_t) {}
void pinMode(uint8_t pin, uint8_t mode);
inline void digitalWrite(uint8_t, uint8_t) {}
int digitalRead(uint8_t pin);

#define taskENTER_CRITICAL() do {} while (0)
#define taskEXIT_CRITICAL() do {} while (0)
enum { TASK_PRIO_NORMAL = 2 };
inline void xTaskCreate(void (*)(void*), const char*, uint32_t, void*, uint32_t, void*) {}  // the test calls it

struct FakePower { uint32_t USBREGSTATUS; };
extern FakePower fakePower;
#define NRF_POWER (&fakePower)
#define POWER_USBREGSTATUS_VBUSDETECT_Msk 1UL
