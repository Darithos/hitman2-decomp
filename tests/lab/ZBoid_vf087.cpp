// Differential test: ZBoid_vf087 (0x004F6EC0) against the original code. Global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf (the +0x98 object is ECX of both
// RegisterZMsg calls). Direct calls mocked: 0x004206E0 (__thiscall, 4 stack args: three of them are addresses of globals, logged as numbers; the result's low 16 bits equal
// the low 16 bits of arg1 in about half of the calls, so the two `cmp di,ax` branches are both driven) and 0x0043E7D0 (__stdcall, 2 args, scripted EAX). Virtual slots 203/204 of
// `this` log their argument.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBoid_vf087.cpp"

namespace {
uint32_t g_id = 0;
uint32_t __fastcall M4206E0(void* self, void*, uint32_t a, uint32_t b, uint32_t cc, uint32_t d) {
    lab::rec(0x004206E0, self, a, b, cc, d);
    const uint32_t r = lab::ret32();
    return (r & 1) ? ((r & 0xFFFF0000u) | (g_id & 0xFFFFu)) : r;
}
uint32_t __fastcall M43E7D0(void* s, void*, uint32_t a, uint32_t b) {      // __thiscall like the real ZGEOM_vf087: ECX = the caller's this, logged
    lab::rec(0x0043E7D0, s, a, b);
    return lab::ret32();
}
}

LAB_TEST(0x004F6EC0, 141, ZBoid_vf087) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004F6EC0;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.mock(0x0043E7D0, (void*)&M43E7D0);
    cm.sites({0x004F6EE1, 0x004F6F02, 0x004F6F29, 0x004F6F42});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(204, (void*)&lab::MockU32<204, uint32_t>::fn);
    vt.set(203, (void*)&lab::MockU32<203, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        const uint32_t id = c.rng.u32();
        const uint32_t arg = c.rng.u32();
        g_id = id;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, id, arg); }, [&] { return h2::impl::ZBoid_vf087(self, nullptr, id, arg); });
    }
}
