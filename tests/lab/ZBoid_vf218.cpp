// Differential test: ZBoid_vf218 (0x004F6700) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; only the +0x98 pointer value is passed on).
// The direct call 0x00424330 (__thiscall, 1 stack arg) is mocked: it returns one of two mock "geometry objects" (never null: the original dereferences the result), each holding at +8 a
// pointer to a data block whose +0x40/+0x44/+0x48 dwords are copied into this. The fields at +0x1C9/+0x1CD/+0x221.. are odd-offset dwords: this is a plain random block.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoid_vf218.cpp"

LAB_TEST(0x004F6700, 164, ZBoid_vf218) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);   // EAX = [obj+8]+0x40 (set path) or the old +0x221 (clear path)
    const Fn original = (Fn)0x004F6700;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x004F6742});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x240];
    alignas(16) uint8_t geoA[0x20], geoB[0x20];
    alignas(16) uint8_t dataA[0x60], dataB[0x60];
    lab::g_retPtrs.assign({(void*)geoA, (void*)geoB});
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(geoA, sizeof geoA); sc.add(geoB, sizeof geoB);
    sc.add(dataA, sizeof dataA); sc.add(dataB, sizeof dataB);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, geoA, sizeof geoA); lab::fill(c.rng, geoB, sizeof geoB);
        lab::fill(c.rng, dataA, sizeof dataA); lab::fill(c.rng, dataB, sizeof dataB);
        sys.fill(c.rng);
        lab::putp(geoA, 8, dataA);
        lab::putp(geoB, 8, dataB);
        if (c.rng.coin()) lab::put32(self, 0x221, 0);                 // no previous record
        const uint32_t ref = c.rng.u32();
        const uint32_t size = c.rng.coin() ? 0u : c.rng.u32();        // 0 = clear
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref, size); }, [&] { return h2::impl::ZBoid_vf218(self, nullptr, ref, size); });
    }
    lab::g_retPtrs.clear();
}
