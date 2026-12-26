// Differential test: FUN_005dd3f0 (0x005DD3F0, __thiscall, no stack argument, plain RET): EAX = (uint16)[this+6] & 0x8000 (`xor eax,eax ; mov ax,[ecx+6] ; and eax,0x8000`). Random words plus the
// bit-15 boundary values; the full EAX is compared and nothing may be written.
#include "lab.h"
#include "../../src/engine/FUN_005dd3f0.cpp"

LAB_TEST(0x005DD3F0, 12, FUN_005dd3f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DD3F0;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(4)) {
            case 0: self[6] = 0; self[7] = 0x80; break;
            case 1: self[6] = 0xFF; self[7] = 0x7F; break;
            case 2: self[6] = 0; self[7] = 0; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dd3f0(self, nullptr); });
    }
}
