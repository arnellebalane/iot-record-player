#include "boards.h"

#if defined(ARDUINO_ESP8266_NODEMCU_ESP12E)
const BoardPins boardPins = {
    .wifiMode = D1,
    .nfcSelect = D4,
};
#elif defined(ARDUINO_ESP8266_ADAFRUIT_HUZZAH)
const BoardPins boardPins = {
    .wifiMode = 5,
    .nfcSelect = 2,
};
#else
#error "Unsupported board, add its pins to boards.cpp"
#endif
