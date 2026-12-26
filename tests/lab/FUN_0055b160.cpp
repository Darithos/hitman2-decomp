// Differential test: FUN_0055b160 (0x0055B160, __thiscall, seven stack arguments, RET 0x1C) against the original code. Global g_pSysInterface (lab::SysIf). 0x00424330 (seven sites, thiscall RET 4 on
// the engine block) is a NAKED pass-through mock: it logs ECX, the argument and its entry EAX and returns that EAX unchanged / with only AL replaced / random, so the EAX preload of the original
// (a1, the system pointer, the previous result, a4, the system pointer, the previous result, a7) must be reproduced exactly (a missing preload fails the log and the stored results). The seven
// stored pointers (post-state) and the returned seventh result (full EAX) are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0055b160.cpp"

namespace {
uint32_t rf_PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: { const uint32_t x = lab::ret32(); return (eaxIn & 0xFFFFFF00u) | (x & 0xFFu); }
        default: return lab::ret32();
    }
}
uint32_t __cdecl rf_H4330(uint32_t eaxIn, void* self, uint32_t a) { lab::rec(0x00424330, self, a, eaxIn); return rf_PartialEax(eaxIn); }
__declspec(naked) void rf_M4330() {             // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call rf_H4330
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0055B160, 201, FUN_0055b160) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0055B160;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&rf_M4330);
    cm.sites({0x0055B174, 0x0055B18F, 0x0055B1AB, 0x0055B1C7, 0x0055B1E2, 0x0055B1FE, 0x0055B21A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x2700];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32(), a7 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5, a6, a7); }, [&] { return h2::impl::FUN_0055b160(self, nullptr, a1, a2, a3, a4, a5, a6, a7); });
    }
}
