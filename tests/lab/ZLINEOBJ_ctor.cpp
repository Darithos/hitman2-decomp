// Differential test: ZLINEOBJ_ctor (0x004C0670) against the original code. Lab v2: the base constructor 0x004BB050 (ZCHAROBJ_ctor, __thiscall, three stack args, RET 12) is mocked
// (tests/lab/callmock.h): it logs `this` and the three arguments and returns a random full EAX, which must NOT reach the result (the original returns ESI = this).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLINEOBJ_ctor.cpp"

LAB_TEST(0x004C0670, 51, ZLINEOBJ_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C0670;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x004BB050, (void*)&lab::MockU32<0x004BB050, U, U, U>::fn);
    cm.sites({0x004C0684});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        // both sides run on the SAME object, so EAX (= this) is compared as the raw address
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return h2::impl::ZLINEOBJ_ctor(self, nullptr, a1, a2, a3); });
    }
}
