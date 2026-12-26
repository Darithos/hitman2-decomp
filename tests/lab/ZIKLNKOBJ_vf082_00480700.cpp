// Differential test: ZIKLNKOBJ_vf082_00480700 (0x00480700) against the original code. A bare `jmp 0x00471700`: the site is rewritten to a mock that logs ECX and returns a
// scripted full EAX. Compared: EAX, call log, post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZIKLNKOBJ_vf082_00480700.cpp"

LAB_TEST(0x00480700, 5, ZIKLNKOBJ_vf082_00480700) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00480700;
    lab::CallMocks cm;
    cm.mock(0x00471700, (void*)&lab::MockU32<0x00471700>::fn);
    cm.sites({0x00480700});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf082_00480700(self, nullptr); });
    }
}
