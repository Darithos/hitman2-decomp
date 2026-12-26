// Differential test: CEndCredits_ReadInput (0x00551110; thiscall, one stack argument (unread), RET 4) against the original. Global fixture: g_pSysInterface (lab::SysIf).
// Direct callees mocked (arity from each callee's RET n): 0x005BDB40 IsDerivedFrom (ECX = child geom, RET 4, AL tested: upper bits random), 0x0041CBC0 IsLoading
// (ECX = engine object, RET 0, AL tested), 0x004206E0 RegisterZMsg (ECX = engine object, RET 16, random full EAX returned).
// Virtual: the window at this+0x6E, slot 21 (RET 4): GetNext(&local): logs the dword behind the pointer (a stack address is not comparable) and writes the next
// child (one of 3 child geoms) or 0 (ends the loop, rule (z)); after 6 calls it always writes 0. The child objects at [geom+0x54] (ZScrollArea) slots 48 (RET 4),
// 212 (RET 8), 218 (RET 4). The slot-48 mock sometimes rewrites this+0xA2 to another child object (the original re-reads the field before each call).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CEndCredits_ReadInput.cpp"

namespace {
alignas(16) uint8_t g_self_551110[0x100];
alignas(16) uint8_t g_win_551110[0x40];
alignas(16) uint8_t g_geom_551110[3][0x60];
alignas(16) uint8_t g_obj_551110[2][0x20];
int g_next_551110 = 0;

uint32_t __fastcall M21_551110(void* self, void*, uint32_t* p) {
    lab::rec(21, self, *p);
    const uint32_t r = lab::ret32();
    ++g_next_551110;
    *p = (g_next_551110 > 6 || (r % 4) == 0) ? 0u : (uint32_t)(uintptr_t)g_geom_551110[r % 3];
    return lab::ret32();
}
uint32_t __fastcall M48_551110(void* self, void*, uint32_t a) {
    lab::rec(48, self, a);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::putp(g_self_551110, 0xA2, g_obj_551110[(r >> 2) & 1]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00551110, 270, CEndCredits_ReadInput) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00551110;
    lab::MockVT winvt, objvt;
    winvt.set(21, (void*)&M21_551110);
    objvt.set(48, (void*)&M48_551110);
    objvt.set(212, (void*)&lab::MockU32<212, uint32_t, uint32_t>::fn);
    objvt.set(218, (void*)&lab::MockU32<218, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self_551110, sizeof g_self_551110);
    sc.add(g_win_551110, sizeof g_win_551110);
    sc.add(g_geom_551110, sizeof g_geom_551110);
    sc.add(g_obj_551110, sizeof g_obj_551110);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x005BDB40, (void*)&lab::MockBool<0x005BDB40, uint32_t>::fn);
    cm.mock(0x0041CBC0, (void*)&lab::MockBool<0x0041CBC0>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00551145, 0x00551166, 0x005511AB, 0x0055120B});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self_551110, sizeof g_self_551110);
        lab::fill(c.rng, g_win_551110, sizeof g_win_551110);
        lab::fill(c.rng, g_geom_551110, sizeof g_geom_551110);
        lab::fill(c.rng, g_obj_551110, sizeof g_obj_551110);
        sys.fill(c.rng);
        lab::putp(g_self_551110, 0x6E, g_win_551110);
        lab::putp(g_win_551110, 0, winvt.slot);
        lab::putp(g_win_551110, 8, (i % 5) == 0 ? nullptr : (void*)g_geom_551110[i % 3]);
        for (int k = 0; k < 3; ++k) lab::putp(g_geom_551110[k], 0x54, g_obj_551110[k & 1]);
        for (int k = 0; k < 2; ++k) lab::putp(g_obj_551110[k], 0, objvt.slot);
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { g_next_551110 = 0; return original(g_self_551110, 0x1234u); },
                  [&] { g_next_551110 = 0; return h2::impl::CEndCredits_ReadInput(g_self_551110, nullptr, (void*)0x1234); });
    }
}
