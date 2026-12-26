// Differential test: CHM2Button_ctor (0x005342C0) against the original code. Lab v2: the ZBUTTON constructor 0x004BEA00 (__thiscall, 3 stack args, RET 12) is mocked;
// the mock logs this + the three arguments and overwrites the WHOLE object (0xC4 bytes, size from the ClassInfo) with scripted dwords, so the order (base call first,
// then the vtable stores) and the exact set of dwords the constructor itself writes (+0x00 and +0xB4) show up in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Button_ctor.cpp"

namespace {
uint32_t __fastcall Mock4BEA00(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x004BEA00, self, a, b, c);
    for (size_t k = 0; k < 0xC4; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005342C0, 57, CHM2Button_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005342C0;
    lab::CallMocks cm;
    cm.mock(0x004BEA00, (void*)&Mock4BEA00);
    cm.sites({0x005342D4});                                                           // the `call 0x004bea00` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];                                                   // 0xC4 object + guard bytes that nobody may touch
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::CHM2Button_ctor(self, nullptr, a1, a2, a3); });
    }
}
