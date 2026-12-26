// Differential test: ZSNDOBJ_vf082 (0x00454DF0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h; +0x14 is the value stored into the record, +0x98 the engine
// object passed as ECX to the mocked direct calls 0x00424310 and 0x004242E0). Mocked: this slots 127 (RET 4) and 9, the direct calls 0x00424310, 0x004242E0 (RET 4) and 0x00454880 (the last
// call, its full EAX is the result). The mocks sometimes change what the original reads again afterwards: this+0x18 (the record pointer, re-read three times), this+0x1C and
// g_pSysInterface (to a second block with another +0x98): a missing re-read or a stale copy shows up in the log / post-state. The `cmp eax,edx` against the address of the original's
// uninitialised stack slot is never equal here (the records are mock blocks), so that one path (skipping the store) cannot be driven.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZSNDOBJ_vf082.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* blk2 = nullptr;
    uint8_t* recB = nullptr;
    uint8_t* recA = nullptr;
    void apply(uint32_t r, bool allowRec) {
        if ((r & 3) == 0 && allowRec) lab::putp(self, 0x18, (r & 4) ? (void*)recB : (void*)recA);   // record switched to another block
        if (r & 8) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2);
    }
} g_ch;

uint32_t __fastcall M9(void* s, void*) { lab::rec(9, s); g_ch.apply(lab::ret32() & lab::ret32(), false); return lab::ret32(); }
uint32_t __fastcall M127(void* s, void*, uint32_t a) { lab::rec(127, s, a); return lab::ret32(); }
uint32_t __fastcall M424310(void* s, void*, uint32_t a) { lab::rec(0x424310, s, a); g_ch.apply(lab::ret32() & lab::ret32(), true); return lab::ret32(); }
uint32_t __fastcall M4242E0(void* s, void*, uint32_t a) { lab::rec(0x4242E0, s, a); g_ch.apply(lab::ret32() & lab::ret32(), true); return lab::ret32(); }
uint32_t __fastcall M454880(void* s, void*) { lab::rec(0x454880, s); return lab::ret32(); }
} // namespace

LAB_TEST(0x00454DF0, 120, ZSNDOBJ_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00454DF0;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x004242E0, (void*)&M4242E0);
    cm.mock(0x00454880, (void*)&M454880);
    cm.sites({0x00454E32, 0x00454E4D, 0x00454E60});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(127, (void*)&M127);
    vt.set(9, (void*)&M9);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t recA[0x80], recB[0x80];
    alignas(16) uint8_t blk2[0x200];
    alignas(16) uint8_t engine2[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(recA, sizeof recA); sc.add(recB, sizeof recB);
    sc.add(blk2, sizeof blk2);
    sc.add(engine2, sizeof engine2);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.self = self; g_ch.blk2 = blk2; g_ch.recB = recB; g_ch.recA = recA;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, recA, sizeof recA); lab::fill(c.rng, recB, sizeof recB);
        lab::fill(c.rng, blk2, sizeof blk2);
        lab::fill(c.rng, engine2, sizeof engine2);
        sys.fill(c.rng);
        lab::putp(blk2, 0x98, engine2);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);                // a mock may have switched the global to blk2 in the previous case
        lab::putp(self, 0, vt.slot);
        lab::putp(self, 0x18, c.rng.below(4) == 0 ? nullptr : (void*)recA);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSNDOBJ_vf082(self, nullptr); });
    }
}
