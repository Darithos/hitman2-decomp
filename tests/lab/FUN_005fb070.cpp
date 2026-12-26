// Differential test: FUN_005fb070 (0x005FB070): [this+0x28E] = 0 ; call 0x005FB100(this) ; tail `jmp 0x005FAEC0` (ECX = this). Both targets are __thiscall with no stack argument and a plain
// RET, mocked at their sites (0x005FB07D call, 0x005FB085 jmp). EAX = the second mock's result, compared in full (the first result is dead).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005fb070.cpp"

LAB_TEST(0x005FB070, 26, FUN_005fb070) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FB070;
    lab::CallMocks cm;
    cm.mock(0x005FB100, (void*)&lab::MockU32<0x005FB100>::fn);
    cm.mock(0x005FAEC0, (void*)&lab::MockU32<0x005FAEC0>::fn);
    cm.sites({0x005FB07D, 0x005FB085});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fb070(self, nullptr); });
    }
}
