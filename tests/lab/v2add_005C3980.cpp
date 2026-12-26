// Differential test: v2add_005C3980 (0x005C3980) against the original: dst = a + b for two floats, ECX = dst, EDX = a, one stack argument b (RET 4), EAX = b. A true register convention, so both
// sides are entered from a small asm helper that sets EAX / ECX / EDX and the stack argument, then reads EAX and the x87 status word (FNCLEX first, so the sticky exception bits are comparable).
// The status word goes into the call log (same FPU instruction sequence => same TOP, flags and condition codes); the x87 tag word is checked by lab::Both. Inputs: special floats (zeros, +-1,
// denormals, NaNs incl. signalling, infinities) and random bits; dst / a / b are disjoint or overlap in one arena (dst == a, dst == b, a == b, off-by-one-dword). Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "../../src/engine/v2add_005C3980.cpp"

namespace {
struct Out { uint32_t eax; uint16_t fsw; uint16_t pad; };

__declspec(noinline) void Run1(uintptr_t f, uint32_t eaxIn, void* pc, void* pd, uint32_t a1, Out* o) {
    __asm {
        mov   esi, o
        mov   edi, f
        mov   ebx, eaxIn
        mov   ecx, pc
        mov   edx, pd
        mov   eax, a1
        push  eax
        mov   eax, ebx
        fnclex
        call  edi
        mov   [esi], eax
        fnstsw ax
        mov   [esi + 4], ax
    }
}
uint32_t Finish(const Out& o) {
    lab::g_env.log.push_back(o.fsw);
    return o.eax;
}
uint8_t* Pick(lab::Rng& r, uint8_t* arena, uint32_t home) { return r.below(3) == 0 ? arena + 4 * r.below(10) : arena + home; }
} // namespace

LAB_TEST(0x005C3980, 22, v2add_005C3980) {
    alignas(16) uint8_t arena[0x100];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 8000; ++i) {
        for (int k = 0; k < 0x100; k += 4) lab::put32(arena, k, lab::specialF32(c.rng));
        void* dst = Pick(c.rng, arena, 0x40);
        void* a = Pick(c.rng, arena, 0x60);
        void* b = Pick(c.rng, arena, 0x80);
        const uint32_t k = c.rng.u32();
        Out oo = {}, mo = {};
        lab::Both(c, sc, c.rng.u32(), [&] { Run1(0x005C3980, k, dst, a, (uint32_t)(uintptr_t)b, &oo); return Finish(oo); },
                  [&] { Run1((uintptr_t)&h2::impl::v2add_005C3980, k, dst, a, (uint32_t)(uintptr_t)b, &mo); return Finish(mo); });
    }
}
