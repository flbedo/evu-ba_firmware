#pragma once
#include <cstdint>
#include "board-pin.h"

class Encoder {
public:
    Encoder();

    void init(BoardPin pinA, BoardPin pinB, BoardPin pinZ = {0xFF, 0}, bool useHardwareQE = false);

    void update(float dt_ms);

    int32_t getRawPosition();
    void resetPosition();
    float getVelocity();

    void onQuadEdge(uint8_t a_level, uint8_t b_level);

private:
    bool hardwareMode_ = false;
    bool useIndex_ = false;

    BoardPin pinA_;
    BoardPin pinB_;
    BoardPin pinZ_;

    void* portA_ = nullptr;
    void* portB_ = nullptr;

    volatile int32_t softPosition_ = 0;
    uint8_t lastQuadState_ = 0;

    uint16_t lastRawCount_ = 0;

    int32_t lastPositionForVel_ = 0;
    float lastVelocityRpm_ = 0.0f;

    void resetState();
    void initHardware();
    void initSoftware();
    void configureHardwarePins();
    void enableHardwareClock();
    void configureQE();
    void startQE();
    void updateVelocity(int32_t currentPos, float dt_ms);
};