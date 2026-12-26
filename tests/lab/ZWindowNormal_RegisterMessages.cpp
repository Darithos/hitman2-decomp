// Differential test: ZWindowNormal_RegisterMessages (0x004CCD00) against the original code. Global fixture: g_pSysInterface (0x006A8C64) points at a mock block whose +0x98 holds the engine
// object (any pointer, only passed on as ECX). The callee 0x004206E0 (__thiscall, RET 16, four stack arguments: two .data addresses, 0, 0xA0) is mocked at its call site 0x004CCD1F; the log
// records ECX and all four arguments. The 16-bit store at this+0x9F and EAX = the callee's result (all 32 bits) are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZWindowNormal_RegisterMessages.cpp"

LAB_TEST(0x004CCD00, 45, ZWindowNormal_RegisterMessages) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004CCD00;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, void*, uint32_t, void*, uint32_t>::fn);
    cm.sites({0x004CCD1F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWindowNormal_RegisterMessages(self, nullptr); });
    }
}
