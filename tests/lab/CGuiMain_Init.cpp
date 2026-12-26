// Differential test: CGuiMain_Init (0x005354F0, __thiscall, two stack arguments, RET 8) against the original code. 0x005C1430 (DBREAD uint read, thiscall on the stream, no args) is
// mocked 13 times with a zero-or-random answer; g_pSysInterface = SysIf with [sys+0x189C] -> a manager block (null a quarter of the time) whose slot 24 (2 args, RET 8) is a naked
// pass-through returning its entry EAX (the sys pointer: deterministic) / partial / random; the full EAX and every stored dword are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CGuiMain_Init.cpp"

namespace {
lab::MockVT T5354F0_mvt;
alignas(16) uint8_t T5354F0_mgr[0x40];
uint32_t __cdecl T5354F0_H(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b) {
    lab::rec(24, ecxv, a, b);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T5354F0_M24() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call T5354F0_H
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x005354F0, 277, CGuiMain_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x005354F0;
    lab::CallMocks cm;
    cm.mock(0x005C1430, (void*)&lab::MockZ<0x005C1430>::fn);
    cm.sites({0x00535501, 0x0053550E, 0x0053551B, 0x00535528, 0x00535535, 0x00535542, 0x0053554F, 0x0053555C, 0x00535569, 0x00535576, 0x00535583, 0x00535590, 0x0053559D});
    if (!cm.ok()) c.fail("call mock setup failed");
    T5354F0_mvt.set(24, (void*)&T5354F0_M24);
    alignas(16) uint8_t self[0xC40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(T5354F0_mgr, sizeof T5354F0_mgr);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, T5354F0_mgr, sizeof T5354F0_mgr);
        lab::putp(T5354F0_mgr, 0, T5354F0_mvt.slot);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x189C, c.rng.below(4) == 0 ? nullptr : (void*)T5354F0_mgr);
        void* const a1 = (void*)(uintptr_t)c.rng.u32();
        void* const a2 = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CGuiMain_Init(self, nullptr, a1, a2); });
    }
}
