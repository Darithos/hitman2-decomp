// Differential test: FUN_005b7470 (0x005B7470, 62 bytes, ECX passed through, one stack argument, RET 4) against the original code.
// 0x005B7580 is mocked at its site 0x005B7475 (thiscall, one argument, RET 4): it logs ECX and the name and returns 0 one time in four, else the entry block E.
// [E+4] always has bit 31 set (bit 30 set / clear at random, the other bits random); [E+0x10] is an index 0..7 when bit 30 is set (random otherwise).
// NOT driven: [E+4] >= 0, where the original reads page 0 (`xor eax,eax ; mov eax,[eax]` at 0x005B74A1..0x005B74A5) and faults: cov_waiver.
// EAX compared in full. Size 62 checked against the exe bytes with capstone: `ret 4` at 0x005B74AB ends at 0x005B74AE (padding after it).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b7470.cpp"

namespace {
alignas(16) uint8_t F5B7470_e[0x40];
uint32_t __fastcall F5B7470_Find(void* self, void*, uint32_t name) {
    lab::rec(0x005B7580, self, name);
    return (lab::ret32() % 4 == 0) ? 0u : (uint32_t)(uintptr_t)F5B7470_e;
}
__declspec(noinline) uint32_t F5B7470_Drive(void* fn, uint32_t ecxv, uint32_t name) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        push name
        mov  ecx, ecxv
        call ebx
        pop  ebx
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x005B7470, 62, FUN_005b7470) {
    lab::CallMocks cm;
    cm.mock(0x005B7580, (void*)&F5B7470_Find);
    cm.sites({0x005B7475});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(F5B7470_e, sizeof F5B7470_e);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, F5B7470_e, sizeof F5B7470_e);
        const uint32_t f = lab::get32(F5B7470_e, 4) | 0x80000000u;
        const bool b30 = c.rng.below(2) == 0;
        lab::put32(F5B7470_e, 4, b30 ? (f | 0x40000000u) : (f & ~0x40000000u));
        if (b30) lab::put32(F5B7470_e, 0x10, c.rng.below(8));
        const uint32_t ecxv = c.rng.u32(), name = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return F5B7470_Drive((void*)0x005B7470, ecxv, name); },
                  [&] { return F5B7470_Drive((void*)&h2::impl::FUN_005b7470, ecxv, name); });
    }
}
