// Differential test: CWeaponAmmo_Save (0x00561390, __thiscall, 1 stack arg, RET 4) against the original. g_pSysInterface = the SysIf fixture (engine at +0x98 = the ECX of
// 0x00424310). Mocked (all __thiscall RET 4): 0x0042BDC0 / 0x0042BE00 (log the stream and the value, random EAX), 0x0042BE80 (logs the stream, the pointer and the 12 bytes behind
// it, random EAX: the function's EAX is that value with AL = 1), 0x00424310 (logs engine and geometry, returns a random ref). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/weapons/CWeaponAmmo_Save.cpp"

namespace {
uint32_t __fastcall T561390_M42BE80(void* self, void*, const uint32_t* v) {
    lab::rec(0x0042BE80, self, (uint32_t)(uintptr_t)v, v[0], v[1], v[2]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00561390, 337, CWeaponAmmo_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00561390;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&T561390_M42BE80);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x005613A7, 0x005613B7, 0x005613C7, 0x005613D7, 0x005613E7, 0x005613F7, 0x00561405, 0x0056141A, 0x00561422, 0x0056143A, 0x00561442,
              0x00561459, 0x00561461, 0x00561479, 0x00561481, 0x0056148F, 0x0056149D, 0x005614AB, 0x005614B9, 0x005614C7, 0x005614D5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x170];
    alignas(16) uint8_t strm[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::CWeaponAmmo_Save(self, nullptr, strm); });
    }
}
