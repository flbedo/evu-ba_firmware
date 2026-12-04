#pragma once

#include <cstdint>

class Encoder {
    private:
    int32_t rawPosition_;
    float calibrationFactor_;
    float lastVelocity_;

public:
    Encoder();
    
    void init();
    float readPosition();
    float readVelocity();
    void reset();
};