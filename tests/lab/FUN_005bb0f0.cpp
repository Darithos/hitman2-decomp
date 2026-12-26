// Differential test: FUN_005bb0f0 (0x005BB0F0): handle = word[this+0x5C]; 0 -> EAX = 0, else mgr.vf23(handle) with mgr = [[[0x006643D8]]+0x98]+4 (global fixture g_pSysInterface, sysif.h).
// Slot 23 (+0x5C) of the manager is a NAKED RET 4 pass-through mock: it logs ECX, EDX (the vtable pointer), the stack argument and the EAX it is entered with (= the handle, zero-extended),
// and returns that entry EAX unchanged half of the time (a callee that writes no EAX), else a random full EAX. The word is 0 about a quarter of the time, 0xFFFF / 1 now and then (a word
// compare: junk above bit 15 must not matter).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_005bb0f0.cpp"

namespace {
uint32_t __cdecl H23(void* ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    lab::rec(23, ecxv, eaxIn, edxv, a1);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M23() {
    __asm {
        push dword ptr [esp + 4]
        push edx
        push eax
        push ecx
        call H23
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x005BB0F0, 38, FUN_005bb0f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BB0F0;
    lab::MockVT mvt;
    mvt.set(23, (void*)&M23);
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t mgr[0x40];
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
        const uint32_t sel = c.rng.below(8);
        if (sel < 2) { const uint16_t z = 0; memcpy(self + 0x5C, &z, 2); }
        else if (sel == 2) { const uint16_t z = 0xFFFF; memcpy(self + 0x5C, &z, 2); }
        else if (sel == 3) { const uint16_t z = 1; memcpy(self + 0x5C, &z, 2); }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005bb0f0(self, nullptr); });
    }
}
