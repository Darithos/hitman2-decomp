// Differential test: ZGEOM_vf055_0053E9C0 (0x0053E9C0) against the original code: a bare `jmp 0x0043D1D0` (TAIL CALL, ECX unchanged, four stack arguments). The jmp site is
// rewired to a mock of the callee (__thiscall, 4 stack arguments, RET 16: the mock pops exactly that many); it logs `this` and all four arguments and returns a random
// full EAX that must come back unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf055_0053E9C0.cpp"

LAB_TEST(0x0053E9C0, 5, ZGEOM_vf055_0053E9C0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0053E9C0;
    lab::CallMocks cm;
    cm.mock(0x0043D1D0, (void*)&lab::MockU32<0x0043D1D0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0053E9C0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const obj = (c.rng.below(4) == 0) ? (void*)self : (void*)(uintptr_t)c.rng.u32();
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32(), e = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, a, b, d, e); }, [&] { return h2::impl::ZGEOM_vf055_0053E9C0(obj, nullptr, a, b, d, e); });
    }
}
