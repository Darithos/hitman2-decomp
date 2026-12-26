// Differential test: ZWaypointAlarm_ctor (0x005100E0) against the original code. The base constructor 0x00455100 (__thiscall, RET 12, 3 stack dwords) is mocked: it logs `this` and its
// three arguments and scribbles over the object (+0 vtable, +0x18, +0x1C, +0x20 dword: the original clears +0x20 as a BYTE only, so +0x21..+0x23 must survive) so the order
// "base ctor first, own fields and vtable after" and the width of each store are checked.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZWaypointAlarm_ctor.cpp"

namespace {
uint32_t __fastcall MockBase(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00455100, self, a1, a2, a3);
    for (int k = 0; k < 0x28; k += 4) lab::put32(self, k, lab::ret32());              // +0 (vtable), +0x18, +0x1C, +0x20 included
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005100E0, 48, ZWaypointAlarm_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005100E0;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&MockBase);
    cm.sites({0x005100F4});                                                          // the `call 0x00455100` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        uint32_t ro = 0, rm = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return ro = original(self, a1, a2, a3); },
                  [&] { return rm = (uint32_t)(uintptr_t)h2::impl::ZWaypointAlarm_ctor(self, nullptr, a1, a2, a3); });
        c.eq32(ro, (uint32_t)(uintptr_t)self, "original returns this");
        c.eq32(rm, (uint32_t)(uintptr_t)self, "mine returns this");
    }
}
