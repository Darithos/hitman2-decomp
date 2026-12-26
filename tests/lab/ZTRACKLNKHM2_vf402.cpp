// Differential test: ZTRACKLNKHM2_vf402 (0x005096A0) against the original code (set1). The ORIGINAL is called through an asm helper that also checks the ESP balance
// of its `ret`; EAX is compared in full (uint32_t).
#include "lab.h"
#include "../../src/engine/ZTRACKLNKHM2_vf402.cpp"

namespace {
// Calls the ORIGINAL (or a thunk to it) with `this` in ECX and ONE dword pushed; reports how far ESP moved (0 = balanced, i.e. `ret 4` pops it).
__declspec(noinline) uint32_t callO1(const void* fn, void* self, uint32_t a, uint32_t* espDelta) {
    uint32_t r, d;
    __asm {
        mov ecx, self
        mov edx, fn
        mov eax, a
        mov ebx, esp
        push eax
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

LAB_TEST(0x005096A0, 13, ZTRACKLNKHM2_vf402) {
    alignas(16) uint8_t self[0x7B1];
    lab::Scene sc;
    sc.add(self, sizeof self);
    uint32_t espD = 0;
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = (i % 5 == 0) ? kSpec[c.rng.below(6)] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(),
                  [&] { uint32_t d; const uint32_t r = callO1((const void*)0x005096A0, self, v, &d); espD |= d; return r; },
                  [&] { return h2::impl::ZTRACKLNKHM2_vf402(self, nullptr, v); });
    }
    c.eq32(0, espD, "original ESP balance (ret 4)");
}
