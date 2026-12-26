// Differential test: CHM2Button_vf083 (0x00534390) against the original code. Lab v2: the direct call 0x004BF300 (__thiscall, no stack args, plain RET) is mocked;
// it logs `this`, overwrites the WHOLE object with scripted dwords (including +0x74, which the function then overwrites with 0xAB) and returns a scripted 32-bit
// value that must come back unchanged in EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Button_vf083.cpp"

namespace {
uint32_t __fastcall Mock4BF300(void* self, void*) {
    lab::rec(0x004BF300, self);
    for (size_t k = 0; k < 0xC4; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00534390, 17, CHM2Button_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00534390;
    lab::CallMocks cm;
    cm.mock(0x004BF300, (void*)&Mock4BF300);
    cm.sites({0x00534393});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xD0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CHM2Button_vf083(self, nullptr); });
    }
}
