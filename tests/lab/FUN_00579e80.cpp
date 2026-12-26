// Differential test: FUN_00579e80 (0x00579E80) against the original code. __thiscall without stack arguments, plain RET, EAX = this. No calls, no globals. The 0xBD-byte object is filled with random bytes
// (all of the written fields, including the unaligned ones, are compared through the post-state of the whole block). The `cmp edx,esi ; jz` path (this+0xAD == the address of the original's own stack slot)
// cannot be driven (it would make the object overlap the original's stack frame): reported as a cov_waiver.
#include "lab.h"
#include "../../src/engine/FUN_00579e80.cpp"

LAB_TEST(0x00579E80, 82, FUN_00579e80) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00579E80;
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00579e80(self, nullptr); });
    }
}
