// Differential test: ZSlider_vf205 (0x004C3100), RET 0x14: a5' = (a5 & 0xFFFFFF00) | (a5 != 0); tail call (E9 site 0x004C310D) to 0x004BF0A0(this, a1, a2, a3, a4, a5') (which tail-jumps to 0x0043F9A0).
//   0x004BF0A0  __thiscall, five stack arguments (RET 0x14); the chain ends in `mov eax,edi` and begins with `mov eax,[esp+0x10]`, so EAX is always written: MockU32 with five arguments.
//   The mock logs a5' (the value in the fifth stack slot), so the `test eax,eax / setnz al` normalisation (whole dword tested, only AL replaced) is compared bit for bit.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSlider_vf205.cpp"

LAB_TEST(0x004C3100, 18, ZSlider_vf205) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C3100;
    lab::CallMocks cm;
    cm.mock(0x004BF0A0, (void*)&lab::MockU32<0x004BF0A0, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004C310D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[] = {0u, 1u, 2u, 0xFFu, 0x100u, 0x101u, 0x200u, 0x80000000u, 0xFFFFFF00u, 0xFFFFFFFFu, 0x12345600u, 0x12345601u};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        const uint32_t a5 = c.rng.below(3) == 0 ? c.rng.u32() : special[c.rng.below(12)];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::ZSlider_vf205(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
