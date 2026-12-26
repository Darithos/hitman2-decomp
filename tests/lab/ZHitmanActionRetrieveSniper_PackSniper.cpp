// Differential test: ZHitmanActionRetrieveSniper_PackSniper (0x00527150, __thiscall, no stack argument, plain RET) against the original code.
// The three objects this+0xC, this+0x10 and this+8 share one mock vtable: slot 192 (`call [edi+0x300]`) and slot 316 (`call [edi+0x4F0]`) take one stack argument (the 0x00424310 result, RET 4), slot 171
// (`call [eax+0x2AC]`) takes two (0, 0; RET 8); all three are NAKED EAX pass-throughs that log ECX, the arguments and the ENTRY EAX and sometimes return without writing EAX / only AL. The result of the last
// one is the function's EAX, compared in full. 0x00424310 (ECX = [[g_pSysInterface]+0x98], one stack argument, RET 4) is mocked; g_pSysInterface uses the shared fixture (sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHitmanActionRetrieveSniper_PackSniper.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(id, self, a1, eaxIn);
    return Leak(eaxIn);
}
uint32_t __cdecl H2(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(id, self, a1, a2, eaxIn);
    return Leak(eaxIn);
}
__declspec(naked) void M192() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        push 192
                                        call H1
                                        add  esp, 16
                                        ret  4 } }
__declspec(naked) void M316() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        push 316
                                        call H1
                                        add  esp, 16
                                        ret  4 } }
__declspec(naked) void M171() { __asm { push dword ptr [esp + 8]
                                        push dword ptr [esp + 8]
                                        push eax
                                        push ecx
                                        push 171
                                        call H2
                                        add  esp, 20
                                        ret  8 } }
} // namespace

LAB_TEST(0x00527150, 94, ZHitmanActionRetrieveSniper_PackSniper) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00527150;
    lab::MockVT vt;
    vt.set(192, (void*)&M192);
    vt.set(316, (void*)&M316);
    vt.set(171, (void*)&M171);
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00527169, 0x0052718D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t o1[0x20], o2[0x20], o3[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(o1, sizeof o1);
    sc.add(o2, sizeof o2);
    sc.add(o3, sizeof o3);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, o1, sizeof o1);
        lab::fill(c.rng, o2, sizeof o2);
        lab::fill(c.rng, o3, sizeof o3);
        sys.fill(c.rng);
        lab::putp(o1, 0, vt.slot);
        lab::putp(o2, 0, vt.slot);
        lab::putp(o3, 0, vt.slot);
        lab::putp(self, 0x0C, o1);
        lab::putp(self, 0x10, o2);
        lab::putp(self, 0x08, o3);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitmanActionRetrieveSniper_PackSniper(self, nullptr); });
    }
}
