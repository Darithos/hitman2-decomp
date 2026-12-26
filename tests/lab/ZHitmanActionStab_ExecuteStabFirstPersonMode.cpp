// Differential test: ZHitmanActionStab_ExecuteStabFirstPersonMode (0x00523870, plain RET) against the original code. The virtual slot 133 (call [vt+0x214]) of the object at this+0x10 takes
// FIVE stack arguments (ZHITMAN2's slot target 0x0047EE20 is RET 0x14) and returns a random value that becomes the ECX of the direct call 0x0047B880 (__thiscall, RET 0xC = 3 stack arguments,
// full-EAX result, mocked at its call site 0x0052389D). The result of that call is EAX and is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHitmanActionStab_ExecuteStabFirstPersonMode.cpp"

LAB_TEST(0x00523870, 51, ZHitmanActionStab_ExecuteStabFirstPersonMode) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00523870;
    lab::CallMocks cm;
    cm.mock(0x0047B880, (void*)&lab::MockU32<0x0047B880, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0052389D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t actor[0x40];
    lab::MockVT vt;
    vt.set(133, (void*)&lab::MockU32<133, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(actor, sizeof actor);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, actor, sizeof actor);
        lab::putp(actor, 0, vt.slot);
        lab::putp(self, 0x10, actor);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitmanActionStab_ExecuteStabFirstPersonMode(self, nullptr); });
    }
}
