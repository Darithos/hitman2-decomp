// Differential test: FUN_0059f750 (0x0059F750, __thiscall, one stack argument (key: low word tested, full dword returned on the first exit), RET 4) against the original code.
// [this+0x93] (odd offset) points at 16 records of 0x15 bytes (word next at +0xE, flag byte at +0x14). The links only point forward (next > own index, or 0), so every walk
// and the outer loop end; flag bit 0 is set in about a fifth of the records.
// Mocks: 0x0059EBF0 (__thiscall RET 8, NAKED pass-through): logs ECX, the key's low word and the mode's low byte (the original pushes an uninitialised local whose
// low byte is the mode: the callee reads only that byte); with mode bit 0 clear it returns like the real one (entry EAX bits 16..31, AX = key), else a scripted index >= key
// (zero-extended). 0x0059B920 (__thiscall RET 12) at both sites: MockZ (accepts about half of the time).
// EAX: compared in full, except on the exit that returns 0x0059EBF0's partial result (the original's bits 16..31 there are its uninitialised stack local): there only AX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0059f750.cpp"

namespace {
bool f750_partial = false;
uint32_t f750_ax = 0;
uint32_t __cdecl f750_EbfH(uint32_t eaxIn, void* ecxIn, uint32_t key, uint32_t mode) {
    lab::rec(0x0059EBF0, ecxIn, key & 0xFFFFu, mode & 0xFFu);
    const uint32_t k = key & 0xFFFFu;
    if ((mode & 1u) == 0) {
        f750_partial = true;
        f750_ax = k;
        return (eaxIn & 0xFFFF0000u) | k;
    }
    f750_partial = false;
    return k + lab::ret32() % (16u - k);
}
__declspec(naked) void f750_Ebf() {          // __thiscall, 2 stack arguments, RET 8; keeps ECX / EDX like the real callee (the original reads [ECX+0x93] right after the call)
    __asm {
        push ecx
        push edx
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call f750_EbfH
        add  esp, 16
        pop  edx
        pop  ecx
        ret  8
    }
}
uint32_t f750_fix(uint32_t r) {
    if (f750_partial && (r & 0xFFFFu) == f750_ax) return r & 0xFFFFu;
    return r;
}
} // namespace

LAB_TEST(0x0059F750, 469, FUN_0059f750) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0059F750;
    lab::CallMocks cm;
    cm.mock(0x0059EBF0, (void*)&f750_Ebf);
    cm.mock(0x0059B920, (void*)&lab::MockZ<0x0059B920, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0059F781, 0x0059F822, 0x0059F8C8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];
    alignas(16) uint8_t pool[16 * 0x15 + 8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, pool, sizeof pool);
        lab::putp(self, 0x93, pool);
        const unsigned zeroPct = 5 + c.rng.below(40);
        const unsigned flagPct = 5 + c.rng.below(30);
        for (unsigned r = 0; r < 16; ++r) {
            uint16_t nx = 0;
            if (r < 15 && c.rng.below(100) >= zeroPct) nx = (uint16_t)(r + 1 + (c.rng.below(3) == 0 ? c.rng.below(15 - r) : 0));
            memcpy(pool + r * 0x15 + 0xE, &nx, 2);
            uint8_t& fl = pool[r * 0x15 + 0x14];
            fl = (uint8_t)((fl & 0xFE) | (c.rng.below(100) < flagPct ? 1 : 0));
        }
        uint32_t key = (c.rng.u32() & 0xFFFF0000u) | (1u + c.rng.below(15));
        if (c.rng.below(10) == 0) key &= 0xFFFF0000u;
        lab::Both(c, sc, c.rng.u32(), [&] { f750_partial = false; return f750_fix(original(self, key)); },
                  [&] { f750_partial = false; return f750_fix(h2::impl::FUN_0059f750(self, nullptr, key)); });
    }
}
