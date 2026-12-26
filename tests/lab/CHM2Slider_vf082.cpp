// Differential test: CHM2Slider_vf082 (0x00534530) against the original code. Lab v2: the direct call 0x004C3120 (__thiscall, no stack args, plain RET) is mocked. The mock writes
// random values into this+0x74 (like the real handler might), so the original's order (call first, then store 0xAB at +0x74) shows up in the post-state; its result (a full random
// 32-bit value) must come back in EAX, compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Slider_vf082.cpp"

namespace {
uint32_t __fastcall MockBase(void* self, void*) {
    lab::rec(0x004C3120, self);
    lab::put32(self, 0x74, lab::ret32());
    lab::put32(self, 0x70, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00534530, 17, CHM2Slider_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00534530;
    lab::CallMocks cm;
    cm.mock(0x004C3120, (void*)&MockBase);
    cm.sites({0x00534533});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CHM2Slider_vf082(self, nullptr); });
    }
}
