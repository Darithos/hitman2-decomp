// Differential test: FUN_005dec60 (0x005DEC60, plain RET) against the original code: `mov eax,[ecx+4] ; mov eax,[eax+0x14] ; ret`. The full EAX (a dword read) is compared; this+4 points at a
// random block.
#include "lab.h"
#include "../../src/engine/FUN_005dec60.cpp"

LAB_TEST(0x005DEC60, 7, FUN_005dec60) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DEC60;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t list[2][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& l : list) sc.add(l, sizeof l);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& l : list) lab::fill(c.rng, l, sizeof l);
        lab::putp(self, 4, list[c.rng.u32() & 1]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dec60(self, nullptr); });
    }
}
