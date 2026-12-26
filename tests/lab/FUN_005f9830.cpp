// Differential test: FUN_005f9830 (0x005F9830) against the original. __thiscall, no stack argument, plain RET; constructor body storing the vtable 0x006621D8 and clearing fields; EAX = this.
// Mock: 0x005FA120 (__thiscall, no stack argument, plain RET; MockU32 logs ECX and returns a random full EAX, which the original overwrites with ESI).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005f9830.cpp"

LAB_TEST(0x005F9830, 120, FUN_005f9830) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x005F9830;
    lab::CallMocks cm;
    cm.mock(0x005FA120, (void*)&lab::MockU32<0x005FA120>::fn);
    cm.sites({0x005F989F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x8100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f9830(self, nullptr); });
    }
}
