#include <cassert>
#include <cstdio>
#include "../../firmware-bluetooth/src/diagnostic_led.h"

int main() {
    using namespace diagnostic;
    uint32_t state = progress(0, Phase::BOOT);
    assert(phase(state) == 1 && reason(state) == 0);
    state = progress(state, Phase::LINK);
    state = fault(state, Fault::SECURITY_CHANGED);
    assert(phase(state) == 2 && reason(state) == 2);
    state = fault(state, Fault::DISCONNECTED);
    assert(reason(state) == 2); // Do not overwrite first observed fault.
    state = progress(state, Phase::REPORT);
    assert(phase(state) == 9 && reason(state) == 2); // Later recovery remains visible.
    for (uint8_t p = 1; p <= 9; ++p) {
        for (uint8_t f = 0; f <= 12; ++f) {
            const uint32_t s = progress(fault(0, static_cast<Fault>(f)), static_cast<Phase>(p));
            int green_edges = 0, red_edges = 0;
            bool gprev = false, rprev = false;
            for (uint32_t ms = 0; ms < 9000; ++ms) {
                const bool g = green(s, ms), r = red(s, ms);
                assert(!(g && r)); // Never mix RGB colors.
                assert(g == green(s, ms + 9000));
                assert(r == red(s, ms + 9000));
                green_edges += g && !gprev;
                red_edges += r && !rprev;
                gprev = g; rprev = r;
            }
            assert(green_edges == p && red_edges == f);
        }
    }
    assert(pulse(1, 0) && pulse(1, 99) && !pulse(1, 100));
    assert(!pulse(0, 0));
    std::puts("NATIVE_LED_CHECKS_PASS: every valid phase/fault frame, first fault retained, recovery visible");
}
