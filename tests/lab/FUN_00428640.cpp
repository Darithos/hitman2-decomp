// Differential test: FUN_00428640 (0x00428640, `mov ecx,[ecx] ; jmp 0x005B0880`) against the original code. __thiscall, two stack arguments forwarded to the jump target, which ends in `ret 8`.
// The target is mocked at the jmp site (0x00428642) by a __fastcall mock with two 4-byte arguments (RET 8, like the real 0x005B0880); it logs ECX (= the dword at this+0, the inner object),
// and both arguments, and returns a random full EAX (the real target writes EAX from its first instruction on, then AL only on every path: the upper bits are its own).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00428640.cpp"

LAB_TEST(0x00428640, 7, FUN_00428640) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00428640;
    lab::CallMocks cm;
    cm.mock(0x005B0880, (void*)&lab::MockU32<0x005B0880, uint32_t, uint32_t>::fn);
    cm.sites({0x00428642});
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
        const uint32_t a1 = c.rng.u32(), a2 = (c.rng.below(5) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00428640(self, nullptr, a1, a2); });
    }
}
