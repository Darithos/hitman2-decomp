// Differential test: FUN_0042cee0 (0x0042CEE0, constructor: base ctor 0x00455100 then the vtable store) against the original code. The base constructor is mocked at its call site 0x0042CEF4
// (__thiscall, three stack arguments, RET 0xC): it logs ECX and the three arguments, REWRITES this[0] (the real one stores its own vtable) and returns a random EAX that is not used.
// EAX = this is compared in full; the final this[0] shows the store happens after the call.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0042cee0.cpp"

namespace {
uint32_t __fastcall MBase(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x00455100, self, a, b, d);
    lab::put32(self, 0, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0042CEE0, 37, FUN_0042cee0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0042CEE0;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&MBase);
    cm.sites({0x0042CEF4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, a2); }, [&] { return h2::impl::FUN_0042cee0(self, nullptr, a0, a1, a2); });
    }
}
