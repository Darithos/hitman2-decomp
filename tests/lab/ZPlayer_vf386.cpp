// Differential test: ZPlayer_vf386 (0x0045F5D0) against the original code (idx). The ORIGINAL is called through an asm helper that also checks the ESP balance
// of its `ret`; EAX is compared in full (uint32_t).
#include "lab.h"
#include "../../src/player/ZPlayer_vf386.cpp"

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

LAB_TEST(0x0045F5D0, 14, ZPlayer_vf386) {
    alignas(16) uint8_t self[0x1000];
    lab::Scene sc;
    sc.add(self, sizeof self);
    uint32_t espD = 0;
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t idx = c.rng.below(24);                                            // in range
        switch (c.rng.below(4)) {
        case 1: idx = 0u - (1u + c.rng.below(0x100)); break;                       // negative index (still inside the block)
        case 2: idx = 0x40000000u + c.rng.below(24); break;                        // index*4 wraps modulo 2^32
        case 3: idx = 0xC0000000u + c.rng.below(24); break;                        // wraps too
        default: break;
        }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { uint32_t d; const uint32_t r = callO1((const void*)0x0045F5D0, self, idx, &d); espD |= d; return r; },
                  [&] { return h2::impl::ZPlayer_vf386(self, nullptr, idx); });
    }
    c.eq32(0, espD, "original ESP balance (ret 4)");
}
