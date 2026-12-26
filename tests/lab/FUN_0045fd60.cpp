// Differential test: FUN_0045fd60 (0x0045FD60, a constructor: __thiscall, three stack arguments, RET 0xC) against the original code. The base constructor 0x005B33F0 (__thiscall, two stack
// arguments, RET 8, reads ECX) is mocked: the call log records ECX and both arguments (so a swapped a1/a2 or a wrong receiver shows up). [this+0x104] = a3, [this] = 0x00646ED0, EAX = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0045fd60.cpp"

LAB_TEST(0x0045FD60, 42, FUN_0045fd60) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0045FD60;
    lab::CallMocks cm;
    cm.mock(0x005B33F0, (void*)&lab::MockU32<0x005B33F0, uint32_t, uint32_t>::fn);   // __thiscall, RET 8
    cm.sites({0x0045FD6F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_0045fd60(self, nullptr, a1, a2, a3); });
    }
}
