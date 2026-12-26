// Differential test: FUN_005c1830 (0x005C1830, true register convention: ECX = pointer to a string pointer, EDX = out1, stack arg = out2, RET 4) against the original code. A string hash that clears
// *out1 / *out2 and folds each character through 0x004C3ED0 (ECX = value, EDX = 8 / 9, plain RET, mocked at both call sites: it logs ECX and EDX and returns a scripted full EAX). The string has
// 0..9 characters (the empty string takes the early exit, EAX = 0), bytes include values >= 0x80 (movsx). out1 and out2 are separate dwords, once in a while the SAME dword (aliasing).
// EAX is compared in full (it is the LAST mock result), together with both out words.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005c1830.cpp"

namespace {
uint32_t __fastcall MRol(uint32_t a, uint32_t shift) {
    lab::rec(0x004C3ED0, nullptr, a, shift);
    return lab::ret32();
}
// ECX = s, EDX = out1, push out2, call, as the callers do
__declspec(noinline) uint32_t Drive(void* fn, void* ecxv, void* edxv, void* out2) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        push out2
        mov  ecx, ecxv
        mov  edx, edxv
        call ebx
        pop  ebx
        mov  r, eax
    }
    return r;
}
}

LAB_TEST(0x005C1830, 87, FUN_005c1830) {
    lab::CallMocks cm;
    cm.mock(0x004C3ED0, (void*)&MRol);
    cm.sites({0x005C185E, 0x005C1875});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t sp[0x10];       // the string pointer
    alignas(16) uint8_t str[0x20];
    alignas(16) uint8_t outs[0x10];
    lab::Scene sc;
    sc.add(sp, sizeof sp);
    sc.add(str, sizeof str);
    sc.add(outs, sizeof outs);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, sp, sizeof sp);
        lab::fill(c.rng, str, sizeof str);
        lab::fill(c.rng, outs, sizeof outs);
        const uint32_t len = (i % 7 == 0) ? 0u : c.rng.below(10);
        for (uint32_t k = 0; k < len; ++k) if (str[k] == 0) str[k] = 0x80 | (uint8_t)k;
        str[len] = 0;
        lab::putp(sp, 0, str);
        void* const o1 = outs;
        void* const o2 = (i % 11 == 0) ? (void*)outs : (void*)(outs + 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return Drive((void*)0x005C1830, sp, o1, o2); },
                  [&] { return Drive((void*)&h2::impl::FUN_005c1830, sp, o1, o2); });
    }
}
