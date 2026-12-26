// Differential test: CHM2Button_vf172 (0x00534430): `add ecx,0xB4 ; jmp 0x005340A0` (mocked at the jmp site 0x00534436, 3 stack arguments, full random EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CHM2Button_vf172.cpp"

LAB_TEST(0x00534430, 11, CHM2Button_vf172) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00534430;
    lab::CallMocks cm;
    cm.mock(0x005340A0, (void*)&lab::MockU32<0x005340A0, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00534436});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d); }, [&] { return h2::impl::CHM2Button_vf172(self, nullptr, a, b, d); });
    }
}
