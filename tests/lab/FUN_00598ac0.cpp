// Differential test: FUN_00598ac0 (0x00598AC0, thiscall, plain RET): call 0x005C5CC0(this) (mocked, __thiscall, no stack argument, result unused), then byte [this+0x6D] = 0.
// EAX = this is compared in full; two different `this` blocks so EAX follows the pointer; the mock's junk EAX must not reach the caller.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00598ac0.cpp"

LAB_TEST(0x00598AC0, 16, FUN_00598ac0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00598AC0;
    lab::CallMocks cm;
    cm.mock(0x005C5CC0, (void*)&lab::MockU32<0x005C5CC0>::fn);
    cm.sites({0x00598AC3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x80];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00598ac0(self, nullptr); });
    }
}
