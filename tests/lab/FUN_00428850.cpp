// Differential test: FUN_00428850 (0x00428850, __thiscall, four stack arguments (head, lo, hi, kind), RET 0x10) against the original code. All of EAX compared.
// A chain of 1..3 pair blocks (0x40 bytes each: counters, n, capacity, link when n is odd, 0..6 (a, b) pairs of types 0..3). lo / hi / kind are built from a random
// pair of the chain to hit the exact match (last pair or not, n left 0 / 1 / >= 2, with and without a previous block), the front cut, the back cut and the split,
// or are random (no match: the null handler). head = 0 in a few cases.
// Mocks: 0x005A1EF0 (memmove, cdecl: logs the arguments and moves), 0x005B06D0 (__thiscall RET 8), 0x004286A0 (__thiscall RET 0x14, random EAX), and the null handler
// global 0x006A8C88 (declared; always a NAKED mock that logs its entry EAX (the original enters it with EAX = its own address)). The INT3 path is not driven.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428850.cpp"

namespace {
alignas(16) uint8_t f850_self[0x10];
alignas(16) uint8_t f850_blk[3][0x40];
void __cdecl f850_HH(uint32_t eaxIn) { lab::rec(0x006A8C88, nullptr, eaxIn); }
__declspec(naked) void f850_Handler() {
    __asm {
        push eax
        call f850_HH
        add  esp, 4
        mov  eax, 0x12345678
        ret
    }
}
uint32_t __cdecl f850_Move(void* d, const void* s, uint32_t n) {
    lab::rec(0x005A1EF0, nullptr, d, s, n);
    memmove(d, s, n);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00428850, 484, FUN_00428850) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00428850;
    lab::CallMocks cm;
    cm.mock(0x005A1EF0, (void*)&f850_Move);
    cm.mock(0x005B06D0, (void*)&lab::MockU32<0x005B06D0, uint32_t, uint32_t>::fn);
    cm.mock(0x004286A0, (void*)&lab::MockU32<0x004286A0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00428955, 0x004289BA, 0x00428A16});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(f850_self, sizeof f850_self);
    sc.add(f850_blk, sizeof f850_blk);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, f850_self, sizeof f850_self);
        lab::fill(c.rng, f850_blk, sizeof f850_blk);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (uint32_t)(uintptr_t)&f850_Handler);
        const unsigned nb = 1 + c.rng.below(3);
        std::vector<uint32_t> pairs;                      // addresses of the pairs
        for (unsigned k = 0; k < nb; ++k) {
            uint8_t* b = f850_blk[k];
            const bool link = k + 1 < nb;
            unsigned np = c.rng.below(7);
            if (c.rng.below(4) == 0) np = c.rng.below(2);
            uint32_t at = 0xC;
            if (link) { lab::putp(b, at, f850_blk[k + 1]); at += 4; }
            for (unsigned q = 0; q < np; ++q) {
                const uint32_t t = c.rng.below(4);
                const uint32_t a = 0x1000u + (c.rng.below(0x200) << 3);
                const uint32_t e = a + (c.rng.below(40) << 3);
                lab::put32(b, at, a | t);
                lab::put32(b, at + 4, e | t);
                pairs.push_back((uint32_t)(uintptr_t)(b + at));
                at += 8;
            }
            b[8] = (uint8_t)(2 * np + (link ? 1 : 0));
            b[9] = (uint8_t)(b[8] + c.rng.below(8));
        }
        uint32_t lo = c.rng.u32(), hi = c.rng.u32(), kind = c.rng.below(8);
        const unsigned mode = c.rng.below(10);
        if (!pairs.empty() && mode < 9) {
            const uint32_t pa = pairs[c.rng.below((uint32_t)pairs.size())];
            const uint32_t a = lab::get32((void*)(uintptr_t)pa, 0), b = lab::get32((void*)(uintptr_t)pa, 4);
            kind = a & 7u;
            const uint32_t A = a & ~7u, B = b & ~7u;
            const uint32_t sub = mode % 4;
            lo = A; hi = B;
            if (sub == 1 && B > A) hi = B - 8 * (1 + c.rng.below((B - A) / 8));
            else if (sub == 2 && B > A) lo = A + 8 * (1 + c.rng.below((B - A) / 8));
            else if (sub == 3 && B > A + 16) { lo = A + 8 * (1 + c.rng.below((B - A) / 16)); hi = B - 8 * (1 + c.rng.below((B - A) / 16)); }
            if (c.rng.coin()) lo |= c.rng.below(8) & kind;
            if (c.rng.coin()) hi |= c.rng.below(8) & kind;
        }
        uint32_t head = (uint32_t)(uintptr_t)f850_blk[0];
        if (c.rng.below(30) == 0) head = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(f850_self, head, lo, hi, kind); },
                  [&] { return h2::impl::FUN_00428850(f850_self, nullptr, head, lo, hi, kind); });
    }
}
