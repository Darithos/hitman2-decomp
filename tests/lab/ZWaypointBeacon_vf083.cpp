// Differential test: ZWaypointBeacon_vf083 (0x0050FEB0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): the call 0x004206E0 (RegisterZMsg, __thiscall,
// 4 stack args) gets ECX = sys->0x98 and the ADDRESSES of two globals (0x00687EE0, 0x0068E3D4: logged by value of the pointer). Its scripted 32-bit result is stored as a WORD at this+0x1C
// (the neighbouring bytes of the random `this` block prove that only 16 bits are written). The vtable of `this` has slot 62 (0xF8, two stack args) returning a full-EAX scripted value (the
// real target 0x0043D610 always ends in `mov eax,esi`).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZWaypointBeacon_vf083.cpp"

LAB_TEST(0x0050FEB0, 56, ZWaypointBeacon_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);                                   // EAX = the slot-62 result
    const Fn original = (Fn)0x0050FEB0;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // __thiscall, RET 16
    cm.sites({0x0050FECF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(62, (void*)&lab::MockU32<62, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWaypointBeacon_vf083(self, nullptr); });
    }
}
