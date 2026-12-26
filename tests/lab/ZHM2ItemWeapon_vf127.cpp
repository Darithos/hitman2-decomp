// Differential test: ZHM2ItemWeapon_vf127 (0x00503F20) against the original code. Lab v2: the direct calls 0x00503F40 (__thiscall) and 0x0043EE40 (__cdecl) are mocked.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZHM2ItemWeapon_vf127.cpp"

static uint32_t __cdecl ZHM2ItemWeapon_vf127_MockFree(void* p) {       // 0x0043EE40: __cdecl, 1 stack arg (the original pops nothing: the caller does `add esp,4`)
    lab::rec(0x0043EE40, nullptr, p);
    return lab::ret32();
}

LAB_TEST(0x00503F20, 30, ZHM2ItemWeapon_vf127) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00503F20;
    lab::CallMocks cm;
    cm.mock(0x00503F40, (void*)&lab::MockU32<0x00503F40>::fn);          // __thiscall, no stack args (destructor body)
    cm.mock(0x0043EE40, (void*)&ZHM2ItemWeapon_vf127_MockFree);
    cm.sites({0x00503F23, 0x00503F30});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t flags = c.rng.u32();
        switch (c.rng.below(4)) {                                        // boundary values: only bit 0 of the low byte counts
        case 0: flags = 0u; break;
        case 1: flags = 1u; break;
        case 2: flags &= ~1u; break;                                     // bit 0 clear, everything else random
        default: break;                                                  // fully random
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flags); }, [&] { return h2::impl::ZHM2ItemWeapon_vf127(self, nullptr, flags); });
    }
}
