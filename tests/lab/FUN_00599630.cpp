// Differential test: FUN_00599630 (0x00599630, __thiscall, one stack argument, RET 4) against the original code. The direct call 0x004DFA10 (__cdecl, one stack argument popped by the caller,
// `add esp,4`) is mocked by a __cdecl mock that logs the size argument (capacity*0x2C, 32-bit wrap included) and returns a random value, which must be stored at this+0.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00599630.cpp"

namespace {
uint32_t __cdecl M4DFA10(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00599630, 38, FUN_00599630) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00599630;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.sites({0x0059963E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        uint32_t cap = c.rng.u32();
        switch (i & 3) {
            case 0: cap = c.rng.below(512); break;
            case 1: cap = 0x80000000u + c.rng.below(8); break;      // the 32-bit product wraps
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cap); }, [&] { return h2::impl::FUN_00599630(self, nullptr, cap); });
    }
}
