// Differential test: FUN_00490ac0 (0x00490AC0), RET 4 (a1), ECX never read. Pool of four objects P[0..3] (vtable with the NAKED pass-through mock of slot 115 at dword 0, field +0x54 = another pool
// object or 0). Direct callees mocked: 0x004347F0 (returns 0 for ECX = 0, else a random 0/1; sites 0x00490AE2, 0x00490B24), 0x005BB070 (returns a pool object; site 0x00490B1B). The slot 115 mock logs
// the entry EAX and sometimes returns it unchanged / with only AL replaced / random, so a missing EAX preload (EAX = vtable pointer or the last 0x004347F0 result) fails the log. The alignment
// filler at 0x00490AEB..0x00490AF0 is executed by the original only.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00490ac0.cpp"

namespace {
uint8_t g_P[4][0x100];
uint32_t __cdecl ssf0AC0_H(uint32_t slot, uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(slot, self, a, eaxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return (lab::ret32() & 0xFFFFFF00u);                         // AL = 0, junk above
        default: return lab::ret32();
    }
}
__declspec(naked) void ssf0AC0_M115() { __asm { push dword ptr [esp + 4]
                                               push ecx
                                               push eax
                                               push 115
                                               call ssf0AC0_H
                                               add  esp, 16
                                               ret  4 } }
uint32_t __fastcall ssf0AC0_47F0(void* self, void*) {
    lab::rec(0x004347F0, self);
    const uint32_t r = lab::ret32();
    return self == nullptr ? 0u : (r & 1u);
}
void* __fastcall ssf0AC0_BB070(void* self, void*) {
    lab::rec(0x005BB070, self);
    return g_P[lab::ret32() % 4];
}
} // namespace

LAB_TEST(0x00490AC0, 123, FUN_00490ac0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00490AC0;
    lab::CallMocks cm;
    cm.mock(0x004347F0, (void*)&ssf0AC0_47F0);
    cm.mock(0x005BB070, (void*)&ssf0AC0_BB070);
    cm.sites({0x00490AE2, 0x00490B1B, 0x00490B24});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(115, (void*)&ssf0AC0_M115);
    lab::Scene sc;
    for (auto& p : g_P) sc.add(p, sizeof p);
    for (int i = 0; i < 6000; ++i) {
        for (auto& p : g_P) {
            lab::fill(c.rng, p, sizeof p);
            lab::putp(p, 0, vt.slot);
            lab::putp(p, 0x54, c.rng.below(4) == 0 ? nullptr : (void*)g_P[c.rng.below(4)]);
        }
        void* const a1 = c.rng.below(8) == 0 ? nullptr : (void*)g_P[c.rng.below(4)];
        void* const ecx = (void*)(uintptr_t)c.rng.u32();                    // ECX is never read: any value
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecx, a1); }, [&] { return (uint32_t)(uintptr_t)h2::impl::FUN_00490ac0(ecx, nullptr, a1); });
    }
}
