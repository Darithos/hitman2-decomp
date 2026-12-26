// Differential test: ZHM2CameraCollision_ZHM2CameraCollision (0x004EAEF0). __thiscall, no stack argument, plain RET; EAX = this. 0x005C5CC0 (__thiscall, no stack argument, RET; site 0x004EAF02) is mocked
// and logs ECX for the five sub-objects this+0x72*i. The memory it would have written is not modelled (the original zeroes it again afterwards). Compared: EAX, the call log and the whole object.
// The `lea ecx,[ecx]` filler (0x004EAEFD, 3 bytes) is executed once by the original (fall-through into the loop head) and not reproduced by our version; the lab's coverage counts it as executed.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2CameraCollision_ZHM2CameraCollision.cpp"

LAB_TEST(0x004EAEF0, 117, ZHM2CameraCollision_ZHM2CameraCollision) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004EAEF0;
    lab::CallMocks cm;
    cm.mock(0x005C5CC0, (void*)&lab::MockU32<0x005C5CC0>::fn);
    cm.sites({0x004EAF02});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x280];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2CameraCollision_ZHM2CameraCollision(self, nullptr); });
    }
}
