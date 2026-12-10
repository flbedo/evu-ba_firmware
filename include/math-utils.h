#pragma once
#include <cstdint>

constexpr float PI = 3.14159265358979323846f;
constexpr float MILLISECONDS_IN_MINUTE = 60000.0f;
constexpr float RADIANS_IN_REV = 2.0f * PI;

inline int32_t getDelta16(uint16_t current, uint16_t previous) {
    return static_cast<int16_t>(current - previous);
}

inline float ticksToRevolutions(int32_t delta_ticks, int32_t counts_per_rev) {
    if (counts_per_rev <= 0) return 0.0f;
    return static_cast<float>(delta_ticks) / static_cast<float>(counts_per_rev);
}

inline float revolutionsToRpm(float revs, float dt_ms) {
    if (dt_ms <= 0.0f) return 0.0f;
    return revs * (MILLISECONDS_IN_MINUTE / dt_ms);
}

inline float ticksToRpm(int32_t delta_ticks, int32_t counts_per_rev, float dt_ms) {
    float revs = ticksToRevolutions(delta_ticks, counts_per_rev);
    return revolutionsToRpm(revs, dt_ms);
}

inline float revolutionsToRadians(float revs) {
    return revs * RADIANS_IN_REV;
}

inline float ticksToRadians(int32_t delta_ticks, int32_t counts_per_rev) {
    return revolutionsToRadians(ticksToRevolutions(delta_ticks, counts_per_rev));
}

inline float clampValue(float value, float min_val, float max_val) {
    if (value < min_val) return min_val;
    if (value > max_val) return max_val;
    return value;
}