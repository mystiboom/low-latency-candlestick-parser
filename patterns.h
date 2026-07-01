#pragma once
#include <cstdint>
#include <cmath>
#include <algorithm>

// Aligning to 32 bytes to optimize CPU cache line utilization
struct alignas(32) Candle {
    uint64_t timestamp;
    double open;
    double high;
    double low;
    double close;
    double volume;
};

// ---------------------------------------------------------
// INLINE DETECTION FUNCTIONS (Calculated on the fly)
// ---------------------------------------------------------

inline bool detectDoji(const Candle& c) {
    double body = std::abs(c.open - c.close);
    double range = c.high - c.low;
    // Body is less than or equal to 5% of the total range
    return body <= (range * 0.05);
}

inline bool detectHammer(const Candle& c) {
    double body = std::abs(c.open - c.close);
    double lower_shadow = std::min(c.open, c.close) - c.low;
    double upper_shadow = c.high - std::max(c.open, c.close);
    // Lower shadow is at least 2x the body, upper shadow is nearly non-existent
    return (lower_shadow >= 2.0 * body) && (upper_shadow <= body * 0.1);
}

inline bool detectSpinningTop(const Candle& c) {
    double body = std::abs(c.open - c.close);
    double range = c.high - c.low;
    double lower_shadow = std::min(c.open, c.close) - c.low;
    double upper_shadow = c.high - std::max(c.open, c.close);
    // Small body, with significant upper and lower shadows
    return (body <= range * 0.25) && (lower_shadow > body) && (upper_shadow > body);
}