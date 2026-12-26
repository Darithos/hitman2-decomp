// Differential test: ZInstance_ctor (0x004422E0) against the original code. The only call (the ZGROUP base constructor 0x0043EFB0, __thiscall, RET 12 = 3 stack dwords) is mocked: both
// sides log its `this` and all 3 arguments. The mock also scribbles over this[+0], this[+0x5C] and another field (as a real base constructor would), so the post-state proves that the
// vtable pointer and the zero are written AFTER the base call; the scripted EAX of the mock must NOT reach the result (the original returns `this`).
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZInstance_ctor.cpp"

namespace {
uint32_t __fastcall Mock_ZGROUP_ctor(void* self, void*, uint32_t a0, uint32_t a1, uint32_t a2) {
    lab::rec(0x0043EFB0, self, a0, a1, a2);
    lab::put32(self, 0x00, lab::ret32());
    lab::put32(self, 0x5C, lab::ret32() | 1u);       // never zero: the zero comes from the constructor under test
    lab::put32(self, 0x20, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004422E0, 44, ZInstance_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004422E0;
    lab::CallMocks cm;
    cm.mock(0x0043EFB0, (void*)&Mock_ZGROUP_ctor);
    cm.sites({0x004422F4});                                                          // the `call 0x0043efb0` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2); }, [&] { return h2::impl::ZInstance_ctor(self, nullptr, a0, a1, a2); });
    }
}
