// Differential test: ZLightOverlay_ctor (0x0047AD40) against the original code. Lab v2: the base constructor 0x00455100 (__thiscall, 3 stack args, RET 12) is mocked; the mock logs this + the
// three arguments and overwrites the WHOLE object (0x8C bytes, size from the ClassInfo) with scripted dwords, so the order (base call first, then the vtable / field stores) and the exact set
// of dwords the constructor itself writes (+0x00, +0x18, +0x1C, +0x20, +0x88) show up in the post-state. EAX = this (full 32 bits compared); the mock's random result must not reach EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLightOverlay_ctor.cpp"

namespace {
uint32_t __fastcall Mock455100(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x00455100, self, a, b, c);
    for (size_t k = 0; k < 0x8C; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0047AD40, 68, ZLightOverlay_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0047AD40;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&Mock455100);
    cm.sites({0x0047AD54});                                                           // the `call 0x00455100` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xA0];                                                   // 0x8C object + guard bytes that nobody may touch
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZLightOverlay_ctor(self, nullptr, a1, a2, a3); });
    }
}
