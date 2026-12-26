// Differential test: ZWINOBJ_vf133 (0x004B9CA0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf) whose +0x18A0 points at a holder block whose +0x18 is the allocator
// object (only the ECX of the three release calls). Lab v2 call mocks: 0x00614B10 / 0x00614B30 / 0x00614B50 (__thiscall(alloc, ptr, count), RET 8; random FULL EAX: the last one is returned),
// 0x004B9C30 (a CDECL mock without ECX use: the original reaches it with an arbitrary ECX that the real callee overwrites; returns 0 or non-zero), virtual slot 129 of this (1 arg).
// The fields the branches test are set explicitly: +0x30 / +0x3C / +0x40 zero or non-zero, the flag byte +0x96 zero or not, the count +0x38 small (0..4) so the loop stays short.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINOBJ_vf133.cpp"

namespace {
typedef uint32_t U;
lab::Scene* g_sc = nullptr;
lab::SysIf* g_sys2 = nullptr;
// The release mocks may re-point g_pSysInterface at a SECOND sysinterface (half of the time): the function re-reads it before each release (reset to the first one every case).
void maybeRepoint() { if (lab::ret32() & 1) g_sc->globalPtr(0x006A8C64, g_sys2->blk, 0); }
template <unsigned ADDR> uint32_t __fastcall MFree(void* self, void*, U a, U b) {
    lab::rec(ADDR, self, a, b);
    maybeRepoint();
    return lab::ret32();
}
uint8_t* g_self = nullptr;
uint8_t* g_list2 = nullptr;
uint32_t __fastcall M129(void* self, void*, U item) {              // the loop body: this+0x38 (the count) and this+0x3C (the list) are re-read after it, so the callee may change them
    lab::rec(129, self, item);
    const U z = lab::ret32();
    if ((z & 3) == 0) lab::put32(g_self, 0x38, (z >> 8) % 5);
    if ((z & 0x30) == 0) lab::putp(g_self, 0x3C, g_list2);
    return lab::ret32();
}
uint32_t __cdecl M4B9C30() {
    lab::rec(0x004B9C30, nullptr);
    const U r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x004B9CA0, 196, ZWINOBJ_vf133) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004B9CA0;
    lab::MockVT ovt;
    ovt.set(129, (void*)&M129);
    lab::CallMocks cm;
    cm.mock(0x00614B10, (void*)&MFree<0x00614B10>);
    cm.mock(0x00614B30, (void*)&MFree<0x00614B30>);
    cm.mock(0x00614B50, (void*)&MFree<0x00614B50>);
    cm.mock(0x004B9C30, (void*)&M4B9C30);
    cm.sites({0x004B9CCF, 0x004B9CF1, 0x004B9D2A, 0x004B9D56});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100], holder[0x40], alloc[0x40], list[0x40], list2[0x40], holder2[0x40], alloc2[0x40];
    g_self = self;
    g_list2 = list2;
    lab::SysIf sys, sys2;
    lab::Scene sc;
    g_sc = &sc;
    g_sys2 = &sys2;
    sc.add(holder2, sizeof holder2);
    sc.add(alloc2, sizeof alloc2);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sc.add(self, sizeof self);
    sc.add(holder, sizeof holder);
    sc.add(alloc, sizeof alloc);
    sc.add(list, sizeof list);
    sc.add(list2, sizeof list2);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::fill(c.rng, list, sizeof list);
        lab::fill(c.rng, list2, sizeof list2);
        lab::fill(c.rng, holder2, sizeof holder2);
        lab::fill(c.rng, alloc2, sizeof alloc2);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                        // reset: a mock of the previous case may have re-pointed it
        lab::putp(self, 0, ovt.slot);
        lab::putp(holder, 0x18, alloc);
        lab::putp(sys.blk, 0x18A0, holder);
        lab::putp(holder2, 0x18, alloc2);
        lab::putp(sys2.blk, 0x18A0, holder2);
        if (c.rng.below(4) == 0) lab::put32(self, 0x30, 0);
        if (c.rng.below(4) == 0) lab::put32(self, 0x40, 0);
        if (c.rng.below(4) == 0) lab::putp(self, 0x3C, nullptr); else lab::putp(self, 0x3C, list);
        lab::put32(self, 0x38, c.rng.below(5));
        self[0x96] = c.rng.below(3) == 0 ? static_cast<uint8_t>(1 + c.rng.below(255)) : 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINOBJ_vf133(self, nullptr); });
    }
}
