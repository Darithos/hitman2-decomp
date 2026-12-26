// Differential test: FUN_0041a640 (0x0041A640, __thiscall, no stack args, plain RET): initialiser of a record at this. No calls, no globals. The block is filled with random bytes so
// every untouched byte is checked as well as every written one; EAX = this is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_0041a640.cpp"

LAB_TEST(0x0041A640, 78, FUN_0041a640) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041A640;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0041a640(self, nullptr); });
    }
}
