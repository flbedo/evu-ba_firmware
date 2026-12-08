#pragma once

#include <cstdint>

class Encoder {
public:
    Encoder();

    void init(int pinA, int pinB, int pinZ = -1);
    
    int32_t getRawPosition();
    void resetPosition();
    float getVelocity();
private:
    int32_t position;
};