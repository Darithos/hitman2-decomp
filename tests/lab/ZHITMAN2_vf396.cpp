// Differential test: ZHITMAN2_vf396 (0x00520B30, thiscall without stack arguments, plain RET). The full EAX is compared: the result of the last call. Own slots 130 / 206 / 363 (one argument
// each, RET 4 in ZHITMAN2's vtable 0x00658B60) are NAKED mocks that log ECX, the argument and their entry EAX, and return the entry EAX unchanged, with only AL / AX replaced, or a new value:
// a call entered with the wrong EAX shows in the call log, the stored fields and the result.
#include "lab.h"
#include "../../src/player/ZHITMAN2_vf396.cpp"

namespace {
uint32_t g_out_520b30 = 0;
void __cdecl H_520b30(uint32_t slot, void* ecxIn, uint32_t eaxIn, uint32_t a) {
    lab::rec(slot, ecxIn, a, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: g_out_520b30 = eaxIn; break;
        case 1: g_out_520b30 = (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu); break;
        case 2: g_out_520b30 = (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu); break;
        default: g_out_520b30 = lab::ret32(); break;
    }
}
#define MOCK1_520B30(NAME, SLOT)              \
    __declspec(naked) void NAME() {           \
        __asm { push dword ptr [esp + 4] }    \
        __asm { push eax }                    \
        __asm { push ecx }                    \
        __asm { push SLOT }                   \
        __asm { call H_520b30 }               \
        __asm { add esp, 16 }                 \
        __asm { mov eax, dword ptr [g_out_520b30] } \
        __asm { ret 4 }                       \
    }
MOCK1_520B30(M130_520b30, 130)
MOCK1_520B30(M206_520b30, 206)
MOCK1_520B30(M363_520b30, 363)
} // namespace

LAB_TEST(0x00520B30, 1362, ZHITMAN2_vf396) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00520B30;
    alignas(16) static uint8_t self[0x1000];
    static lab::MockVT vt;
    vt.set(130, (void*)&M130_520b30);
    vt.set(206, (void*)&M206_520b30);
    vt.set(363, (void*)&M363_520b30);
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        if (i == 1000) c.traced = 3000;   // REDUCED single-step tracing: only the first 1,000 of 3,000 iterations are single-stepped (coverage, register check), the rest are plain compares; all 3,000 traced took 106 s of the host's 180 s watchdog (58 mocked calls per case). The function is straight-line: every traced case runs every instruction.
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHITMAN2_vf396(self, nullptr); });
    }
}
