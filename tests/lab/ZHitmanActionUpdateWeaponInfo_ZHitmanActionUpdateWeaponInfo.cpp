// Differential test: ZHitmanActionUpdateWeaponInfo_ZHitmanActionUpdateWeaponInfo (0x00527200, constructor) against the original code. The parent constructor 0x00527EC0 is mocked (__thiscall, RET 0x4: the mock logs
// ECX and its 1 argument); the stored fields and the vtable are compared as post-state of the object block, EAX = this in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZHitmanActionUpdateWeaponInfo_ZHitmanActionUpdateWeaponInfo.cpp"

LAB_TEST(0x00527200, 39, ZHitmanActionUpdateWeaponInfo_ZHitmanActionUpdateWeaponInfo) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00527200;
    lab::CallMocks cm;
    cm.mock(0x00527EC0, (void*)&lab::MockU32<0x00527EC0, uint32_t>::fn);
    cm.sites({0x00527208});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        const uint32_t a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZHitmanActionUpdateWeaponInfo_ZHitmanActionUpdateWeaponInfo(self, nullptr, a1, a2, a3); });
    }
}
