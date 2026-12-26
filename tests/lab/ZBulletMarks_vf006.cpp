// Differential test: ZBulletMarks_vf006 (0x0044D550) against the original code. Lab v2: the direct call 0x0044C110 (__thiscall, one stack arg, RET 4,
// result in AL with junk above it) is mocked. The original writes only AL after the call (`test al,al ; setnz al`): EAX bits 8..31 are whatever the callee left,
// so the lab compares all 32 bits and the mock returns random upper bits.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZBulletMarks_vf006.cpp"

namespace {
uint32_t __fastcall ZBulletMarks_vf006_CalleeMock(void* self, void*, uint32_t a) {
    lab::rec(0x0044C110, self, a);
    uint32_t r = lab::ret32();                                       // random: AL takes any value, bits 8..31 are junk
    if (r & 1) r &= 0xFFFFFF00u;                                     // AL == 0 about half of the time (upper junk kept)
    return r;
}
}

LAB_TEST(0x0044D550, 18, ZBulletMarks_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // typed as a full uint32_t: all 32 bits of EAX are compared
    const Fn original = (Fn)0x0044D550;
    lab::CallMocks cm;
    cm.mock(0x0044C110, (void*)&ZBulletMarks_vf006_CalleeMock);
    cm.sites({0x0044D555});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZBulletMarks_vf006(self, nullptr, arg); });
    }
}
