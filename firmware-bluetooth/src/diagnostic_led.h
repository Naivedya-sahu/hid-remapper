#pragma once
#include <stdint.h>

// Observation only: never controls BLE, USB, configuration or bonding.
namespace diagnostic {
enum class Phase : uint8_t {
    BOOT = 1, LINK = 2, DIS = 3, HID = 4, REFERENCES = 5,
    PREPARATION = 6, READY = 7, SUBSCRIBE = 8, REPORT = 9
};
enum class Fault : uint8_t {
    NONE = 0, SECURITY_REQUEST = 1, SECURITY_CHANGED = 2,
    DISCOVERY_START = 3, HID_MISSING = 4, DISCOVERY = 5,
    REPORT_REFERENCE = 6, HANDLE_ASSIGN = 7, PREPARATION = 8,
    SUBSCRIBE = 9, REPORT_MAP = 10, DISCONNECTED = 11, NOTIFICATION = 12
};
constexpr uint32_t progress(uint32_t state, Phase phase) {
    return (state & 0xFF00U) | static_cast<uint8_t>(phase);
}
constexpr uint32_t fault(uint32_t state, Fault reason) {
    return (state & 0xFF00U) ? state : state | (static_cast<uint32_t>(reason) << 8);
}
constexpr uint8_t phase(uint32_t state) { return state & 0xFFU; }
constexpr uint8_t reason(uint32_t state) { return (state >> 8) & 0xFFU; }
// Nine-second frames: green pulses first, red fault pulses after 3 seconds.
// Separate colors in time so a single RGB package never mixes them to yellow.
constexpr bool pulse(uint8_t count, uint32_t ms) {
    return ms < static_cast<uint32_t>(count) * 200U && (ms % 200U) < 100U;
}
constexpr bool green(uint32_t state, uint64_t uptime) {
    return pulse(phase(state), uptime % 9000U);
}
constexpr bool red(uint32_t state, uint64_t uptime) {
    const uint32_t frame = uptime % 9000U;
    return frame >= 3000U && pulse(reason(state), frame - 3000U);
}
}
