// Differential test: ZScrollbar_vf107 (0x004BFEB0) against the original code. Lab v2: the one direct call 0x0043FC60 (__thiscall, five stack dwords, RET 0x14) is mocked: it logs `this` and
// the five arguments (order and values) and returns a scripted pointer (one of two scratch objects, or `this` itself so that the overlapping load/store order is exercised).
// The seven copied dwords are checked in the post-state of all three blocks; the full EAX (= the returned pointer) is compared. The scratch objects start as random bytes, so a
// store of the wrong width or to a wrong offset shows up.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScrollbar_vf107.cpp"

LAB_TEST(0x004BFEB0, 123, ZScrollbar_vf107) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BFEB0;
    lab::CallMocks cm;
    cm.mock(0x0043FC60, (void*)&lab::MockPtr<0x0043FC60, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004BFECE});                                            // the `call 0x0043fc60` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0], r0[0xD0], r1[0xD0];
    lab::g_retPtrs = {r0, r1, self};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(r0, sizeof r0);
    sc.add(r1, sizeof r1);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, r0, sizeof r0);
        lab::fill(c.rng, r1, sizeof r1);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); },
                  [&] { return h2::impl::ZScrollbar_vf107(self, nullptr, a1, a2, a3, a4, a5); });
    }
    lab::g_retPtrs.clear();
}
