// Differential test: ZHitmanActionPunch_ZHitmanActionPunch (0x00521910, constructor, RET 0x14) against the original code. The base constructor 0x00527EC0 (__thiscall, one stack argument = RET 4, reads ECX first) is
// mocked (logs ECX and its argument); every stack argument is a distinct random value, so a swapped or mis-read argument shows up in the object's post-state; the stores happen after the
// call and the class vtable is stored last. EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHitmanActionPunch_ZHitmanActionPunch.cpp"

LAB_TEST(0x00521910, 53, ZHitmanActionPunch_ZHitmanActionPunch) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00521910;
    lab::CallMocks cm;
    cm.mock(0x00527EC0, (void*)&lab::MockU32<0x00527EC0, uint32_t>::fn);
    cm.sites({0x00521918});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::ZHitmanActionPunch_ZHitmanActionPunch(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
