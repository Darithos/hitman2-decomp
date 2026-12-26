// Differential test: FUN_005b83d0 (0x005B83D0, __thiscall constructor, RET 0xC, three stack arguments) against the original code. Ten dword fields are cleared, a1 and the vtable are
// stored, then 0x005B8E40 (__thiscall, RET 8, two arguments: a2, a3) is mocked at its call site. EAX = this (compared in full), the whole object is compared afterwards.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b83d0.cpp"

LAB_TEST(0x005B83D0, 71, FUN_005b83d0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B83D0;
    lab::CallMocks cm;
    cm.mock(0x005B8E40, (void*)&lab::MockU32<0x005B8E40, uint32_t, uint32_t>::fn);
    cm.sites({0x005B840C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_005b83d0(self, nullptr, a1, a2, a3); });
    }
}
