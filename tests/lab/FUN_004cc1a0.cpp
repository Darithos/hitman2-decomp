// Differential test: FUN_004cc1a0 (0x004CC1A0, __thiscall, key, RET 4) against the original code. The list object m = [this+0x72] is a mock object with a vtable: slot 18 (iterator init,
// writes the 12-byte frame) and slot 21 (iterator next: returns 0, a pointer to one of 4 element records, or sometimes returns WITHOUT writing EAX = the vtable pointer it was entered with).
// Both slots are naked pass-through mocks (entry EAX logged), so a missing preload in the reimplementation shows up in the call log. EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_004cc1a0.cpp"

namespace {
uint32_t __cdecl H18(uint32_t eaxIn, void* self, uint32_t* it) {
    lab::rec(18, self, eaxIn);
    it[0] = 0; it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint8_t g_recs[4][16];
uint32_t __cdecl H21(uint32_t eaxIn, void* self, uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2], eaxIn);
    it[0]++;
    const uint32_t x = lab::ret32();
    if (x % 5 == 0) return 0;
    if (x % 7 == 0) return eaxIn;
    return (uint32_t)(uintptr_t)&g_recs[x % 4][0];
}
__declspec(naked) void M18() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       call H18
                                       add  esp, 12
                                       ret  4 } }
__declspec(naked) void M21() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       call H21
                                       add  esp, 12
                                       ret  4 } }
} // namespace

LAB_TEST(0x004CC1A0, 79, FUN_004cc1a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004CC1A0;
    lab::MockVT vt;
    vt.set(18, (void*)&M18);
    vt.set(21, (void*)&M21);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t m[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(m, sizeof m);
    sc.add(&g_recs[0][0], sizeof g_recs);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, m, sizeof m);
        lab::fill(c.rng, &g_recs[0][0], sizeof g_recs);
        lab::putp(m, 0, vt.slot);
        if (c.rng.below(8) == 0) lab::put32(self, 0x72, 0);
        else lab::putp(self, 0x72, m);
        uint32_t key;
        switch (c.rng.below(4)) {
            case 0: key = lab::get32(&g_recs[c.rng.below(4)][0], 0); break;
            case 1: key = lab::get32(&g_recs[0][0], 0); break;
            default: key = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::FUN_004cc1a0(self, nullptr, key); });
    }
}
