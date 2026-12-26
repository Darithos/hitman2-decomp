// Differential test: ZWINGROUP_ctor (0x004B9010) against the original code. The base constructor 0x0043EFB0 (__thiscall, RET 12 = 3 stack dwords) is mocked: it logs `this` and the
// three arguments, SCRIBBLES random dwords over the whole object (0x60 bytes, so the vtable and +0x5C are clobbered: our two writes must come AFTER the call, like the original's)
// and returns a random EAX (the original ignores it and returns `this`).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINGROUP_ctor.cpp"

namespace {
uint32_t __fastcall MockZGroupCtor(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x0043EFB0, self, a1, a2, a3);
    for (unsigned i = 0; i < 0x60; i += 4) lab::put32(self, i, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004B9010, 44, ZWINGROUP_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004B9010;
    lab::CallMocks cm;
    cm.mock(0x0043EFB0, (void*)&MockZGroupCtor);
    cm.sites({0x004B9024});                                                          // the `call 0x0043efb0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[0x80];                                                   // 0x60-byte object + a guard area: nothing at/after +0x60 may be written
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        const uint32_t self = (uint32_t)(uintptr_t)obj;
        uint32_t oRet = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { oRet = original(obj, a1, a2, a3); return oRet; },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZWINGROUP_ctor(obj, nullptr, a1, a2, a3); });
        c.eq32(oRet, self, "original returns this (not the mock's random result)");
    }
}
