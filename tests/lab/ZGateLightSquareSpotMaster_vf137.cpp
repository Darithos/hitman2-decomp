// Differential test: ZGateLightSquareSpotMaster_vf137 (0x4445E0) against the original code, with the g_pSysInterface global fixture (0x006A8C64).
// The list object at this+0x1C answers slot 18 (iterator init, result ignored) and slot 20 (next reference in EAX, cursor in it[0]) on the original's 12-byte iterator frame: the mocks write
// all 12 bytes and the slot-20 mock LOGS the buffer content and its `this`, so the same buffer, with the same content, and the same list object (this+0x1C re-read before every call) must be used each time.
// Mock churn: during the walk the mocks sometimes swap this+0x1C between two list objects and re-point g_pSysInterface between two system-interface fixtures (the original re-reads the global in every
// iteration; the ECX of 0x00424330 = [g_pSysInterface+0x98] is logged). 0x00424330 (GeomRefToPtr) returns one of the mock geometry objects or null; their slot 137 is mocked.
// Direct callees mocked: 0x00424330 (__thiscall, 1 stack arg) and 0x443510 (__thiscall, 1 stack arg), whose random full EAX must come back.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGateLightSquareSpotMaster_vf137.cpp"

namespace {
lab::Scene* g_sc;
uint8_t* g_self;
uint8_t* g_L[2];
lab::SysIf* g_sys[2];

void churn() {
    const uint32_t r = lab::ret32();
    if ((r % 5) == 0) lab::putp(g_self, 0x1C, g_L[(r >> 8) & 1]);
    if ((r % 4) == 1) g_sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_sys[(r >> 12) & 1]->blk);
}
uint32_t __fastcall Slot18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    for (int k = 0; k < 3; ++k) it[k] = lab::ret32();
    if ((lab::ret32() & 3) == 0) it[0] = 0;                                      // an empty list: the walk never starts
    churn();
    return lab::ret32();
}
uint32_t __fastcall Slot20(void* self, void*, uint32_t* it) {
    lab::rec(20, self, it[0], it[1], it[2]);
    for (int k = 0; k < 3; ++k) it[k] = lab::ret32();
    if ((lab::ret32() & 3) == 0) it[0] = 0;                                      // the cursor: the loop ends when it is 0
    churn();
    return lab::ret32();                                                         // the next reference, passed to 0x00424330
}
} // namespace

LAB_TEST(0x004445E0, 118, ZGateLightSquareSpotMaster_vf137) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004445E0;
    lab::MockVT vtList, vtObj;
    vtList.set(18, (void*)&Slot18);
    vtList.set(20, (void*)&Slot20);
    vtObj.set(137, (void*)&lab::MockU32<137, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x00443510, (void*)&lab::MockU32<0x00443510, uint32_t>::fn);
    cm.sites({0x0044461D, 0x00444649});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], L[2][0x20], obj[4][0x40];
    lab::SysIf sys, sys2;
    g_self = self;
    g_L[0] = L[0]; g_L[1] = L[1];
    g_sys[0] = &sys; g_sys[1] = &sys2;
    lab::g_retPtrs = {obj[0], obj[1], obj[2], obj[3], nullptr, nullptr};
    lab::Scene sc;
    g_sc = &sc;
    sc.add(self, sizeof self);
    for (auto& b : L) sc.add(b, sizeof b);
    for (auto& b : obj) sc.add(b, sizeof b);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& b : L) { lab::fill(c.rng, b, sizeof b); lab::putp(b, 0, vtList.slot); }
        for (auto& b : obj) { lab::fill(c.rng, b, sizeof b); lab::putp(b, 0, vtObj.slot); }
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                    // the mocks re-point it: reset every case
        lab::putp(self, 0x1C, L[0]);
        if (c.rng.below(8) == 0) lab::put32(self, 0x1C, 0);                      // no list object
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZGateLightSquareSpotMaster_vf137(self, nullptr, arg); });
    }
    lab::g_retPtrs.clear();
}
