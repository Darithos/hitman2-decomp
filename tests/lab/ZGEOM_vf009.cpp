// Differential test: ZGEOM_vf009 (0x0043EDE0) against the original code: ecx = this->0x8; if ([ecx+0x50] == 0) return 0 (xor eax,eax) else `jmp 0x005BDA20` (TAIL CALL,
// ECX = this->0x8, no stack arguments). The jmp site is rewired to a mock of the callee (__thiscall, RET 0, random full EAX that must come back unchanged); it logs its `this`.
// Both branches are driven (the inner object's +0x50 is zero about half of the time).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf009.cpp"

LAB_TEST(0x0043EDE0, 18, ZGEOM_vf009) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043EDE0;
    lab::CallMocks cm;
    cm.mock(0x005BDA20, (void*)&lab::MockU32<0x005BDA20>::fn);
    cm.sites({0x0043EDEA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t inner[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(inner, sizeof inner);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, inner, sizeof inner);
        lab::putp(self, 8, inner);
        const uint32_t m = c.rng.below(4);
        if (m == 0) lab::put32(inner, 0x50, 0);
        else if (m == 1) lab::put32(inner, 0x50, 1);                                  // smallest non-zero value
        else if (m == 2) lab::put32(inner, 0x50, 0x80000000u);                        // non-zero with only the top bit set
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGEOM_vf009(self, nullptr); });
    }
}
