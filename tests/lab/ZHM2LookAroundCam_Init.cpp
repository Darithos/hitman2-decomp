// Differential test: ZHM2LookAroundCam_Init (0x004ED660) against the original code. __thiscall(this, a, b), RET 8, EAX = the result of 0x004EA6C0 (full EAX; the mock returns a random value).
// Direct calls mocked: 0x004EE760 (no stack arg, 0x004ED664), 0x004E9F00 (RET 8, 0x004ED675), 0x004EA6C0 (RET 8, two raw float args, 0x004ED6B3). No global.
// The field stores overlap (dword 0x1A4/0x1A8, bytes 0x1A1/0x1A2, dword 0x201 between byte stores): the post-state compare checks every byte and the order.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2LookAroundCam_Init.cpp"

LAB_TEST(0x004ED660, 169, ZHM2LookAroundCam_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004ED660;
    lab::CallMocks cm;
    cm.mock(0x004EE760, (void*)&lab::MockU32<0x004EE760>::fn);
    cm.mock(0x004E9F00, (void*)&lab::MockU32<0x004E9F00, uint32_t, uint32_t>::fn);
    cm.mock(0x004EA6C0, (void*)&lab::MockU32<0x004EA6C0, uint32_t, uint32_t>::fn);
    cm.sites({0x004ED664, 0x004ED675, 0x004ED6B3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZHM2LookAroundCam_Init(self, nullptr, a, b); });
    }
}
