// Differential test: FUN_004282d0 (0x004282D0) against the original code (__thiscall, two arguments, RET 8): *0x00428260(this, a1) = a2, EAX = the pointer. The callee (__thiscall, RET 4, a pointer
// result) is mocked: it logs ECX (= this, passed straight through) and a1 and returns a pointer into test memory (the post-state shows the store). The full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004282d0.cpp"

LAB_TEST(0x004282D0, 19, FUN_004282d0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004282D0;
    alignas(16) uint8_t self[0x20], slots[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(slots, sizeof slots);
    lab::g_retPtrs = {slots, slots + 4, slots + 0x20, slots + 0x3C};
    lab::CallMocks cm;
    cm.mock(0x00428260, (void*)&lab::MockPtr<0x00428260, uint32_t>::fn);
    cm.sites({0x004282D5});
    if (!cm.ok()) c.fail("call mock setup failed");
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, slots, sizeof slots);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_004282d0(self, nullptr, a1, a2); });
    }
    lab::g_retPtrs.clear();
}
