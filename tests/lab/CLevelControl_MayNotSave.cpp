// Differential test: CLevelControl_MayNotSave (0x00507C30, thiscall, no argument, plain RET; C++). Full EAX compared (a pointer constant or 0). Mocks: 0x00424330 (RET 4: returns the item), the item's slot 265
// (bool in AL with random upper bits), 0x00512710 (bool in AL), slot 5 of the member embedded at this+0x1D4 (zero / non-zero), 0x00422270 (returns the COM object), the COM object's slot 34 (RET 8: writes
// a zero / non-zero out value through its second argument). The signed field [this+0x245] covers > 0, 0 and negative. Global fixture: g_pSysInterface (lab::SysIf).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CLevelControl_MayNotSave.cpp"

namespace {
alignas(16) uint8_t g_item_507c30[0x40];
alignas(16) uint8_t g_com_507c30[0x40];
void* __fastcall M422270(void* self, void*) { lab::rec(0x00422270, self); return g_com_507c30; }
uint32_t __fastcall M34(void* self, void*, uint32_t a1, uint32_t* a2) {
    lab::rec(34, self, a1);
    *a2 = (lab::ret32() & 3) ? 0u : (lab::ret32() | 1u);
    lab::g_env.log.push_back(*a2 != 0);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00507C30, 206, CLevelControl_MayNotSave) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00507C30;
    alignas(16) uint8_t self[0x300];
    lab::MockVT itemvt, memvt, comvt;
    itemvt.set(265, (void*)&lab::MockBool<265>::fn);
    memvt.set(5, (void*)&lab::MockZ<5>::fn);
    comvt.set(34, (void*)&M34);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_item_507c30, sizeof g_item_507c30);
    sc.add(g_com_507c30, sizeof g_com_507c30);
    sys.declare(sc);
    lab::g_retPtrs.assign(1, g_item_507c30);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x00512710, (void*)&lab::MockBool<0x00512710>::fn);
    cm.mock(0x00422270, (void*)&M422270);
    cm.sites({0x00507C48, 0x00507C7B, 0x00507CB5});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_item_507c30, sizeof g_item_507c30);
        lab::fill(c.rng, g_com_507c30, sizeof g_com_507c30);
        lab::putp(g_item_507c30, 0, itemvt.slot);
        lab::putp(g_com_507c30, 0, comvt.slot);
        lab::putp(self, 0x1D4, memvt.slot);
        sys.fill(c.rng);
        if (c.rng.below(4) != 0) self[0x256] = 0;
        const uint32_t m = c.rng.below(4);
        lab::put32(self, 0x245, m == 0 ? 0u : m == 1 ? 1u : m == 2 ? 0xFFFFFFFFu : c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CLevelControl_MayNotSave(self, nullptr); });
    }
    lab::g_retPtrs.clear();
}
