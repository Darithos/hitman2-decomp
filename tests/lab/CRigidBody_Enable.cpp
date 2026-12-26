// Differential test: CRigidBody_Enable (0x004E5B50, __thiscall, no argument, plain RET) against the original code. 0x0042C2B0 (Activate: __thiscall, one stack argument, RET 4, reads ECX;
// mocked at the call site 0x004E5B83) logs ECX and the argument (0x10) and returns a random full EAX, which must come back unchanged. The stores (byte +0x139, dwords +0x121/+0x125/+0x129,
// the copy +0x16B -> +0x167) are compared through the post-state of the object.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CRigidBody_Enable.cpp"

LAB_TEST(0x004E5B50, 57, CRigidBody_Enable) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004E5B50;
    lab::CallMocks cm;
    cm.mock(0x0042C2B0, (void*)&lab::MockU32<0x0042C2B0, uint32_t>::fn);
    cm.sites({0x004E5B83});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x180];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CRigidBody_Enable(self, nullptr); });
    }
}
