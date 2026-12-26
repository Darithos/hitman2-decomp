// Differential test: FUN_00428650 (0x00428650) against the original code: a2 is rounded up to a multiple of 16 in the stack slot, ECX = [ECX], `jmp 0x005B06D0` (RET 8 target).
// The target is mocked at the jmp site (0x00428660) by a __fastcall mock with two 4-byte arguments (RET 8, like the real 0x005B06D0): it logs ECX (= the dword at this+0, the inner object) and both
// arguments (the second one must be the ALIGNED value), and returns a random full EAX (the real target writes EAX before every ret). Boundary values around the 16-byte rounding (and the wrap
// at 0xFFFFFFF1..) are driven explicitly.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428650.cpp"

LAB_TEST(0x00428650, 21, FUN_00428650) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00428650;
    lab::CallMocks cm;
    cm.mock(0x005B06D0, (void*)&lab::MockU32<0x005B06D0, uint32_t, uint32_t>::fn);
    cm.sites({0x00428660});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t inner[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(inner, sizeof inner);
    static const uint32_t edge[] = {0, 1, 0xF, 0x10, 0x11, 0x1F, 0x20, 0x70, 0xFFFFFFF0u, 0xFFFFFFF1u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, inner, sizeof inner);
        lab::putp(self, 0, inner);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = (c.rng.below(3) == 0) ? c.rng.u32() : edge[c.rng.below(sizeof edge / sizeof edge[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00428650(self, nullptr, a1, a2); });
    }
}
