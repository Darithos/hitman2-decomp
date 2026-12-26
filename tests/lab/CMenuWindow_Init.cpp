// Differential test: CMenuWindow_Init (0x0054BD70, __thiscall, two unread stack arguments, RET 8) against the original code. g_pSysInterface = SysIf with [sys+0x189C] -> a manager
// block (null a quarter of the time) whose slot 25 (1 arg, RET 4) and slot 24 (2 args, RET 8) are naked pass-throughs returning their entry EAX (the sys pointer / the previous
// result / [this+0x86]: all deterministic) / partial / random. 0x00619070 (cdecl strcmpi) is zero a third of the time; 0x0054BEC0 (thiscall, no args) is a naked pass-through that is
// entered with EAX = 0. Every field store and the full EAX are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/CMenuWindow_Init.cpp"

namespace {
lab::MockVT T54BD70_mvt;
alignas(16) uint8_t T54BD70_mgr[0x40];
alignas(16) uint8_t T54BD70_blk[0x40];
uint32_t __cdecl T54BD70_Hs(uint32_t slot, uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b) {
    lab::rec(slot, ecxv, a, b);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T54BD70_M25() {       // 1 arg, RET 4
    __asm {
        push 0
        push dword ptr [esp + 8]
        push ecx
        push eax
        push 25
        call T54BD70_Hs
        add  esp, 20
        ret  4
    }
}
__declspec(naked) void T54BD70_M24() {       // 2 args, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        push 24
        call T54BD70_Hs
        add  esp, 20
        ret  8
    }
}
uint32_t __cdecl T54BD70_M619070(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : (r | 1u);
}
uint32_t __cdecl T54BD70_H54BEC0(uint32_t eaxIn, void* ecxv) {
    lab::rec(0x0054BEC0, ecxv);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T54BD70_M54BEC0() {
    __asm {
        push ecx
        push eax
        call T54BD70_H54BEC0
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0054BD70, 259, CMenuWindow_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0054BD70;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&T54BD70_M619070);
    cm.mock(0x0054BEC0, (void*)&T54BD70_M54BEC0);
    cm.sites({0x0054BE5B, 0x0054BE69});
    if (!cm.ok()) c.fail("call mock setup failed");
    T54BD70_mvt.set(25, (void*)&T54BD70_M25);
    T54BD70_mvt.set(24, (void*)&T54BD70_M24);
    alignas(16) uint8_t self[0xB0];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(T54BD70_mgr, sizeof T54BD70_mgr);
    sc.add(T54BD70_blk, sizeof T54BD70_blk);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, T54BD70_mgr, sizeof T54BD70_mgr);
        lab::fill(c.rng, T54BD70_blk, sizeof T54BD70_blk);
        lab::putp(T54BD70_mgr, 0, T54BD70_mvt.slot);
        lab::putp(self, 0x6A, T54BD70_blk);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x189C, c.rng.below(4) == 0 ? nullptr : (void*)T54BD70_mgr);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CMenuWindow_Init(self, nullptr, a1, a2); });
    }
}
