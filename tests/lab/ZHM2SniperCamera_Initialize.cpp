// Differential test: ZHM2SniperCamera_Initialize (0x004F3C30) against the original code. __thiscall(this, rec, ref2), RET 8, EAX = 0 when ref2 == 0, else the result of the 2nd 0x00424330 call.
// Direct calls mocked: 0x004F3420 (RET 4, 0x004F3C5F), 0x00424330 (1 arg; own mock: returns 0 or a pointer to a mock geometry object whose vtable has slot 20; sites 0x004F3C87 / 0x004F3CB7).
// `this` has a MockVT (slot 155, 1 stack arg, vtable stored by the constructor = 0x006548C8). Global g_pSysInterface 0x006A8C64 is a pointer fixture (lab::SysIf).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHM2SniperCamera_Initialize.cpp"

namespace {
uint8_t* g_sn_obj = nullptr;
uint32_t __fastcall sn_M424330(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424330, ecxv, a);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_sn_obj));
}
} // namespace

LAB_TEST(0x004F3C30, 143, ZHM2SniperCamera_Initialize) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t);
    const Fn original = (Fn)0x004F3C30;
    lab::CallMocks cm;
    cm.mock(0x004F3420, (void*)&lab::MockU32<0x004F3420, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&sn_M424330);
    cm.sites({0x004F3C5F, 0x004F3C87, 0x004F3CB7});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t rec[0x20];
    alignas(16) uint8_t obj[0x40];
    g_sn_obj = obj;
    lab::MockVT vt, ovt;
    vt.set(155, (void*)&lab::MockU32<155, uint32_t>::fn);
    ovt.set(20, (void*)&lab::MockU32<20, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(obj, 0, ovt.slot);
        const uint32_t ref2 = (c.rng.u32() & 1) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, rec, ref2); }, [&] { return h2::impl::ZHM2SniperCamera_Initialize(self, nullptr, rec, ref2); });
    }
}
