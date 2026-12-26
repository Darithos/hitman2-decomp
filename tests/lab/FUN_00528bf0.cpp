// Differential test: FUN_00528bf0 (0x00528BF0, Load method, thiscall RET 4) against the original code. Global g_pSysInterface (0x006A8C64) is a pointer fixture (lab::SysIf: engine object at +0x98).
// Direct callees mocked: 0x0042BDE0 twice (__thiscall, ECX = the stream, one stack argument = a pointer the callee WRITES a dword through: first the original's own stack argument slot
// (a local in the reimplementation: not logged, the value comes back through the 0x00424330 argument), then this+0x14 (a post-state compare)) and 0x00424330 (__thiscall, ECX = engine
// object, one stack argument = the loaded dword; real target RET 4). EAX = (r & 0xFFFFFF00) | 1 compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00528bf0.cpp"

namespace {
uint32_t __fastcall MRead(void* stream, void*, uint32_t* p) {            // 0x0042BDE0: the pointer is not logged (the first one is a stack address that differs per run)
    lab::rec(0x0042BDE0, stream);
    *p = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00528BF0, 63, FUN_00528bf0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00528BF0;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&MRead);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x00528BFF, 0x00528C15, 0x00528C23});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_00528bf0(self, nullptr, stream); });
    }
}
