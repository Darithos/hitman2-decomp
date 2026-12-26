// Differential test: ZLIST_vf134 (0x00445430) against the original code, entry EAX included (lab::EaxThunk: the original returns the caller's EAX when this+0x1C is null). Globals:
// 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object, only passed to the mocked GeomRefToPtr 0x00424330 (RET 4; null or a child object)). The list object at
// this+0x1C has a mock vtable: slot 18 = begin(&iter) (writes the whole 12-byte iterator, decides how many elements next() delivers), slot 21 = next(&iter): logs the iterator
// CONTENTS and returns a pointer to one of two element blocks (dword reference at +0, words at +4 / +6) or 0 when the elements are used up. The child objects' slot 70 (3 args)
// logs the word that was passed: the second argument's LOW BYTE chooses +4 or +6 (values with a zero low byte but other bits set are driven). There are two list objects with
// different slot ids; mocks randomly SWAP this+0x1C, g_pSysInterface and rewrite the element words (the original reads the word AFTER the GeomRefToPtr call).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZLIST_vf134.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* lstA = nullptr;
    uint8_t* lstB = nullptr;
    uint8_t* blk2 = nullptr;
    uint8_t* elem[2] = {nullptr, nullptr};
    int left = 0;
    void apply(uint32_t r) {
        if (r & 1) lab::putp(self, 0x1C, (lab::get32(self, 0x1C) == (uint32_t)(uintptr_t)lstA) ? (void*)lstB : (void*)lstA);
        if (r & 2) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2);
        if (r & 4) { lab::put32(elem[0], 4, lab::ret32()); lab::put32(elem[1], 4, lab::ret32()); }
    }
} g_ch;

template <unsigned ID> void __fastcall Begin(void* self, void*, uint32_t* it) {         // vf18 (RET 4)
    lab::rec(ID, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    g_ch.left = (int)(lab::ret32() % 4);
    g_ch.apply(lab::ret32() & lab::ret32() & lab::ret32());
}
template <unsigned ID> void* __fastcall Next(void* self, void*, uint32_t* it) {         // vf21 (RET 4)
    lab::rec(ID, self, it[0], it[1], it[2]);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    void* r = nullptr;
    if (g_ch.left > 0) { --g_ch.left; r = g_ch.elem[lab::ret32() & 1]; }
    g_ch.apply(lab::ret32() & lab::ret32() & lab::ret32());
    return r;
}
void* __fastcall M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x424330, self, ref);
    g_ch.apply(lab::ret32() & lab::ret32());
    return lab::retPtr();
}
uint32_t __fastcall M70(void* self, void*, uint32_t a, uint32_t b, uint32_t c2) {
    lab::rec(70, self, a, b, c2);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00445430, 135, ZLIST_vf134) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x00445430);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x00445474});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, vtObj;
    vtA.set(18, (void*)&Begin<18>);  vtA.set(21, (void*)&Next<21>);
    vtB.set(18, (void*)&Begin<0x118>); vtB.set(21, (void*)&Next<0x121>);
    vtObj.set(70, (void*)&M70);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t lstA[0x40];
    alignas(16) uint8_t lstB[0x40];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t elemA[0x20];
    alignas(16) uint8_t elemB[0x20];
    alignas(16) uint8_t blk2[0x200];
    alignas(16) uint8_t engine2[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lstA, sizeof lstA);
    sc.add(lstB, sizeof lstB);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(elemA, sizeof elemA);
    sc.add(elemB, sizeof elemB);
    sc.add(blk2, sizeof blk2);
    sc.add(engine2, sizeof engine2);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.self = self; g_ch.lstA = lstA; g_ch.lstB = lstB; g_ch.blk2 = blk2; g_ch.elem[0] = elemA; g_ch.elem[1] = elemB;
    lab::g_retPtrs = {nullptr, objA, objB, objA};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, lstA, sizeof lstA);
        lab::fill(c.rng, lstB, sizeof lstB);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, elemA, sizeof elemA);
        lab::fill(c.rng, elemB, sizeof elemB);
        lab::fill(c.rng, blk2, sizeof blk2);
        lab::fill(c.rng, engine2, sizeof engine2);
        sys.fill(c.rng);
        lab::putp(lstA, 0, vtA.slot);
        lab::putp(lstB, 0, vtB.slot);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(objB, 0, vtObj.slot);
        lab::putp(blk2, 0x98, engine2);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);                 // a mock may have switched the global in the previous case
        const uint32_t k = c.rng.below(8);
        lab::putp(self, 0x1C, k == 0 ? nullptr : (k & 1) ? (void*)lstA : (void*)lstB);
        const uint32_t a1 = c.rng.u32();
        const uint32_t m = c.rng.below(5);
        const uint32_t useFirst = m == 0 ? 0u : m == 1 ? 1u : m == 2 ? 0x100u : m == 3 ? (c.rng.u32() | 0x80u) : c.rng.u32();
        const uint32_t ke = c.rng.u32();
        th.set(ke);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, useFirst); }, [&] { return h2::impl::ZLIST_vf134(self, ke, a1, useFirst); });
    }
}
