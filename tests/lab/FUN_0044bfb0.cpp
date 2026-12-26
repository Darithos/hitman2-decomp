// Differential test: FUN_0044bfb0 (0x0044BFB0), __thiscall, three stack arguments, RET 0xC. The base constructor 0x00455100 (thiscall, three stack arguments, RET 0xC; mocked at 0x0044BFC4) logs ECX and its arguments in order
// (a1 first); the eleven field stores are compared in the post-state of the object. EAX = this, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0044bfb0.cpp"

LAB_TEST(0x0044BFB0, 77, FUN_0044bfb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0044BFB0;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&lab::MockU32<0x00455100, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0044BFC4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x50];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_0044bfb0(self, nullptr, a1, a2, a3); });
    }
}
