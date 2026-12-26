// Differential test: FUN_005e1260 (0x005E1260, __thiscall, two stack arguments, RET 8). Mocked: 0x005DE790 (thiscall RET 8), 0x005EAC60 (thiscall RET 12), and the virtual slot 11 of a1
// (one stack argument, fake vtable). The element count at [this+0x14] is 0..4 (0 half... a quarter of the time). LIMIT: the real callees never run; slot 11 of a1's class is assumed to pop 4
// (RET 4), not read from a vtable (a1's class is unknown).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005e1260.cpp"

LAB_TEST(0x005E1260, 78, FUN_005e1260) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x005E1260;
    lab::CallMocks cm;
    cm.mock(0x005DE790, (void*)&lab::MockU32<0x005DE790, uint32_t, uint32_t>::fn);
    cm.mock(0x005EAC60, (void*)&lab::MockU32<0x005EAC60, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005E1270, 0x005E129A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(11, (void*)&lab::MockU32<11, uint32_t>::fn);
    alignas(16) uint8_t self[0x20], obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::put32(self, 0x14, c.rng.below(5));
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, a2); }, [&] { return h2::impl::FUN_005e1260(self, nullptr, obj, a2); });
    }
}
