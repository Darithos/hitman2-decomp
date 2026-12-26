// Differential test: FUN_005f36d0 (0x005F36D0) against the original code: `q = this.vf13() / (this.[0x10] >> 1)` (unsigned DIV, EDX = 0), compared with the field at this+0x63BA:
//   equal   -> EAX = (q & 0xFFFFFF00) (`xor al,al`), no store;
//   unequal -> *pOut = old * divisor (low 32 bits), this+0x63BA = q, EAX = (q & 0xFFFFFF00) | 1.
//  * slot 13 (call [vt+0x34], no stack argument) is a NAKED plain-RET mock: it logs ECX and its entry EAX (= the vtable pointer) and returns, by mode, its entry EAX unchanged, a scripted
//    dividend, or the entry EAX with only AL replaced; the dividend is scripted so that the test can build `old` = the expected quotient (the EQUAL path) in half of the cases;
//  * the divisor [this+0x10] >> 1 is never 0 (a divide fault cannot be driven); boundary values 2, 3, 0xFFFFFFFF are included (IMUL truncation, SHR);
//  * pOut is a separate block, or alias of this+0x63BA a quarter of the time (the store order shows).
#include "lab.h"
#include "../../src/engine/FUN_005f36d0.cpp"

namespace {
uint32_t g_mode = 0, g_dividend = 0;
uint32_t __cdecl H13(void* self, uint32_t eaxIn) {
    lab::rec(13, self, eaxIn);
    switch (g_mode) {
        case 0: return eaxIn;
        case 1: return g_dividend;
        default: return (eaxIn & 0xFFFFFF00u) | (g_dividend & 0xFFu);
    }
}
__declspec(naked) void M13() {
    __asm {
        push eax
        push ecx
        call H13
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x005F36D0, 57, FUN_005f36d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*);
    const Fn original = (Fn)0x005F36D0;
    lab::MockVT vt;
    vt.set(13, (void*)&M13);
    static uint8_t self[0x63D0];
    alignas(16) uint8_t outb[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outb, sizeof outb);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, 0x40);
        lab::fill(c.rng, self + 0x63A0, 0x30);
        lab::fill(c.rng, outb, sizeof outb);
        lab::putp(self, 0, vt.slot);
        static const uint32_t dv[] = {2u, 3u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x10000u, 0x1000u, 0x40u};
        uint32_t f10 = c.rng.below(3) == 0 ? dv[c.rng.below(7)] : (c.rng.u32() % 0x20000u) + 2u;
        lab::put32(self, 0x10, f10);
        const uint32_t divisor = f10 >> 1;
        g_mode = c.rng.below(3);
        g_dividend = c.rng.u32();
        const uint32_t dividend = g_mode == 0 ? (uint32_t)(uintptr_t)vt.slot : g_mode == 1 ? g_dividend : (((uint32_t)(uintptr_t)vt.slot & 0xFFFFFF00u) | (g_dividend & 0xFFu));
        if (c.rng.below(2) == 0) lab::put32(self, 0x63BA, dividend / divisor);        // the EQUAL path
        uint32_t* pOut = (uint32_t*)outb;
        if (c.rng.below(4) == 0) pOut = (uint32_t*)(self + 0x63BA);                    // aliases the field that is written next
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pOut); }, [&] { return h2::impl::FUN_005f36d0(self, nullptr, pOut); });
    }
}
