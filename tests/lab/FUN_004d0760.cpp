// Differential test: FUN_004d0760 (0x004D0760) against the original code. The callee 0x004CDAB0 (__thiscall, RET 4) is mocked at its call site (0x004D0768): the log records ECX (= this + 0x72) and
// the one argument (the SECOND argument of the function). EAX = the callee's result is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d0760.cpp"

LAB_TEST(0x004D0760, 16, FUN_004d0760) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004D0760;
    lab::CallMocks cm;
    cm.mock(0x004CDAB0, (void*)&lab::MockU32<0x004CDAB0, uint32_t>::fn);
    cm.sites({0x004D0768});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x100];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_004d0760(self, nullptr, a1, a2); });
    }
}
