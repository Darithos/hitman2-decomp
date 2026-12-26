// Differential test: FUN_005971f0 (0x005971F0): `mov eax,[ecx+0x4F] ; test eax,eax ; setnz al ; ret`. No call, no global. The field at the odd offset 0x4F is driven through zero,
// a value that is non-zero only in its upper bytes (a byte test would call it zero), one that is non-zero only in its low byte and random values; the FULL EAX (upper bytes = the
// field's) is compared against the original typed as returning uint32_t.
#include "lab.h"
#include "../../src/engine/FUN_005971f0.cpp"

LAB_TEST(0x005971F0, 9, FUN_005971f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005971F0;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (i & 7) {
            case 0: lab::put32(self, 0x4F, 0); break;
            case 1: lab::put32(self, 0x4F, 0x00000100u); break;
            case 2: lab::put32(self, 0x4F, 0xFF000000u); break;
            case 3: lab::put32(self, 0x4F, 0x000000FFu); break;
            case 4: lab::put32(self, 0x4F, 1); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005971f0(self, nullptr); });
    }
}
