// Differential test: ZBloodSplatters_vf006 (0x0044D7B0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine object at +0x98 is `sys.engine`).
// Mocked direct calls: 0x00422270 (plain RET, returns ECX+0x1C4B: the mock logs ECX and does the same lea, so the "log object" lies inside sys.engine and carries a mock vtable there),
// 0x00424310 (__thiscall, 1 stack arg) and 0x0044C110 (__thiscall, 1 stack arg, AL result with random upper bits). The virtual call is slot 24 of the log object (3 stack args).
// The original writes only AL after the 0x0044C110 call: EAX bits 8..31 are whatever the callee left, so the lab compares all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBloodSplatters_vf006.cpp"

namespace {
uint32_t __fastcall LogObjMock(void* self, void*) {                 // 0x00422270: lea eax,[ecx+0x1C4B] ; ret
    lab::rec(0x00422270, self);
    return (uint32_t)(uintptr_t)self + 0x1C4Bu;
}
uint32_t __fastcall CalleeMock(void* self, void*, uint32_t a) {     // 0x0044C110: AL result, junk above it
    lab::rec(0x0044C110, self, a);
    uint32_t r = lab::ret32();
    if (r & 1) r &= 0xFFFFFF00u;                                    // AL == 0 about half of the time (upper junk kept)
    return r;
}
}

LAB_TEST(0x0044D7B0, 79, ZBloodSplatters_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);              // typed as a full uint32_t: all 32 bits of EAX are compared
    const Fn original = (Fn)0x0044D7B0;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&LogObjMock);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x0044C110, (void*)&CalleeMock);
    cm.sites({0x0044D7C0, 0x0044D7D8, 0x0044D7EF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::MockVT logVt;
    logVt.set(24, (void*)&lab::MockU32<24, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0x1C4B, logVt.slot);                  // the log object (engine+0x1C4B) has a vtable pointer at its dword 0
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZBloodSplatters_vf006(self, nullptr, arg); });
    }
}
