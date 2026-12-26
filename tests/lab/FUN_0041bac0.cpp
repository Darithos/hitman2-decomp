// Differential test: FUN_0041bac0 (0x0041BAC0) against the original code: __thiscall, no stack argument; clears 128 records' first dwords (stride 0x14 from this+0xC), stores the vtable and three
// counters, returns this. The object block is 0xA10 bytes of random data (so a missed or extra store shows in the post-state compare); EAX = this in full.
#include "lab.h"
#include "../../src/engine/FUN_0041bac0.cpp"

LAB_TEST(0x0041BAC0, 65, FUN_0041bac0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041BAC0;
    alignas(16) static uint8_t self[0xA20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0041bac0(self, nullptr); });
    }
}
