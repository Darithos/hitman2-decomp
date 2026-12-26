// Differential test: FUN_00523230 (0x00523230, constructor, RET 0x18) against the original code. The base constructor 0x00527EC0 (__thiscall, one stack argument = RET 4, reads ECX first) is
// mocked (logs ECX and its argument); every stack argument is a distinct random value, so a swapped or mis-read argument shows up in the object's post-state; the stores happen after the
// call and the class vtable is stored last. EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00523230.cpp"

LAB_TEST(0x00523230, 60, FUN_00523230) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00523230;
    lab::CallMocks cm;
    cm.mock(0x00527EC0, (void*)&lab::MockU32<0x00527EC0, uint32_t>::fn);
    cm.sites({0x00523238});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32(), a6 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5, a6); }, [&] { return h2::impl::FUN_00523230(self, nullptr, a1, a2, a3, a4, a5, a6); });
    }
}
