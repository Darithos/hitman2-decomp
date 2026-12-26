// Differential test: ZFONT_ctor (0x004C05C0) against the original code. Lab v2: the base constructor 0x004B9320 (__thiscall, 3 stack args, RET 12) is mocked; the
// mock logs this + the three arguments and overwrites the WHOLE object (0x98 bytes, including the vtable dword at +0) with scripted bytes, so the order (base call first,
// then the vtable store) and the exact set of bytes the constructor itself writes show up in the post-state. EAX must be `this` (the callee's result is random).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZFONT_ctor.cpp"

namespace {
uint32_t __fastcall Mock4B9320(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x004B9320, self, a, b, d);
    memset(self, static_cast<int>(lab::ret32() & 0xFF), 0x98);
    for (uint32_t off : {0u, 4u, 0x18u, 0x50u, 0x94u}) lab::put32(self, off, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C05C0, 37, ZFONT_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C05C0;
    lab::CallMocks cm;
    cm.mock(0x004B9320, (void*)&Mock4B9320);
    cm.sites({0x004C05D4});                                                           // the `call 0x004b9320` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];                                                   // 0x98 bytes of object + a guard
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZFONT_ctor(self, nullptr, a1, a2, a3); });
    }
}
