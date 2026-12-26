// Differential test: FUN_005c9fa0 (0x005C9FA0) against the original code (__thiscall, no stack argument, plain RET). The tag bits (31:30) of the header word at +4 are driven through all four
// values; the result is a pointer (this+8 or this+[this+8]), compared in full (no dereference).
#include "lab.h"
#include "../../src/engine/FUN_005c9fa0.cpp"

LAB_TEST(0x005C9FA0, 39, FUN_005c9fa0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C9FA0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t tags[4] = {0u, 0x40000000u, 0x80000000u, 0xC0000000u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::put32(self, 4, (lab::get32(self, 4) & 0x3FFFFFFFu) | tags[c.rng.below(4)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c9fa0(self, nullptr); });
    }
}
