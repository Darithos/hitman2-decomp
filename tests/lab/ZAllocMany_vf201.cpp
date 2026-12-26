// Differential test: ZAllocMany_vf201 (0x00498750) against the original code. EAX is compared in full (`mov al,1` leaves bits 8..31 = the old value or the 0x00424310 result). Direct call
// 0x00424310 mocked; virtual slot 30 of this (no args) mocked. Cases: argument equal to this+0x6E (no change), old zero / non-zero. Global fixture: 0x006A8C64 through tests/lab/sysif.h.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZAllocMany_vf201.cpp"

LAB_TEST(0x00498750, 58, ZAllocMany_vf201) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00498750;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00498775});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(30, (void*)&lab::MockU32<30>::fn);
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        const uint32_t pick = c.rng.below(4);
        const uint32_t old = lab::get32(self + 0x6E, 0);
        uint32_t arg = c.rng.u32();
        if (pick == 0) arg = old;                                  // unchanged: the early exit with EAX = old
        else if (pick == 1) { const uint32_t z = 0; memcpy(self + 0x6E, &z, 4); }   // old == 0: no vf30
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZAllocMany_vf201(self, nullptr, arg); });
    }
}
