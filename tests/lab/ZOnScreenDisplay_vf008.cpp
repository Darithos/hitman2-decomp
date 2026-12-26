// Differential test: ZOnScreenDisplay_vf008 (0x00561DC0) against the original code. Lab v2: the three direct callees are mocked (tests/lab/callmock.h):
//  * 0x00563B10 / 0x00561F20 (set defaults / reload layout, __thiscall, no args): log `this` and MODIFY the object (the dword at +0x615 that the original reads AFTER them, and the
//    byte at +0x60D that the original overwrites with 1 afterwards), so the read/write order is compared, not only the values;
//  * 0x00563540 (__thiscall, 1 stack arg, RET 4): logs `this` and the argument (= the +0x615 value) and returns a random full EAX that must come back unchanged
//    (the real callee writes all of EAX on every path: EAX = [this+0x611] or [this+0x611]*0x2C).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZOnScreenDisplay_vf008.cpp"

namespace {
uint32_t __fastcall M563B10(void* self, void*) {
    lab::rec(0x00563B10, self);
    lab::put32(self, 0x615, lab::ret32());
    lab::put32(self, 0x60D, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M561F20(void* self, void*) {
    lab::rec(0x00561F20, self);
    if (lab::ret32() & 1) lab::put32(self, 0x615, lab::ret32());
    if (lab::ret32() & 1) lab::put32(self, 0x60D, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00561DC0, 38, ZOnScreenDisplay_vf008) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00561DC0;
    lab::CallMocks cm;
    cm.mock(0x00563B10, (void*)&M563B10);
    cm.mock(0x00561F20, (void*)&M561F20);
    cm.mock(0x00563540, (void*)&lab::MockU32<0x00563540, uint32_t>::fn);
    cm.sites({0x00561DC3, 0x00561DCA, 0x00561DDF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x700];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZOnScreenDisplay_vf008(self, nullptr); });
    }
}
