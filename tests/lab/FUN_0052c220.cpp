// Differential test: FUN_0052c220 (0x0052C220, constructor of ZHM2MovementDialog) against the original code. The base constructor 0x004583F0 (__thiscall, two stack arguments, RET 8) is
// mocked: it logs ECX and both arguments (so a swapped or dropped argument shows) and returns a random EAX (dead in the original). EAX = this is compared in full, and the block (the
// a1 field at +0x244, the vtable) after the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0052c220.cpp"

LAB_TEST(0x0052C220, 38, FUN_0052c220) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0052C220;
    lab::CallMocks cm;
    cm.mock(0x004583F0, (void*)&lab::MockU32<0x004583F0, uint32_t, uint32_t>::fn);
    cm.sites({0x0052C22E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x260];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_0052c220(self, nullptr, a1, a2); });
    }
}
