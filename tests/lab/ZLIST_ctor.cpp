// Differential test: ZLIST_ctor (0x00444DA0) against the original code. The base constructor 0x0043BAF0 is mocked: it logs (this, a1, a2, a3) and scribbles over
// the first dwords of the object (including +0, +0x18 and +0x1C), so the post-state shows that the three stores happen AFTER the base call. EAX must be this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIST_ctor.cpp"

namespace {
uint32_t __fastcall BaseCtorMock(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {   // __thiscall callee, RET 12
    lab::rec(0x0043BAF0, self, a1, a2, a3);
    for (unsigned off = 0; off < 0x28; off += 4) lab::put32(self, off, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00444DA0, 45, ZLIST_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00444DA0;
    lab::CallMocks cm;
    cm.mock(0x0043BAF0, (void*)&BaseCtorMock);
    cm.sites({0x00444DB4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZLIST_ctor(self, nullptr, a1, a2, a3); });
    }
}
