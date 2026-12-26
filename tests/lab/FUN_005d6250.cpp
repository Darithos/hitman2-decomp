// Differential test: FUN_005d6250 (0x005D6250, __thiscall, one argument, RET 4) against the original code: `mov eax,[ecx] ; mov ecx,[eax] ; mov eax,[esp+4] ; mov [eax],ecx ; ret 4`.
// this -> block holding a pointer to a second block; the output pointer a1 is a third block, OR aliases `this` (a1 = this: the store overwrites [this] after both reads) or the pointed-to block
// (a1 = p: the store overwrites [p]). EAX = a1 is compared in full; the post-state of all blocks is compared.
#include "lab.h"
#include "../../src/engine/FUN_005d6250.cpp"

LAB_TEST(0x005D6250, 13, FUN_005d6250) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005D6250;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t p[0x20];
    alignas(16) uint8_t out[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(p, sizeof p);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, p, sizeof p);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0, p);
        uint32_t a1;
        switch (c.rng.below(4)) {
            case 0: a1 = (uint32_t)(uintptr_t)self; break;
            case 1: a1 = (uint32_t)(uintptr_t)p; break;
            default: a1 = (uint32_t)(uintptr_t)(out + (c.rng.u32() & 0x10)); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005d6250(self, nullptr, a1); });
    }
}
