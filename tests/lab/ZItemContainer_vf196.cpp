// Differential test: ZItemContainer_vf196 (0x004799D0) against the original code. Compares the full EAX (EAX = EDX = a random caller value on entry), the stack pointer after the call
// (the `ret n` pop count) and the post-state of the mock object.
#include "lab.h"
#include "../../src/items/ZItemContainer_vf196.cpp"

namespace {
uint32_t s_fn, s_self, s_arg, s_eaxIn, s_eaxOut, s_espBefore, s_espAfter;
uint64_t s_st0;
// Calls fn with ECX = self, EAX = EDX = eaxIn, one stack argument = arg; records EAX on return and the stack pointer before/after (a wrong `ret n` shows as a different delta).
void callIt() {
    __asm {
        mov s_espBefore, esp
        push s_arg
        mov ecx, s_self
        mov edx, s_eaxIn
        mov eax, s_eaxIn
        call dword ptr [s_fn]
        mov s_eaxOut, eax
        mov s_espAfter, esp
        mov esp, s_espBefore
    }
}
struct Res { uint32_t eax, delta, lo, hi; };
Res run(uint32_t fn, uint32_t self, uint32_t eaxIn, uint32_t arg) {
    s_fn = fn; s_self = self; s_eaxIn = eaxIn; s_arg = arg; s_st0 = 0;
    callIt();
    Res r; r.eax = s_eaxOut; r.delta = s_espAfter - s_espBefore; r.lo = (uint32_t)s_st0; r.hi = (uint32_t)(s_st0 >> 32);
    return r;
}
}

LAB_TEST(0x004799D0, 9, ZItemContainer_vf196) {
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (i % 5) { case 0: lab::put32(self, 0x08, 0); break; case 1: lab::put32(self, 0x08, 0xFFFFFFFFu); break; case 2: lab::put32(self, 0x08, 0x40); break; case 3: lab::put32(self, 0x08, 0xFFFFFFBFu); break; default: break; }
        const uint32_t eaxIn = c.rng.u32();
        const uint32_t arg = c.rng.u32();
        const uint32_t selfV = (uint32_t)(uintptr_t)self;
        sc.save();
        Res o{}, m{};
        lab::Orig(c, [&] { o = run(0x004799D0, selfV, eaxIn, arg); return 0; });
        sc.keepOrig();
        m = run((uint32_t)(uintptr_t)&h2::impl::ZItemContainer_vf196, selfV, eaxIn, arg);
        c.eq32(o.eax, m.eax, "EAX (full 32 bits)");
        c.eq32(o.delta, m.delta, "ESP after the call (ret n)");
        c.eq32(o.delta, 0u, "original pops its arguments exactly");
        c.eq32(o.eax, (eaxIn & 0xFFFFFF00u) | 1u, "EAX = caller EAX with AL=1");
        sc.compare(c, "post-state");
    }
}
