// Differential test: ZHITMAN2_vf372 (0x0051F360) against the original code: writes 1.0f three times through the pointer argument and returns that pointer in EAX.
//   `this` is junk (never read). The output pointer is driven to every offset (also unaligned) of two blocks, including aliasing with the object block, so the memory compare
//   shows exactly which bytes were written; the full EAX (= the argument) is compared.
#include "lab.h"
#include "../../src/player/ZHITMAN2_vf372.cpp"

LAB_TEST(0x0051F360, 20, ZHITMAN2_vf372) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0051F360;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t out[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        uint8_t* a1;
        switch (c.rng.below(4)) {
            case 0: a1 = out + c.rng.below(sizeof out - 12 + 1); break;           // any offset, aligned or not
            case 1: a1 = self + c.rng.below(sizeof self - 12 + 1); break;         // aliasing the object block
            case 2: a1 = out; break;
            default: a1 = out + (sizeof out - 12); break;                         // last three dwords
        }
        void* thisv = (i & 1) ? (void*)self : (void*)(uintptr_t)c.rng.u32();      // `this` (ECX) is never read
        lab::Both(c, sc, c.rng.u32(), [&] { return original(thisv, a1); }, [&] { return h2::impl::ZHITMAN2_vf372(thisv, nullptr, a1); });
    }
}
