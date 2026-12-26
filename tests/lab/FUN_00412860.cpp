// Differential test: FUN_00412860 (0x00412860, RET 4, __thiscall) against the original. The device at [this+0x12] has a mock vtable whose slot 7 (`call [ecx+0x1C]`, __stdcall: the object on the stack,
// RET 4) returns one of the two transient errors 0x8007001E / 0x8007000C (about half of the time), 0, or a random HRESULT. `retries` is 0, small or huge (the loop ends when a non-transient result comes
// back). [this+0x12] is 0 in some cases (EAX = 0). EAX compared in full (bits 8..31 are the last HRESULT's); the flag byte [this+0x11] is part of the post-state.
#include "lab.h"
#include "../../src/engine/FUN_00412860.cpp"

namespace {
uint32_t __stdcall F12860_Acquire(void* obj) {
    lab::rec(7, obj);
    switch (lab::ret32() % 5) {
        case 0: return 0x8007001Eu;
        case 1: return 0x8007000Cu;
        case 2: return 0u;
        case 3: return lab::ret32();
        default: return 0x8007001Eu;
    }
}
}

LAB_TEST(0x00412860, 76, FUN_00412860) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00412860;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t dev[0x20];
    lab::MockVT vt;
    vt.set(7, (void*)&F12860_Acquire);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(dev, sizeof dev);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, dev, sizeof dev);
        lab::putp(dev, 0, vt.slot);
        lab::putp(self, 0x12, c.rng.below(6) == 0 ? nullptr : (void*)dev);
        self[0x11] = (uint8_t)c.rng.below(2) ? 0 : (uint8_t)c.rng.u32();
        const uint32_t kinds[4] = {0u, 1u, 3u, 0xFFFFFFFFu};
        const uint32_t retries = c.rng.coin() ? kinds[c.rng.below(4)] : c.rng.below(6);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, retries); }, [&] { return h2::impl::FUN_00412860(self, nullptr, retries); });
    }
}
