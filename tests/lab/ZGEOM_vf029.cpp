// Differential test: ZGEOM_vf029 (0x0043D180) against the original code: `mov ecx,[ecx+8] ; jmp 0x005BC500` (a TAIL CALL). The jmp site is rewired to a mock of the callee
// (a __thiscall method with 1 stack argument(s), RET 4: the mock pops exactly that many, so a wrong argument count would unbalance the stack). The mock logs its `this` (must be
// the dword at this+8) and every argument, and returns a random full 32-bit EAX that must come back unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf029.cpp"

LAB_TEST(0x0043D180, 8, ZGEOM_vf029) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0043D180;
    lab::CallMocks cm;
    cm.mock(0x005BC500, (void*)&lab::MockU32<0x005BC500, uint32_t>::fn);
    cm.sites({0x0043D183});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) == 0) lab::put32(self, 8, 0);                              // a null inner pointer is forwarded as is
        const uint32_t a0 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0); }, [&] { return h2::impl::ZGEOM_vf029(self, nullptr, (void*)(uintptr_t)a0); });
    }
}
