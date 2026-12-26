// Differential test: FUN_004d0ff0 (0x004D0FF0, __thiscall, stream, RET 4) against the original code. Direct callees mocked: stream operators 0x0042BDC0 (twice: tag 0, then the converted
// reference), 0x0042BEC0, 0x0042BE00 (byte from this+0x30, zero-extended; all return the stream like the real ones) and 0x00424300 (engine object = [g_pSysInterface+0x98], this[4];
// random EAX). Global fixture: g_pSysInterface (sysif.h). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004d0ff0.cpp"

namespace {
uint32_t __fastcall MDC0(void* self, void*, uint32_t a) { lab::rec(0x42BDC0, self, a); return (uint32_t)(uintptr_t)self; }
uint32_t __fastcall MEC0(void* self, void*, uint32_t a) { lab::rec(0x42BEC0, self, a); return (uint32_t)(uintptr_t)self; }
uint32_t __fastcall ME00(void* self, void*, uint32_t a) { lab::rec(0x42BE00, self, a); return (uint32_t)(uintptr_t)self; }
}

LAB_TEST(0x004D0FF0, 76, FUN_004d0ff0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004D0FF0;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&MDC0);
    cm.mock(0x0042BEC0, (void*)&MEC0);
    cm.mock(0x0042BE00, (void*)&ME00);
    cm.mock(0x00424300, (void*)&lab::MockU32<0x00424300, uint32_t>::fn);
    cm.sites({0x004D0FFC, 0x004D1007, 0x004D1014, 0x004D1028, 0x004D1030});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_004d0ff0(self, nullptr, stream); });
    }
}
