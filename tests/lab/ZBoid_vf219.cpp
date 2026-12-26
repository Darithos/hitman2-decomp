// Differential test: ZBoid_vf219 (0x004F67B0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; only the +0x98 pointer value is passed on).
// The direct call 0x00424330 (__thiscall, 1 stack arg) is mocked at both sites: it returns one of two mock geometry objects (never null: the original dereferences the first result), whose +0x18
// holds a `holder` object with a mock vtable: slot 5 (no args; random full-EAX result: both signs, zero) and slot 12 (1 stack arg). EAX is compared in full on all four exits.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoid_vf219.cpp"

LAB_TEST(0x004F67B0, 294, ZBoid_vf219) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004F67B0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x004F67FF, 0x004F6864});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x280];
    alignas(16) uint8_t geoA[0x30], geoB[0x30];
    alignas(16) uint8_t holderA[0x20], holderB[0x20];
    lab::MockVT vt;
    vt.set(5, (void*)&lab::MockU32<5>::fn);
    vt.set(12, (void*)&lab::MockU32<12, uint32_t>::fn);
    lab::g_retPtrs.assign({(void*)geoA, (void*)geoB});
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geoA, sizeof geoA); sc.add(geoB, sizeof geoB);
    sc.add(holderA, sizeof holderA); sc.add(holderB, sizeof holderB);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geoA, sizeof geoA); lab::fill(c.rng, geoB, sizeof geoB);
        lab::fill(c.rng, holderA, sizeof holderA); lab::fill(c.rng, holderB, sizeof holderB);
        sys.fill(c.rng);
        lab::putp(geoA, 0x18, holderA);
        lab::putp(geoB, 0x18, holderB);
        lab::putp(holderA, 0, vt.slot);
        lab::putp(holderB, 0, vt.slot);
        if (c.rng.coin()) lab::put32(self, 0x241, 0);                 // no previous record
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        const uint32_t size = c.rng.below(3) == 0 ? 0u : c.rng.u32(); // 0 = clear
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, size); }, [&] { return h2::impl::ZBoid_vf219(self, nullptr, a1, a2, a3, size); });
    }
    lab::g_retPtrs.clear();
}
