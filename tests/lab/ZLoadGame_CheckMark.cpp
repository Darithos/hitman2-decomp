// Differential test: ZLoadGame_CheckMark (0x005F12F0) against the original code.
// Both sides are called through asm helpers that also check that ESP is the same before and after the call (RET n). mov al,1 ; ret 4: full EAX vs EaxThunk, RET 4 balance.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/game/ZLoadGame_CheckMark.cpp"

namespace {
uint32_t g_espBad = 0;
double g_d = 0;
// Calls `fn` with ECX = self, EDX = vEdx and 0/1 stack argument; counts calls that leave ESP different from before the call (wrong RET n).
__declspec(noinline) uint32_t call0(const void* fn, void* self, uint32_t vEdx) {
    uint32_t r, espB, espA;
    __asm {
        mov espB, esp
        mov ecx, self
        mov edx, vEdx
        mov ebx, fn
        call ebx
        mov espA, esp
        mov r, eax
    }
    if (espA != espB) ++g_espBad;
    return r;
}
__declspec(noinline) uint32_t call1(const void* fn, void* self, uint32_t vEdx, uint32_t arg) {
    uint32_t r, espB, espA;
    __asm {
        mov espB, esp
        mov ecx, self
        mov edx, vEdx
        mov ebx, fn
        push arg
        call ebx
        mov espA, esp
        mov r, eax
    }
    if (espA != espB) ++g_espBad;
    return r;
}
// float getters: result ST0 popped into g_d (as double: exact for FILD of 32 bits and FLD of a float), EAX returned
__declspec(noinline) uint32_t callF(const void* fn, void* self, uint32_t vEdx) {
    uint32_t r, espB, espA;
    __asm {
        mov espB, esp
        mov ecx, self
        mov edx, vEdx
        mov ebx, fn
        call ebx
        mov espA, esp
        mov r, eax
        fstp qword ptr g_d
    }
    if (espA != espB) ++g_espBad;
    return r;
}
} // namespace

LAB_TEST(0x005F12F0, 5, ZLoadGame_CheckMark) {
    lab::EaxThunk th(0x005F12F0);
    const void* orig = th.code;
    const void* mine = (const void*)&h2::impl::ZLoadGame_CheckMark;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    g_espBad = 0;
    static const uint32_t sp[] = {0u, 1u, 0xFFFFFFFEu, 0xFFFFFFFFu, 0x80000000u, 0x80000001u, 0x7FFFFFFFu, 0x000000FFu, 0xFFFFFF00u, 0x12345678u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t junk = c.rng.u32();
        const uint32_t k = (i % 4 == 0) ? sp[(i / 4) % 10] : c.rng.u32();
        th.set(k);
        const uint32_t arg = (i % 2 == 0) ? sp[(i / 2) % 10] : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return call1(orig, self, junk, arg); }, [&] { return call1(mine, self, k, arg); });
    }
    if (g_espBad) c.fail("ESP imbalance in %u calls (wrong RET n)", (unsigned)g_espBad);
}
