// Differential test: FUN_0045b040 (0x0045B040, the ZMovementAction constructor: __thiscall, two stack arguments, RET 8) against the original code. The base constructor 0x00457BA0 (__thiscall,
// two stack arguments, RET 8; it logs ECX and both arguments) is mocked; it returns a random EAX, which must NOT reach ours (EAX = this). The vtable pointer 0x006467E0 and the byte +0x20 = 0
// are compared through the object's post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0045b040.cpp"

LAB_TEST(0x0045B040, 36, FUN_0045b040) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0045B040;
    lab::CallMocks cm;
    cm.mock(0x00457BA0, (void*)&lab::MockU32<0x00457BA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0045B04F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_0045b040(self, nullptr, a1, a2); });
    }
}
