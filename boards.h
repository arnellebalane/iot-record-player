#ifndef BOARDS_H
#define BOARDS_H

#include <Arduino.h>

struct BoardPins {
    uint8_t wifiMode;
    uint8_t nfcSelect;
};

extern const BoardPins boardPins;

#endif
