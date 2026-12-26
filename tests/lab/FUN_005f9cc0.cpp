// Differential test: FUN_005f9cc0 (0x005F9CC0) against the original code (__thiscall, one stack argument, RET 4; EAX = [this+0x8031] + [obj+4], or 0 for a null obj). The null argument is
// driven about a quarter of the time. No calls, no writes.
#include "lab.h"
#include "../../src/engine/FUN_005f9cc0.cpp"

LAB_TEST(0x005F9CC0, 25, FUN_005f9cc0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005F9CC0;
    static uint8_t self[0x8040];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self + 0x8000, 0x40);
        lab::fill(c.rng, obj, sizeof obj);
        void* const arg = (c.rng.below(4) == 0) ? nullptr : static_cast<void*>(obj);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005f9cc0(self, nullptr, arg); });
    }
}
