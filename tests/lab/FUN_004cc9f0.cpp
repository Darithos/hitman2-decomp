// Differential test: FUN_004cc9f0 (0x004CC9F0) against the original code. The callee 0x004CC9E0 (__thiscall, RET 4) is mocked at its call site (0x004CC9F5): the log records ECX and its one
// argument (the SECOND argument of the function, not the first). EAX = (callee result & 0xFFFFFF00) | 1 is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004cc9f0.cpp"

LAB_TEST(0x004CC9F0, 15, FUN_004cc9f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004CC9F0;
    lab::CallMocks cm;
    cm.mock(0x004CC9E0, (void*)&lab::MockU32<0x004CC9E0, uint32_t>::fn);
    cm.sites({0x004CC9F5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_004cc9f0(self, nullptr, a1, a2); });
    }
}
