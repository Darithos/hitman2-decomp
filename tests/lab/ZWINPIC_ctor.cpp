// Differential test: ZWINPIC_ctor (0x004C45D0) against the original code. The base constructor 0x004B9320 (__thiscall, RET 12, 3 stack dwords) is mocked: it logs `this` and its
// three arguments and scribbles over the first dwords of the object (including +0, where it stores its own vtable) so the order "base ctor first, own vtable last" is checked.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINPIC_ctor.cpp"

namespace {
uint32_t __fastcall MockBase(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x004B9320, self, a1, a2, a3);
    for (int k = 0; k < 0x28; k += 4) lab::put32(self, k, lab::ret32());              // +0 (vtable) included
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C45D0, 37, ZWINPIC_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C45D0;
    lab::CallMocks cm;
    cm.mock(0x004B9320, (void*)&MockBase);
    cm.sites({0x004C45E4});                                                          // the `call 0x004b9320` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        uint32_t ro = 0, rm = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return ro = original(self, a1, a2, a3); },
                  [&] { return rm = (uint32_t)(uintptr_t)h2::impl::ZWINPIC_ctor(self, nullptr, a1, a2, a3); });
        c.eq32(ro, (uint32_t)(uintptr_t)self, "original returns this");
        c.eq32(rm, (uint32_t)(uintptr_t)self, "mine returns this");
    }
}
