#pragma once
#include <cstdint>

struct BoardPin {
    uint8_t port;       // CRU_PORT_A, CRU_PORT_B, CRU_PORT_C
    uint16_t pin_mask;  // CRU_PIN_0 ... CRU_PIN_15
};