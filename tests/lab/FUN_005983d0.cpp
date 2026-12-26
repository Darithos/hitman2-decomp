// Differential test: FUN_005983d0 (0x005983D0, no stack argument, plain RET) against the original code: eight field stores (zeros and 0xFE967699 at +0xC), then the thiscall
// 0x00598560 (no stack argument; mocked at its call site 0x005983F0, logs ECX), EAX = this. The mock does not write the object, so the post-state shows the constructor's own stores.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005983d0.cpp"

LAB_TEST(0x005983D0, 41, FUN_005983d0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005983D0;
    lab::CallMocks cm;
    cm.mock(0x00598560, (void*)&lab::MockU32<0x00598560>::fn);
    cm.sites({0x005983F0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005983d0(self, nullptr); });
    }
}
