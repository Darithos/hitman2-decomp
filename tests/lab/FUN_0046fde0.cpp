// Differential test: FUN_0046fde0 (0x0046FDE0, __thiscall, one stack argument, RET 4, x87) against the original code: *out = ftol(fabs((float)[this+0x35] * K1) * K2), EAX = out.
//   __ftol 0x005A145C (site 0x0046FDF1): NAKED mock, pops ST0 as a double, logs its exact bits (the FILD/FMUL/FABS/FMUL chain at the live precision), returns a scripted EAX k.
//   [this+0x35] is an unaligned int32: random, zero, +-1, INT_MIN, INT_MAX, small values, big values. `out` is a dword inside a second block (the stored k is compared there).
//   Compared: EAX (= out), the call log (ST0 bits), both blocks, the x87 tag word. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0046fde0.cpp"

namespace {
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    lab::rec(0x005A145Cu, nullptr, lo, hi);
    return lab::ret32();
}
__declspec(naked) void Mftol() {
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        push dword ptr [esp + 4]
        push dword ptr [esp + 4]
        call Hftol
        add  esp, 16
        ret
    }
}
} // namespace

LAB_TEST(0x0046FDE0, 33, FUN_0046fde0) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t*);
    const Fn original = (Fn)0x0046FDE0;
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x0046FDF1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60], outb[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outb, sizeof outb);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outb, sizeof outb);
        static const uint32_t k[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 100u, 0xFFFFFF9Cu, 1000000u, 0x3B9ACA00u};
        if (c.rng.below(3) == 0) lab::put32(self, 0x35, k[c.rng.below(sizeof k / sizeof k[0])]);
        int32_t* const out = (int32_t*)(outb + 4 * c.rng.below(8));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::FUN_0046fde0(self, nullptr, out); });
    }
}
