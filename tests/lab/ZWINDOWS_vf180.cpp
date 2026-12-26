// Differential test: ZWINDOWS_vf180 (0x004BDD40) against the original code (the this->0x64 == child exit returns EAX == child: the original loads it with mov eax,[esi+0x64] first).
//  * global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf; the original reads the global TWICE (before each 0x00424310 call), so the first mocked 0x00424310 call sometimes re-points the
//    global at a second system-interface block (the Scene is reset every case with globalPtr): a version that reads it once passes a different ECX to the second call;
//  * 0x00424310 (GeomPtrToRef, __thiscall, 1 stack arg) is mocked: logs ECX = helper and the argument, scripted full-EAX result, and sometimes changes this->0x64 (the original re-reads it after both calls);
//  * 0x004BE970 (message constructor, __thiscall, 1 arg, RET 4) writes only [this] = its argument like the real one; sometimes it swaps the vtable pointer of `this` for another table (slot 176 then logs
//    another tag): the original reads the vtable at three distinct moments (before call 1, before call 2, after the store of this->0x64 before call 3);
//  * this->vf176 (four stack dwords, RET 0x10) logs (this, flag, dwords) so the by-value message layout built on the stack is compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf180.cpp"

namespace {
uint8_t* g_self = nullptr;
lab::Scene* g_sc = nullptr;
lab::SysIf* g_sys2 = nullptr;
void* g_altSlots = nullptr;

uint32_t __fastcall M424310(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424310, ecxv, a);
    const uint32_t r = lab::ret32();
    if ((r & 3u) == 0u) lab::put32(g_self, 0x64, lab::ret32());
    if ((r & 12u) == 0u) g_sc->setG<uint32_t>(0x006A8C64, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_sys2->blk)));
    return lab::ret32();
}
uint32_t __fastcall M4BE970(void* msg, void*, uint32_t a) {
    lab::rec(0x004BE970, nullptr, a);
    lab::put32(msg, 0, a);
    const uint32_t r = lab::ret32();
    if ((r & 7u) == 0u) lab::putp(g_self, 0, g_altSlots);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(msg));
}
} // namespace

LAB_TEST(0x004BDD40, 182, ZWINDOWS_vf180) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BDD40;
    lab::MockVT selfVt, altVt;
    selfVt.set(176, (void*)&lab::MockU32<176, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    altVt.set(176, (void*)&lab::MockU32<9176, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    g_altSlots = altVt.slot;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x004BE970, (void*)&M4BE970);
    cm.sites({0x004BDD61, 0x004BDD75, 0x004BDD89, 0x004BDD96, 0x004BDDAD, 0x004BDDB6, 0x004BDDD4, 0x004BDDDD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    g_self = self;
    lab::SysIf sys, sys2;
    g_sys2 = &sys2;
    lab::Scene sc;
    g_sc = &sc;
    sc.add(self, sizeof self);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                          // undo a re-pointing of the previous case
        lab::putp(self, 0, selfVt.slot);
        uint32_t child = c.rng.u32();
        if (c.rng.below(5) == 0) lab::put32(self, 0x64, child);                        // the early exit
        else if (c.rng.below(10) == 0) lab::put32(self, 0x64, child ^ 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, child); }, [&] { return h2::impl::ZWINDOWS_vf180(self, nullptr, child); });
    }
    g_sc = nullptr;
}
