// Differential test: ZCutPushSceneOnKeyStart_LoadInit (0x004972D0, __thiscall, RET 4) against the original code. Global fixture g_pSysInterface: +0x1704 = a mock object (own block, own
// MockVT): slot 3 = MockU32 with 3 stack args, slot 17 = NAKED pass-through (entry EAX = sys, 1 stack arg). 0x005C1630 mocked __thiscall (ECX = the argument `a`, plain RET, full EAX).
// EAX = the vf17 result compared in full; this+0x72 and this+0x76 are outputs (self block compared).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/ZCutPushSceneOnKeyStart_LoadInit.cpp"

namespace {
uint32_t __cdecl fupl_H(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(17, self, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void fupl_M17() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           push eax
                                           call fupl_H
                                           add  esp, 12
                                           ret  4 } }
} // namespace

LAB_TEST(0x004972D0, 71, ZCutPushSceneOnKeyStart_LoadInit) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004972D0;
    lab::CallMocks cm;
    cm.mock(0x005C1630, (void*)&lab::MockU32<0x005C1630>::fn);
    cm.sites({0x004972D7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vt;
    vt.set(3, (void*)&lab::MockU32<3, uint32_t, uint32_t, uint32_t>::fn);
    vt.set(17, (void*)&fupl_M17);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(obj, 0, vt.slot);
        lab::putp(sys.blk, 0x1704, obj);
        void* const a = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZCutPushSceneOnKeyStart_LoadInit(self, nullptr, a); });
    }
}
