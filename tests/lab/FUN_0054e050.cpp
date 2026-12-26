// Differential test: FUN_0054e050 (0x0054E050, __thiscall, no stack argument, plain RET) against the original code. Virtual slot 33 of this (MockPtr: one of two objects); the objects' slot 205
// (three stack dwords: 1 and the two local-record dwords) and slot 185 (NAKED pass-through, logs entry EAX = obj, returns entry EAX / only AL replaced / random). Direct call mocked: 0x004BE970
// (__thiscall, RET 4) at 0x0054E06A: the mock behaves like the real function (stores its argument into [ecx]) and logs the argument and the two record dwords it finds (never the stack address),
// so the slot-205 call sees local[0] = 0 and local[1] = this[0x6E] in both runs. EAX (the vf185 result) compared in full; this[0xA4] is written.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0054e050.cpp"

namespace {
uint32_t __fastcall ME050_4BE970(void* ecx, void*, uint32_t a) {
    uint32_t* p = static_cast<uint32_t*>(ecx);
    lab::rec(0x004BE970, nullptr, a, p[0], p[1]);
    p[0] = a;
    return (uint32_t)(uintptr_t)ecx;
}
uint32_t __cdecl ME050_H(uint32_t eaxIn, void* self) {
    lab::rec(185, self, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void ME050_S185() { __asm { push ecx
                                            push eax
                                            call ME050_H
                                            add  esp, 8
                                            ret } }
} // namespace

LAB_TEST(0x0054E050, 75, FUN_0054e050) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0054E050;
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(33, (void*)&lab::MockPtr<33>::fn);
    vtObj.set(205, (void*)&lab::MockU32<205, uint32_t, uint32_t, uint32_t>::fn);
    vtObj.set(185, (void*)&ME050_S185);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    lab::CallMocks cm;
    cm.mock(0x004BE970, (void*)&ME050_4BE970);
    cm.sites({0x0054E06A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_retPtrs = {objA, objB};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(objB, 0, vtObj.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0054e050(self, nullptr); });
    }
}
