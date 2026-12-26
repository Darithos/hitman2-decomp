// Differential test: CMapMenu_OnWindowClose (0x0053D210; thiscall, two stack arguments, RET 8) against the original. Global fixture: g_pSysInterface (lab::SysIf;
// the object at +0x1704 with its own mock vtable).
// Direct callees mocked (arity from each callee's RET n): 0x00422270 GetSceneCom (ECX = engine, RET 0, returns the com mock), 0x0041D0A0 PauseScene (ECX = engine,
// RET 4), 0x004206E0 RegisterZMsg (ECX = engine, RET 16; sometimes swaps this+0x6E to the other window: the original reads the vtable before and the receiver
// after it), 0x00409570 (ECX = [sys+0x1704], RET 8), 0x0054C320 (ECX = this, RET 8, random full EAX = the result).
// Virtual: com slot 34 (RET 8: logs the dword behind the out pointer and writes a scripted value into it), this slot 33 (RET 0: one of two ZWINDOWS mocks),
// ZWINDOWS slot 188 (RET 4), [ZWINDOWS+0x68] slot 142 (RET 0), window slot 71 (RET 12), [sys+0x1704] slot 26 (RET 4).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/CMapMenu_OnWindowClose.cpp"

namespace {
alignas(16) uint8_t g_self_53d210[0x100];
alignas(16) uint8_t g_win_53d210[2][0x20];
alignas(16) uint8_t g_wins_53d210[2][0x80];
alignas(16) uint8_t g_o68_53d210[0x20];
alignas(16) uint8_t g_com_53d210[0x20];
alignas(16) uint8_t g_ia_53d210[0x20];

void* __fastcall MCom_53d210(void* self, void*) {
    lab::rec(0x00422270, self);
    return g_com_53d210;
}
uint32_t __fastcall M34_53d210(void* self, void*, uint32_t name, uint32_t* p) {
    lab::rec(34, self, name, *p);
    *p = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall MReg_53d210(void* self, void*, uint32_t a, uint32_t b, uint32_t c3, uint32_t d) {
    lab::rec(0x004206E0, self, a, b, c3, d);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::putp(g_self_53d210, 0x6E, g_win_53d210[(r >> 2) & 1]);
    return lab::ret32();
}
void* __fastcall M33_53d210(void* self, void*) {
    lab::rec(33, self);
    return g_wins_53d210[lab::ret32() & 1];
}
} // namespace

LAB_TEST(0x0053D210, 307, CMapMenu_OnWindowClose) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0053D210;
    lab::MockVT selfvt, winvt, winvt2, winsvt, o68vt, comvt, iavt;
    selfvt.set(33, (void*)&M33_53d210);
    winvt.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    winvt2.set(71, (void*)&lab::MockU32<0x71071, uint32_t, uint32_t, uint32_t>::fn);   // a second table: shows which vtable the call went through
    winsvt.set(188, (void*)&lab::MockU32<188, uint32_t>::fn);
    o68vt.set(142, (void*)&lab::MockU32<142>::fn);
    comvt.set(34, (void*)&M34_53d210);
    iavt.set(26, (void*)&lab::MockU32<26, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self_53d210, sizeof g_self_53d210);
    sc.add(g_win_53d210, sizeof g_win_53d210);
    sc.add(g_wins_53d210, sizeof g_wins_53d210);
    sc.add(g_o68_53d210, sizeof g_o68_53d210);
    sc.add(g_com_53d210, sizeof g_com_53d210);
    sc.add(g_ia_53d210, sizeof g_ia_53d210);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&MCom_53d210);
    cm.mock(0x0041D0A0, (void*)&lab::MockU32<0x0041D0A0, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&MReg_53d210);
    cm.mock(0x00409570, (void*)&lab::MockU32<0x00409570, uint32_t, uint32_t>::fn);
    cm.mock(0x0054C320, (void*)&lab::MockU32<0x0054C320, uint32_t, uint32_t>::fn);
    cm.sites({0x0053D222, 0x0053D272, 0x0053D29B, 0x0053D2F0, 0x0053D329, 0x0053D336});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self_53d210, sizeof g_self_53d210);
        lab::fill(c.rng, g_win_53d210, sizeof g_win_53d210);
        lab::fill(c.rng, g_wins_53d210, sizeof g_wins_53d210);
        lab::fill(c.rng, g_o68_53d210, sizeof g_o68_53d210);
        lab::fill(c.rng, g_com_53d210, sizeof g_com_53d210);
        lab::fill(c.rng, g_ia_53d210, sizeof g_ia_53d210);
        sys.fill(c.rng);
        lab::putp(g_self_53d210, 0, selfvt.slot);
        lab::putp(g_self_53d210, 0x6E, g_win_53d210[i & 1]);
        lab::putp(g_win_53d210[0], 0, winvt.slot);
        lab::putp(g_win_53d210[1], 0, winvt2.slot);
        for (int k = 0; k < 2; ++k) { lab::putp(g_wins_53d210[k], 0, winsvt.slot); lab::putp(g_wins_53d210[k], 0x68, g_o68_53d210); }
        lab::putp(g_o68_53d210, 0, o68vt.slot);
        lab::putp(g_com_53d210, 0, comvt.slot);
        lab::putp(g_ia_53d210, 0, iavt.slot);
        lab::putp(sys.blk, 0x1704, g_ia_53d210);
        if ((i % 3) == 0) g_self_53d210[0x9C] = 0;
        uint32_t flag = c.rng.u32();
        if ((i & 2) == 0) flag &= 0xFFFFFF00u;
        const uint32_t id = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self_53d210, id, flag); },
                  [&] { return h2::impl::CMapMenu_OnWindowClose(g_self_53d210, nullptr, id, flag); });
    }
}
