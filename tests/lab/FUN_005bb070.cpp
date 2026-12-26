// Differential test: FUN_005bb070 (0x005BB070): record address = m.vf19() + word[this+0x5E] * 0x70 - 0x70, 0 when the word is 0. Global fixture g_pSysInterface (sysif.h): the chain is
// [[0x006643D8]] -> [+0x98] -> [+4] = the manager object `mgr`, whose slot 19 is a NAKED pass-through mock (plain RET, no stack argument): it logs ECX, the EAX it is entered with (the original
// enters with EAX = the vtable pointer) and EDX, and returns that entry EAX unchanged a third of the time (a callee that writes no EAX), else a random full EAX. It also changes the word at
// this+0x5E now and then (the original RE-READS it after the call). The word is 0 about a quarter of the time (nothing is called then).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005bb070.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t __cdecl H19(void* ecxv, uint32_t eaxIn, uint32_t edxv) {
    lab::rec(19, ecxv, eaxIn, edxv);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) { const uint16_t w = (uint16_t)lab::ret32(); memcpy(g_self + 0x5E, &w, 2); }
    if ((r & 0x30) == 0x10) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M19() {
    __asm {
        push edx
        push eax
        push ecx
        call H19
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x005BB070, 48, FUN_005bb070) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BB070;
    lab::MockVT mvt;
    mvt.set(19, (void*)&M19);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t mgr[0x40];
    g_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        sys.fill(c.rng);
        lab::putp(mgr, 0, mvt.slot);
        lab::putp(sys.engine, 4, mgr);
        if (c.rng.below(4) == 0) { const uint16_t z = 0; memcpy(self + 0x5E, &z, 2); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005bb070(self, nullptr); });
    }
}
