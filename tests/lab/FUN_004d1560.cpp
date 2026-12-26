// Differential test: FUN_004d1560 (0x004D1560, __thiscall, stream, RET 4) against the original code. Direct callees mocked: stream operators 0x0042BDC0 (twice: tag 1, then the
// converted reference), 0x0042BEC0, 0x0042BE80 (all return the stream like the real ones: EAX = ECX) and 0x00424300 (engine object = [g_pSysInterface+0x98], this[4]; random EAX).
// Global fixture: g_pSysInterface (sysif.h). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004d1560.cpp"

namespace {
uint32_t __fastcall MDC0(void* self, void*, uint32_t a) { lab::rec(0x42BDC0, self, a); return (uint32_t)(uintptr_t)self; }
uint32_t __fastcall MEC0(void* self, void*, uint32_t a) { lab::rec(0x42BEC0, self, a); return (uint32_t)(uintptr_t)self; }
uint32_t __fastcall ME80(void* self, void*, uint32_t a) { lab::rec(0x42BE80, self, a); return (uint32_t)(uintptr_t)self; }
}

LAB_TEST(0x004D1560, 74, FUN_004d1560) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D1560;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&MDC0);
    cm.mock(0x0042BEC0, (void*)&MEC0);
    cm.mock(0x0042BE80, (void*)&ME80);
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);
    cm.sites({0x004D156C, 0x004D1577, 0x004D1582, 0x004D1596, 0x004D159E});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d1560(self, nullptr, stream); });
    }
}
