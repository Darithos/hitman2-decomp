// Differential test: CHM2Slider_vf181 (0x005345B0). Bit 0 of byte [this+0x6C] clear: the original returns the caller's EAX (lab::EaxThunk supplies a random one).
// Bit set: tail jmp (mocked at 0x005345BC) to 0x00533E70 with ECX = this+0xE9 and the one stack argument.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/ui/CHM2Slider_vf181.cpp"

LAB_TEST(0x005345B0, 20, CHM2Slider_vf181) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005345B0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00533E70, (void*)&lab::MockU32<0x00533E70, uint32_t>::fn);
    cm.sites({0x005345BC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.coin()) self[0x6C] |= 1; else self[0x6C] &= ~1;
        const uint32_t k = c.rng.u32();
        const uint32_t arg = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::CHM2Slider_vf181(self, k, arg); });
    }
}
