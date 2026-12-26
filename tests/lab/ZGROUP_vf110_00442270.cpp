// Differential test: ZGROUP_vf110_00442270 (0x00442270) against the original code: a bare `jmp 0x0043F860` (TAIL CALL, ECX unchanged, one stack argument). The jmp site is
// rewired to a mock of the callee (__thiscall, 1 stack argument, RET 4: the mock pops exactly that many); it logs `this` and the argument and returns a random full EAX that
// must come back unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf110_00442270.cpp"

LAB_TEST(0x00442270, 5, ZGROUP_vf110_00442270) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00442270;
    lab::CallMocks cm;
    cm.mock(0x0043F860, (void*)&lab::MockU32<0x0043F860, uint32_t>::fn);
    cm.sites({0x00442270});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const obj = (c.rng.below(4) == 0) ? (void*)self : (void*)(uintptr_t)c.rng.u32();
        void* const a = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj, a); }, [&] { return h2::impl::ZGROUP_vf110_00442270(obj, nullptr, a); });
    }
}
