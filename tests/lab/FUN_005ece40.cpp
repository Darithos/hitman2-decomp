// Differential test: FUN_005ece40 (0x005ECE40, __thiscall, no stack args, plain RET) against the original code. 0x005A1407 (sprintf, __cdecl variadic: buf, format, i) is mocked: it logs
// the format address and i (not the stack buffer's address) and writes a scripted string of 0..30 non-zero bytes + NUL into the buffer, so the appends start at a varying position.
// this (0x8500 bytes): group count +0x8065 (-1..4), per group record (+0x8071 + 0x110*i) an entry count (-1..20) and entry types 0..4. Globals: the byte 0x006A537C and the string
// fragments 0x0069CD9C..0x0069CDC7 (declared as one 0x2C block, randomised). EAX (the count as last read) compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005ece40.cpp"

namespace {
uint32_t __cdecl kce40_Sprintf(char* buf, uint32_t fmt, uint32_t i) {
    lab::rec(0x005A1407, nullptr, fmt, i);
    const uint32_t n = lab::ret32() % 31;
    for (uint32_t k = 0; k < n; ++k) buf[k] = (char)(1 + lab::ret32() % 255);
    buf[n] = 0;
    return n;
}
}

LAB_TEST(0x005ECE40, 340, FUN_005ece40) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x005ECE40;
    lab::CallMocks cm;
    cm.mock(0x005A1407, (void*)&kce40_Sprintf);
    cm.sites({0x005ECE94});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x8500];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x0069CD9C, 0x2C);
    sc.global(0x006A537C, 1);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        const int32_t cnt = (int32_t)(c.rng.u32() % 6) - 1;
        lab::put32(self, 0x8065, (uint32_t)cnt);
        for (int g = 0; g < 4; ++g) {
            uint8_t* rec = self + 0x8071 + 0x110 * g;
            const int32_t n = (int32_t)(c.rng.u32() % 22) - 1;
            lab::put32(rec, 0, (uint32_t)n);
            for (int j = 0; j < 20; ++j) lab::put32(rec, 0xC + 8 * j, c.rng.u32() % 5);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr); }, [&] { return h2::impl::FUN_005ece40(self, nullptr); });
    }
}
