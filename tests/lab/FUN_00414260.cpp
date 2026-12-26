// Differential test: FUN_00414260 (0x00414260) against the original code. 0x005B2A60(out, this+0x120) (thiscall, ECX = out, one stack argument, RET 4; mocked); EAX = out, NOT the
// call's result. `out` is only passed on (never dereferenced), so arbitrary 32-bit values are used for it.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00414260.cpp"

LAB_TEST(0x00414260, 35, FUN_00414260) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00414260;
    lab::CallMocks cm;
    cm.mock(0x005B2A60, (void*)&lab::MockU32<0x005B2A60, uint32_t>::fn);      // __thiscall, RET 4
    cm.sites({0x00414277});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x130];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* out = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, out); }, [&] { return h2::impl::FUN_00414260(self, nullptr, out); });
    }
}
