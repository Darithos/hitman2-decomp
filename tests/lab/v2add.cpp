// Differential test: v2add (0x005C39A0) against the original: dst += src for two floats (the second component adds in the reversed operand order). ECX = dst, EDX = src, no stack argument, plain RET, `void`. A true register convention, so both sides are entered from a small
// asm helper that sets EAX / ECX / EDX, calls, then reads EAX and the x87 status word (FNCLEX first, so the sticky exception bits are comparable). EAX is compared in full against a chosen
// entry value: the original never writes EAX, so the compiled reimplementation must leave EAX alone too (callers return right after the call). The status word goes into the call log; lab::Both checks that the x87 tag word (stack depth) is
// left as the original leaves it. Inputs: special floats (zeros, +-1, denormals, NaNs incl. signalling, infinities) and random bits; the two vectors are disjoint or overlap in one
// arena (same pointer, off-by-one-dword). Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "../../src/engine/v2add.cpp"

namespace {
struct Out { uint32_t eax; uint16_t fsw; uint16_t pad; };

__declspec(noinline) void Run0(uintptr_t f, uint32_t eaxIn, void* pc, void* pd, Out* o) {
    __asm {
        mov   esi, o
        mov   edi, f
        mov   ebx, eaxIn
        mov   ecx, pc
        mov   edx, pd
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

LAB_TEST(0x005C39A0, 16, v2add) {
    alignas(16) uint8_t arena[0x100];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 8000; ++i) {
        for (int k = 0; k < 0x100; k += 4) lab::put32(arena, k, lab::specialF32(c.rng));
        uint8_t* dst = Pick(c.rng, arena, 0x40);
        uint8_t* src = Pick(c.rng, arena, 0x60);
        const uint32_t k = c.rng.u32();
        Out oo = {}, mo = {};
        lab::Both(c, sc, c.rng.u32(), [&] { Run0(0x005C39A0, k, dst, src, &oo); return Finish(oo); },
                  [&] { Run0((uintptr_t)&h2::impl::v2add, k, dst, src, &mo); return Finish(mo); });
    }
}
