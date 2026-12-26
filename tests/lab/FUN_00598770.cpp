// Differential test: FUN_00598770 (0x00598770, no stack argument, plain RET) against the original code: eleven dword stores (zeros, +0 .. +0x28), then the thiscall 0x005988F0 with ONE
// stack argument 0 (RET 4; mocked at its call site 0x00598796, logs ECX and the argument), EAX = this. The mock does not write the object, so the post-state shows the stores.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00598770.cpp"

LAB_TEST(0x00598770, 47, FUN_00598770) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00598770;
    lab::CallMocks cm;
    cm.mock(0x005988F0, (void*)&lab::MockU32<0x005988F0, uint32_t>::fn);
    cm.sites({0x00598796});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x50];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00598770(self, nullptr); });
    }
}
