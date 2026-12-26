// Differential test: ZGEOM_vf033 (0x0043D140) against the original code: `mov ecx,[ecx+8]; jmp 0x005BD0E0` (tail call, E9 site 0x0043D143).
//   0x005BD0E0  __thiscall (ECX = this->0x8), RET 8; its result is the result of ZGEOM_vf033. The callee is mocked (the E9 site is rewritten to the mock) and logs ECX and the stack arguments,
//   so the test sees the `this` and every argument that reach it; the mock pops 8 bytes like the callee (a wrong argument count would unbalance the stack).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf033.cpp"

LAB_TEST(0x0043D140, 8, ZGEOM_vf033) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043D140;
    lab::CallMocks cm;
    cm.mock(0x005BD0E0, (void*)&lab::MockU32<0x005BD0E0, uint32_t, uint32_t>::fn);
    cm.sites({0x0043D143});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZGEOM_vf033(self, nullptr, (void*)(uintptr_t)a1, (void*)(uintptr_t)a2); });
    }
}
