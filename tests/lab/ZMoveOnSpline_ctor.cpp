// Differential test: ZMoveOnSpline_ctor (0x00591E50) against the original code. Lab v2 + global fixture g_pSysInterface (0x006A8C64, SysIf; engine object at sys+0x98).
// Mocked: base ctor 0x0043EFB0, the allocator 0x004DFA10 (__cdecl, returns null or a block pointer), helper ctors 0x00596E90 / 0x005AE590 / 0x005ADE50, the lookup 0x004206E0 (6 times).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZMoveOnSpline_ctor.cpp"

namespace {
void* __cdecl ZMOS_MAlloc(uint32_t n) { lab::rec(0x004DFA10, nullptr, n); return lab::retPtr(); }
}

LAB_TEST(0x00591E50, 575, ZMoveOnSpline_ctor) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00591E50;
    lab::CallMocks cm;
    cm.mock(0x0043EFB0, (void*)&lab::MockU32<0x0043EFB0, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x004DFA10, (void*)&ZMOS_MAlloc);
    cm.mock(0x00596E90, (void*)&lab::MockU32<0x00596E90>::fn);
    cm.mock(0x005AE590, (void*)&lab::MockU32<0x005AE590>::fn);
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.sites({0x00591E7F, 0x00591EE8, 0x00591F0D, 0x00591F32, 0x00591F56, 0x00591F7B, 0x00591FA0, 0x00591FF4, 0x0059200B, 0x00592020, 0x00592037, 0x0059204C, 0x00592067});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1C0];
    alignas(16) uint8_t b1[0x20], b2[0x20];
    lab::g_retPtrs = {nullptr, b1, b2};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZMoveOnSpline_ctor(self, nullptr, a1, a2, a3); });
    }
    lab::g_retPtrs.clear();
}
