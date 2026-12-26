// Differential test: FUN_005207f0 (0x005207F0) against the original code. The mode word at +0x11F0 is exactly 3 on about a third of the cases (early return: EAX = entry EAX, so the original is
// entered through lab::EaxThunk with a random K that is also passed as `entryEax`). Otherwise: 0x00520840 (__thiscall, ONE stack argument = 3, RET 4, result dropped) and 0x00520A90 (__thiscall,
// no argument, writes all of EAX) are plain mocks; the byte store at +0x11EF happens between the two last calls (compared as memory); 0x00520950 (__thiscall, ONE stack argument = 1, RET 4)
// is a NAKED mock that logs its entry EAX (must be the 0x00520A90 result) and sometimes returns it unchanged, sometimes writes only AL, sometimes a full EAX.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005207f0.cpp"

namespace {
uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return lab::ret32() & 0xFFu;
        default: return lab::ret32();
    }
}
uint32_t __cdecl H1(uint32_t id, uint32_t eaxIn, void* self, uint32_t a0) {
    lab::rec(id, self, a0, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M520950() { __asm { push dword ptr [esp + 4]
                                           push ecx
                                           push eax
                                           push 0x00520950
                                           call H1
                                           add  esp, 16
                                           ret  4 } }
} // namespace

LAB_TEST(0x005207F0, 44, FUN_005207f0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005207F0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00520840, (void*)&lab::MockU32<0x00520840, uint32_t>::fn);
    cm.mock(0x00520A90, (void*)&lab::MockU32<0x00520A90>::fn);
    cm.mock(0x00520950, (void*)&M520950);
    cm.sites({0x005207FE, 0x00520805, 0x00520815});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 0x11F0, 3);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005207f0(self, k); });
    }
}
