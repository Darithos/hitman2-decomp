// Differential test: ZPianoWirePart_vf055 (0x00505780), RET 0x10: a2 == 0 or flag byte [this+0x18] == 0 -> return a2; else tail call (E9 site 0x00505793) to 0x0043D1D0(this, a1..a4).
//   0x0043D1D0  __thiscall, four stack arguments (RET 0x10), it starts with `mov eax,[esp+0x10]` (never returns the caller's EAX): MockU32 with four arguments (random full EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZPianoWirePart_vf055.cpp"

LAB_TEST(0x00505780, 27, ZPianoWirePart_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00505780;
    lab::CallMocks cm;
    cm.mock(0x0043D1D0, (void*)&lab::MockU32<0x0043D1D0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00505793});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.coin()) self[0x18] = 0;
        const uint32_t a1 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        const uint32_t a2 = c.rng.below(4) == 0 ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); }, [&] { return h2::impl::ZPianoWirePart_vf055(self, nullptr, a1, a2, a3, a4); });
    }
}
