// Differential test: ZROOM_ctor (0x0044E340) against the original code. Lab v2: the base constructor 0x00455480 (__thiscall, 3 stack args, RET 12) is mocked; the mock logs
// this + the three arguments and overwrites the WHOLE object with scripted bytes, so the order (base call first, then the field stores, the vtable and the +0x30 flag
// update, whose source dword must be read AFTER the base call) and the exact set of bytes the constructor itself writes show up in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZROOM_ctor.cpp"

namespace {
uint32_t __fastcall Mock455480(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x00455480, self, a, b, c);
    for (size_t k = 0; k < 0xC0; ++k) static_cast<uint8_t*>(self)[k] = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044E340, 133, ZROOM_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0044E340;
    lab::CallMocks cm;
    cm.mock(0x00455480, (void*)&Mock455480);
    cm.sites({0x0044E354});                                                           // the `call 0x00455480` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZROOM_ctor(self, nullptr, a1, a2, a3); });
    }
}
