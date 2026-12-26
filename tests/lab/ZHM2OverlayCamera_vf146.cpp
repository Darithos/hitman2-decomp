// Differential test: ZHM2OverlayCamera_vf146 (0x004EF2C0) against the original code. Lab v2: both direct calls are mocked: 0x00435210 and 0x004EF2E0, __thiscall with ONE stack arg (RET 4).
// Each mock logs this and the argument (the call order and the argument passing are compared) and returns a random full EAX; the result of 0x004EF2E0 must come back unchanged in EAX
// (the full 32 bits are compared), while the result of 0x00435210 must not reach EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2OverlayCamera_vf146.cpp"

LAB_TEST(0x004EF2C0, 27, ZHM2OverlayCamera_vf146) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EF2C0;
    lab::CallMocks cm;
    cm.mock(0x00435210, (void*)&lab::MockU32<0x00435210, void*>::fn);
    cm.mock(0x004EF2E0, (void*)&lab::MockU32<0x004EF2E0, void*>::fn);
    cm.sites({0x004EF2C9, 0x004EF2D1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t arg[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZHM2OverlayCamera_vf146(self, nullptr, arg); });
    }
}
