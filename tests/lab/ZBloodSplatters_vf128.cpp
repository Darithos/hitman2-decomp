// Differential test: ZBloodSplatters_vf128 (0x0044D3B0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x18A0 holds a manager object `mgr`
// (vtable slot 31) whose +0x18 holds a `holder` object (vtable slots 14 and 47). All three virtual calls are mocks (zero about half of the time so every branch is driven); this+8 points at an
// object read at +0x68, this+0x54 at the dword array the loop stores into, this+0x20 is the (small) loop count. EAX is compared in full (count / zero result).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZBloodSplatters_vf128.cpp"

LAB_TEST(0x0044D3B0, 122, ZBloodSplatters_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044D3B0;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t obj8[0x80];
    alignas(16) uint8_t arr[0x40];
    alignas(16) uint8_t mgr[0x40];
    alignas(16) uint8_t holder[0x40];
    lab::MockVT mgrVt, holderVt;
    mgrVt.set(31, (void*)&lab::MockZ<31, uint32_t>::fn);
    holderVt.set(14, (void*)&lab::MockZ<14, uint32_t, uint32_t>::fn);
    holderVt.set(47, (void*)&lab::MockZ<47, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj8, sizeof obj8);
    sc.add(arr, sizeof arr);
    sc.add(mgr, sizeof mgr);
    sc.add(holder, sizeof holder);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj8, sizeof obj8);
        lab::fill(c.rng, arr, sizeof arr);
        lab::fill(c.rng, mgr, sizeof mgr);
        lab::fill(c.rng, holder, sizeof holder);
        sys.fill(c.rng);
        lab::putp(mgr, 0, mgrVt.slot);
        lab::putp(mgr, 0x18, holder);
        lab::putp(holder, 0, holderVt.slot);
        lab::putp(sys.blk, 0x18A0, mgr);
        lab::putp(self, 8, obj8);
        lab::putp(self, 0x54, arr);
        lab::put32(self, 0x20, c.rng.below(7));                       // 0 (immediate return) .. 6 iterations
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZBloodSplatters_vf128(self, nullptr); });
    }
}
