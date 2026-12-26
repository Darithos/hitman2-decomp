// Differential test: FUN_00428670 (0x00428670) against the original code: a1 -= [this+4], then `jmp 0x00428650` (which aligns a2, loads ECX = [ECX] and jumps to 0x005B06D0, RET 8).
// The jump target 0x00428650 runs for real on both sides (the reimplementation calls it at its address); the END of the chain, 0x005B06D0, is mocked at the jmp site 0x00428660 inside
// 0x00428650 by a __fastcall mock with two 4-byte arguments (RET 8): it logs ECX (the inner object at this+0), a1 (must be the SUBTRACTED value) and a2 (the ALIGNED value) and returns a random full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428670.cpp"

LAB_TEST(0x00428670, 16, FUN_00428670) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00428670;
    lab::CallMocks cm;
    cm.mock(0x005B06D0, (void*)&lab::MockU32<0x005B06D0, uint32_t, uint32_t>::fn);
    cm.sites({0x00428660});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t inner[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(inner, sizeof inner);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, inner, sizeof inner);
        lab::putp(self, 0, inner);
        uint32_t a1 = c.rng.u32();
        if (c.rng.below(4) == 0) a1 = lab::get32(self, 4);               // difference exactly 0
        if (c.rng.below(8) == 0) a1 = lab::get32(self, 4) - 1u;          // wraps to 0xFFFFFFFF
        const uint32_t a2 = c.rng.below(3) == 0 ? c.rng.u32() : (uint32_t)(c.rng.below(0x90));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00428670(self, nullptr, a1, a2); });
    }
}
