// Differential test: FUN_004d1040 (0x004D1040, __thiscall, stream, RET 4) against the original code. Direct callees mocked: the stream operators 0x0042BEE0 / 0x0042BE20 (stream, pointer
// into this; return the stream like the real ones), 0x0042BDE0 (stream, out pointer: writes a random dword through it; the pointer itself is a stack address and is not logged) and
// 0x00424320 (engine object = [g_pSysInterface+0x98], ref; full random EAX, stored at this+4). Global fixture: g_pSysInterface (sysif.h). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004d1040.cpp"

namespace {
uint32_t __fastcall MEE0(void* self, void*, uint32_t a) { lab::rec(0x42BEE0, self, a); return (uint32_t)(uintptr_t)self; }
uint32_t __fastcall ME20(void* self, void*, uint32_t a) { lab::rec(0x42BE20, self, a); return (uint32_t)(uintptr_t)self; }
uint32_t __fastcall MDE0(void* self, void*, uint32_t* out) { *out = lab::ret32(); lab::rec(0x42BDE0, self, *out); return (uint32_t)(uintptr_t)self; }
}

LAB_TEST(0x004D1040, 74, FUN_004d1040) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D1040;
    lab::CallMocks cm;
    cm.mock(0x0042BEE0, (void*)&MEE0);
    cm.mock(0x0042BE20, (void*)&ME20);
    cm.mock(0x0042BDE0, (void*)&MDE0);
    cm.mock(0x00424320, (void*)&lab::MockU32<0x00424320, uint32_t>::fn);
    cm.sites({0x004D104E, 0x004D1059, 0x004D1065, 0x004D107B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t stream[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d1040(self, nullptr, stream); });
    }
}
