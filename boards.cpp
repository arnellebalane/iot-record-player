#include "boards.h"

#if defined(ARDUINO_ESP8266_NODEMCU_ESP12E)
const BoardPins boardPins = {
    .wifiMode = D1,
    .nfcSelect = D4,
};
#else
#error "Unsupported board, add its pins to boards.cpp"
#endif
