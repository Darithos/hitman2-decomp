// Differential test: ZGROUP_ctor (0x0043EFB0) against the original code. Lab v2: the base constructor 0x0043BAF0 is mocked.
// The mock scribbles over the first 0x60 bytes of the object (the real base constructor writes the vtable and its own fields there), so the
// constants stored AFTER the call must overwrite it exactly as in the original, and the fields the constructor does not touch must stay as the mock left them.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_ctor.cpp"

namespace {
uint32_t __fastcall ZGROUP_ctor_BaseCtorMock(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {   // __thiscall, 3 stack args (RET 12)
    lab::rec(0x0043BAF0, self, a, b, c);
    for (uint32_t off = 0; off < 0x60; off += 4) lab::put32(self, off, lab::ret32());
    return lab::ret32();                                                                                  // ignored by the caller
}
}

LAB_TEST(0x0043EFB0, 90, ZGROUP_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);    // RET 0xC; EAX = this
    const Fn original = (Fn)0x0043EFB0;
    lab::CallMocks cm;
    cm.mock(0x0043BAF0, (void*)&ZGROUP_ctor_BaseCtorMock);
    cm.sites({0x0043EFC4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x80];                                          // two different `this` objects: EAX must follow the pointer
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32();    // three distinct arguments: their order must be kept
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, cc); }, [&] { return h2::impl::ZGROUP_ctor(self, nullptr, a, b, cc); });
    }
}
