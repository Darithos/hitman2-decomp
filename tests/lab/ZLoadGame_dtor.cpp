// Differential test: ZLoadGame_dtor (0x0042B7D0): writes the vtable pointer, then tail-jumps to FreeAll (0x0042B7E0), which is mocked at the jmp site (0x0042B7D6).
// The mock returns a random full EAX (the real FreeAll writes all of EAX on every path); the log shows `this` reaching the callee, the post-state the vtable write.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZLoadGame_dtor.cpp"

LAB_TEST(0x0042B7D0, 11, ZLoadGame_dtor) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0042B7D0;
    lab::CallMocks cm;
    cm.mock(0x0042B7E0, (void*)&lab::MockU32<0x0042B7E0>::fn);
    cm.sites({0x0042B7D6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLoadGame_dtor(self, nullptr); });
    }
}
