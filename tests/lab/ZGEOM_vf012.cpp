// Differential test: ZGEOM_vf012 (0x0043B960) against the original code: `mov ecx,[ecx+8]; jmp 0x005BB310` (tail call, E9 site 0x0043B963).
//   0x005BB310  __thiscall (ECX = this->0x8), plain RET; its result is the result of ZGEOM_vf012. The callee is mocked (the E9 site is rewritten to the mock) and logs ECX and the stack arguments,
//   so the test sees the `this` and every argument that reach it; the mock pops 0 bytes like the callee (a wrong argument count would unbalance the stack).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf012.cpp"

LAB_TEST(0x0043B960, 8, ZGEOM_vf012) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0043B960;
    lab::CallMocks cm;
    cm.mock(0x005BB310, (void*)&lab::MockU32<0x005BB310>::fn);
    cm.sites({0x0043B963});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZGEOM_vf012(self, nullptr); });
    }
}
