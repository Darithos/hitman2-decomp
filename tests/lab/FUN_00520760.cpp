// Differential test: FUN_00520760 (0x00520760) against the original code. The direct call 0x00520820 (__thiscall, no stack argument, result dropped) is a plain mock (logs ECX). Slot 291 (+0x48C,
// FIVE stack dwords 0,0,0,0,-1, RET 0x14) of `this` is a NAKED mock that logs its entry EAX (must be 0) and the five arguments, and sometimes returns the entry EAX unchanged, sometimes writes only
// AL, sometimes a full EAX; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00520760.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return 0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H5(uint32_t id, uint32_t eaxIn, void* self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(id, self, a0, a1, a2, a3, a4, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M291() { __asm { push dword ptr [esp + 20]
                                        push dword ptr [esp + 20]
                                        push dword ptr [esp + 20]
                                        push dword ptr [esp + 20]
                                        push dword ptr [esp + 20]
                                        push ecx
                                        push eax
                                        push 291
                                        call H5
                                        add  esp, 32
                                        ret  20 } }
} // namespace

LAB_TEST(0x00520760, 53, FUN_00520760) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00520760;
    lab::MockVT vt;
    vt.set(291, (void*)&M291);
    lab::CallMocks cm;
    cm.mock(0x00520820, (void*)&lab::MockU32<0x00520820>::fn);
    cm.sites({0x00520766});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00520760(self, nullptr); });
    }
}
