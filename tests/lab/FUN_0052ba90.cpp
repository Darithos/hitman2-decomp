// Differential test: FUN_0052ba90 (0x0052BA90, __thiscall, two stack arguments, RET 8) against the original code. The base constructor 0x005292B0 (site 0x0052BA9F, __thiscall, two stack
// arguments, RET 8) is mocked (logs ECX and both arguments, random result which the original ignores). The object is random; the post-state compare shows every write at +0x81C..+0x843 and
// the vtable. EAX (= this) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0052ba90.cpp"

LAB_TEST(0x0052BA90, 112, FUN_0052ba90) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0052BA90;
    lab::CallMocks cm;
    cm.mock(0x005292B0, (void*)&lab::MockU32<0x005292B0, uint32_t, uint32_t>::fn);
    cm.sites({0x0052BA9F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x900];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_0052ba90(self, nullptr, a1, a2); });
    }
}
