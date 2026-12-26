// Differential test: FUN_005dd400 (0x005DD400, __thiscall, no stack argument, plain RET): EAX = (uint16)[this+6] & 0x1000 (`xor eax,eax ; mov ax,[ecx+6] ; and eax,0x1000`). Random words plus the
// bit-12 boundary values; the full EAX is compared and nothing may be written.
#include "lab.h"
#include "../../src/engine/FUN_005dd400.cpp"

LAB_TEST(0x005DD400, 12, FUN_005dd400) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DD400;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(4)) {
            case 0: self[6] = 0; self[7] = 0x10; break;
            case 1: self[6] = 0xFF; self[7] = 0xEF; break;
            case 2: self[6] = 0; self[7] = 0; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dd400(self, nullptr); });
    }
}
