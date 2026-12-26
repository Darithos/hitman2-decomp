// Differential test: CSaveInv_dtor_CSaveInv (0x00552AB0, __thiscall, no stack argument, plain RET) against the original code. Global g_pSysInterface (0x006A8C64) through the sysif fixture (engine
// object at +0x98). Direct call mocked: 0x00422260 (ignores ECX, returns the manager mock object) at 0x00552ABE. Manager slot 23 (vtable offset 0x5C) is a NAKED mock with three stack arguments
// (RET 0xC): it logs ECX and the three arguments and returns its entry EAX / only AL replaced / a random value, so the 4th call's EAX preload (EAX = this[4]) is checked by comparing the full
// EAX against the original. The first three calls' entry EAX is not logged (the original leaves it undefined there). this[0] (the stored manager) and all reads of this[1..4] are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CSaveInv_dtor_CSaveInv.cpp"

namespace {
uint32_t __cdecl HSI_Slot23(uint32_t eaxIn, void* ecx, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(23, ecx, a, b, c3);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MSI_Slot23() { __asm { push dword ptr [esp + 12]
                                             push dword ptr [esp + 12]
                                             push dword ptr [esp + 12]
                                             push ecx
                                             push eax
                                             call HSI_Slot23
                                             add  esp, 20
                                             ret  12 } }
} // namespace

LAB_TEST(0x00552AB0, 95, CSaveInv_dtor_CSaveInv) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00552AB0;
    lab::MockVT vt;
    vt.set(23, (void*)&MSI_Slot23);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t mgr[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mgr, sizeof mgr);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x00422260, (void*)&lab::MockPtr<0x00422260>::fn);
    cm.sites({0x00552ABE});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_retPtrs = {mgr};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mgr, sizeof mgr);
        sys.fill(c.rng);
        lab::putp(mgr, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CSaveInv_dtor_CSaveInv(self, nullptr); });
    }
}
