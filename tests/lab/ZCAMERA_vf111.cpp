// Differential test: ZCAMERA_vf111 (0x00430450) against the original code. The tail jump 0x004304EE -> 0x0043C870 (__thiscall, one stack arg `other`, RET 4) is mocked: it logs this and
// other and returns a random full EAX (the real callee, a slot-19 dispatcher, overwrites EAX before anything can return, so the EAX at the jump = other is dead).
// About half of the cases use overlapping this/other (same object, or this = other + small delta with unaligned overlap): the interleaved read/write order must agree.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCAMERA_vf111.cpp"

LAB_TEST(0x00430450, 163, ZCAMERA_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00430450;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, void*>::fn);
    cm.sites({0x004304EE});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t buf[2][0x200];
    lab::Scene sc;
    sc.add(buf[0], sizeof buf[0]);
    sc.add(buf[1], sizeof buf[1]);
    static const unsigned deltas[] = {1, 2, 3, 4, 8, 0x10, 0x14, 0x1C, 0x2C, 0x40};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, buf[0], sizeof buf[0]);
        lab::fill(c.rng, buf[1], sizeof buf[1]);
        void* self = buf[0];
        void* other = buf[1];
        const unsigned d = deltas[c.rng.below(sizeof deltas / sizeof deltas[0])];
        switch (c.rng.below(8)) {
            case 0: self = buf[0] + d; other = buf[0]; break;
            case 1: self = buf[0]; other = buf[0] + d; break;
            case 2: self = other = buf[0]; break;
            case 3: self = buf[1]; other = buf[0]; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::ZCAMERA_vf111(self, nullptr, other); });
    }
}
