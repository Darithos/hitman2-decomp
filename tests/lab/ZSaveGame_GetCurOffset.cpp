// Differential test: ZSaveGame_GetCurOffset (0x0042B150) against the original code (get2). The ORIGINAL is called through an asm helper that also checks the ESP balance
// of its `ret`; EAX is compared in full (uint32_t).
#include "lab.h"
#include "../../src/game/ZSaveGame_GetCurOffset.cpp"

namespace {
// Calls the ORIGINAL (or a thunk to it) with `this` in ECX and NO stack arguments; reports how far ESP moved (0 = balanced, i.e. `ret` pops nothing).
__declspec(noinline) uint32_t callO0(const void* fn, void* self, uint32_t* espDelta) {
    uint32_t r, d;
    __asm {
        mov ecx, self
        mov edx, fn
        mov ebx, esp
        call edx
        mov edx, esp
        mov esp, ebx
        sub ebx, edx
        mov r, eax
        mov d, ebx
    }
    *espDelta = d;
    return r;
}
static const uint32_t kSpec[6] = {0u, 0xFFFFFFFFu, 0x80000000u, 0x100u, 0xFFu, 1u};
} // namespace

LAB_TEST(0x0042B150, 7, ZSaveGame_GetCurOffset) {
    alignas(16) uint8_t self[0x18];
    alignas(16) uint8_t innerA[0x14];
    alignas(16) uint8_t innerB[0x14];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(innerA, sizeof innerA);
    sc.add(innerB, sizeof innerB);
    uint32_t espD = 0;
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, innerA, sizeof innerA);
        lab::fill(c.rng, innerB, sizeof innerB);
        lab::putp(self, 0xC, c.rng.coin() ? innerA : innerB);
        if (i % 5 == 0) lab::put32(innerA, 0x8, kSpec[c.rng.below(6)]);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { uint32_t d; const uint32_t r = callO0((const void*)0x0042B150, self, &d); espD |= d; return r; },
                  [&] { return h2::impl::ZSaveGame_GetCurOffset(self, nullptr); });
    }
    c.eq32(0, espD, "original ESP balance (ret, no pop)");
}
