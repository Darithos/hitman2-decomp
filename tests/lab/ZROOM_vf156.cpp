// Differential test: ZROOM_vf156 (0x0044F060) against the original code. Same structure as the ZROOM_vf157 test: global fixture g_pSysInterface (sysif.h; +0x98 = the engine object is ECX of
// the mocked 0x00424300), obj (arg 1) -> +0x54 = P (or null) -> +0xC = Q -> +0x23 (unaligned dword) is 0x200015 or not. Mocked: 0x0043FF30 (RET 12, three args; it may rewrite obj+0x54 and
// this's vtable pointer: both are read AFTER the call), 0x00424300 (RET 4; it may swap this's vtable pointer: the original keeps the one read before) and this's slot 0x33C = index 207
// (RET 4; its only real target 0x0044EE70 writes EAX on every path, so the mock returns a full random EAX). Two vtables (A/B) with different log ids for slot 207 detect a re-read.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZROOM_vf156.cpp"

namespace {
struct Chaos {
    uint8_t* self = nullptr;
    uint8_t* obj = nullptr;
    lab::MockVT* vtA = nullptr;
    lab::MockVT* vtB = nullptr;
    void apply(uint32_t r) {
        if (r & 1) lab::putp(self, 0, (lab::get32(self, 0) == (uint32_t)(uintptr_t)vtA->slot) ? (void*)vtB->slot : (void*)vtA->slot);
        if (r & 2) lab::put32(obj, 0x54, 0);
    }
} g_ch;

uint32_t __fastcall M43FF30(void* self, void*, void* a, uint32_t b, uint32_t d) {
    lab::rec(0x43FF30, self, a, b, d);
    const uint32_t r = lab::ret32();
    g_ch.apply(r & (r >> 4));
    return lab::ret32();
}
uint32_t __fastcall M424300(void* self, void*, void* a) {
    lab::rec(0x424300, self, a);
    g_ch.apply(lab::ret32() & lab::ret32() & 1u);                                // only the vtable swap
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044F060, 80, ZROOM_vf156) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);        // EAX = 0 / obj->+0x54 / the slot-207 result
    const Fn original = (Fn)0x0044F060;
    lab::CallMocks cm;
    cm.mock(0x0043FF30, (void*)&M43FF30);
    cm.mock(0x00424300, (void*)&M424300);
    cm.sites({0x0044F075, 0x0044F09C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB;
    vtA.set(0x33C / 4, (void*)&lab::MockU32<207, uint32_t>::fn);
    vtB.set(0x33C / 4, (void*)&lab::MockU32<0x207, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x80];
    alignas(16) uint8_t P[0x40];
    alignas(16) uint8_t Q[0x60];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(P, sizeof P);
    sc.add(Q, sizeof Q);
    sys.declare(sc);
    g_ch.self = self; g_ch.obj = obj; g_ch.vtA = &vtA; g_ch.vtB = &vtB;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, P, sizeof P);
        lab::fill(c.rng, Q, sizeof Q);
        sys.fill(c.rng);
        lab::putp(self, 0, (c.rng.u32() & 1) ? (void*)vtA.slot : (void*)vtB.slot);
        lab::putp(obj, 0x54, (c.rng.below(5) == 0) ? nullptr : (void*)P);
        lab::putp(P, 0x0C, Q);
        if (c.rng.below(3) != 0) lab::put32(Q, 0x23, 0x00200015u);               // the type id (unaligned dword); else random
        else if (c.rng.below(2) == 0) lab::put32(Q, 0x23, 0x00200014u);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, a2, a3); }, [&] { return h2::impl::ZROOM_vf156(self, nullptr, obj, a2, a3); });
    }
}
