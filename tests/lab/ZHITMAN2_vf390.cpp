// Differential test: ZHITMAN2_vf390 (0x0051F680) against the original code. Slot 340 is a vtable mock (no arguments); the direct call 0x0047B880 (__thiscall on the
// argument object, 3 stack dwords, RET 12) is mocked and its random EAX must come back unchanged. The argument object is a different block from `this`.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_vf390.cpp"

LAB_TEST(0x0051F680, 32, ZHITMAN2_vf390) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0051F680;
    lab::MockVT vt;
    vt.set(340, (void*)&lab::MockU32<340>::fn);                                       // result discarded by the original; random so a leak into EAX would show
    lab::CallMocks cm;
    cm.mock(0x0047B880, (void*)&lab::MockU32<0x0047B880, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0051F698});                                                           // the `call 0x0047b880` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], obj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj); }, [&] { return h2::impl::ZHITMAN2_vf390(self, nullptr, obj); });
    }
}
