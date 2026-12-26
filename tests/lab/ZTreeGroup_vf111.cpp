// Differential test: ZTreeGroup_vf111 (0x004556D0) against the original code. Lab v2: the virtual call on the ARGUMENT (slot 115) is a vtable mock and the direct call
// 0x0043F960 (__thiscall, one stack arg, its result is the function's EAX) is a call mock. Both log `this` and every argument, so wrong order / object / argument fails.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTreeGroup_vf111.cpp"

LAB_TEST(0x004556D0, 36, ZTreeGroup_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004556D0;
    lab::MockVT vt;
    vt.set(115, (void*)&lab::MockU32<115, uint32_t>::fn);                              // result ignored by the original (it is overwritten by the next call)
    lab::MockVT vtSelf;                                                                // `this` has its own (unused) vtable: any virtual call on it would be logged as 0xBAD0BAD0
    lab::CallMocks cm;
    cm.mock(0x0043F960, (void*)&lab::MockU32<0x0043F960, void*>::fn);                  // __thiscall, 1 stack arg; the EAX it returns is the function's EAX
    cm.sites({0x004556EA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80], other[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(other, 0, vt.slot);
        void* arg = other;
        if ((i & 7) == 7) { arg = self; lab::putp(self, 0, vt.slot); }                // argument == this: the vcall goes through the argument's vtable
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); },
                  [&] { return h2::impl::ZTreeGroup_vf111(self, nullptr, arg); });
    }
}
