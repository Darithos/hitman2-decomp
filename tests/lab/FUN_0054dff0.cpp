// Differential test: FUN_0054dff0 (0x0054DFF0, __thiscall, one argument, RET 4) against the original code. Virtual slot 33 of this (MockPtr: one of two objects); the objects' slot 204 (five stack
// dwords: 1 and the four local-record dwords) and slot 183 (one argument; NAKED pass-through, logs entry EAX = obj, returns entry EAX / only AL replaced / random). Direct call mocked: 0x004BE970
// (__thiscall, RET 4) at 0x0054E011: the mock behaves like the real function (stores its argument into [ecx]) and logs the argument and the four record dwords it finds (never the stack address),
// so the slot-204 call sees {0, this[0x6E], 0x41200000, 0}. EAX (the vf183 result) compared in full; this[0xA4] = a1 is written.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0054dff0.cpp"

namespace {
uint32_t __fastcall MDFF0_4BE970(void* ecx, void*, uint32_t a) {
    uint32_t* p = static_cast<uint32_t*>(ecx);
    lab::rec(0x004BE970, nullptr, a, p[0], p[1], p[2], p[3]);
    p[0] = a;
    return (uint32_t)(uintptr_t)ecx;
}
uint32_t __cdecl MDFF0_H(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(183, self, a, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void MDFF0_S183() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call MDFF0_H
                                            add  esp, 12
                                            ret  4 } }
} // namespace

LAB_TEST(0x0054DFF0, 91, FUN_0054dff0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0054DFF0;
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(33, (void*)&lab::MockPtr<33>::fn);
    vtObj.set(204, (void*)&lab::MockU32<204, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vtObj.set(183, (void*)&MDFF0_S183);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    lab::CallMocks cm;
    cm.mock(0x004BE970, (void*)&MDFF0_4BE970);
    cm.sites({0x0054E011});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_retPtrs = {objA, objB};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(objB, 0, vtObj.slot);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_0054dff0(self, nullptr, a1); });
    }
}
