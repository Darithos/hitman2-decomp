// Differential test: FUN_005968c0 (0x005968C0, thiscall, plain RET): [this] = 0x0065E66C; [this+0x10] = 0; 0x00596A20(this) (mocked, __thiscall, no stack argument; the logged ECX proves the
// receiver, the junk EAX must not reach the caller); EAX = this in full (two different `this` blocks).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005968c0.cpp"

LAB_TEST(0x005968C0, 25, FUN_005968c0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005968C0;
    lab::CallMocks cm;
    cm.mock(0x00596A20, (void*)&lab::MockU32<0x00596A20>::fn);
    cm.sites({0x005968D0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x40];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005968c0(self, nullptr); });
    }
}
