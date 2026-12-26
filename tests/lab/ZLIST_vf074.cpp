// Differential test: ZLIST_vf074 (0x004451B0) against the original code. Globals: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object, only passed to the mocked
// GeomRefToPtr). Mocked: the direct calls 0x0043E4E0 (RET 0xC, 3 args) and 0x00424330 (RET 4; null or a child object), the list object's vtable (slot 18 = begin(&iter), writes the
// whole 12-byte iterator and the number of elements to deliver; slot 20 = next(&iter): logs the iterator CONTENTS, clears iter[0] when the elements are used up, returns a random
// reference) and the child objects' slot 74 (3 args). There are TWO list objects with different vtables (slot ids differ in the log): this+0x18 is re-read by the original before
// every call through it, so mocks randomly SWAP it (and g_pSysInterface) in the middle of the walk; a version that keeps the first list pointer logs the wrong slot ids.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLIST_vf074.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* lstA = nullptr;
    uint8_t* lstB = nullptr;
    uint8_t* blk2 = nullptr;
    int left = 0;
    void apply(uint32_t r, bool lists) {
        if (lists && (r & 1)) lab::putp(self, 0x18, (lab::get32(self, 0x18) == (uint32_t)(uintptr_t)lstA) ? (void*)lstB : (void*)lstA);
        if (r & 2) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2);
    }
} g_ch;

template <unsigned ID> void __fastcall Begin(void* self, void*, uint32_t* it) {         // vf18 (RET 4)
    lab::rec(ID, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    g_ch.left = (int)(lab::ret32() % 4);
    g_ch.apply(lab::ret32() & lab::ret32(), true);
}
template <unsigned ID> uint32_t __fastcall Next(void* self, void*, uint32_t* it) {      // vf20 (RET 4)
    lab::rec(ID, self, it[0], it[1], it[2]);
    if (g_ch.left > 0) { --g_ch.left; it[0] = lab::ret32() | 1u; } else it[0] = 0;
    it[1] = lab::ret32(); it[2] = lab::ret32();
    g_ch.apply(lab::ret32() & lab::ret32(), true);
    return lab::ret32();
}
uint32_t __fastcall M43E4E0(void* self, void*, uint32_t a, uint32_t b, uint32_t c2) {
    lab::rec(0x43E4E0, self, a, b, c2);
    g_ch.apply(lab::ret32() & lab::ret32(), true);
    return lab::ret32();
}
uint32_t __fastcall M74(void* self, void*, uint32_t a, uint32_t b, uint32_t c2) {
    lab::rec(74, self, a, b, c2);
    g_ch.apply(lab::ret32() & lab::ret32(), true);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004451B0, 132, ZLIST_vf074) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);          // EAX = the last call's result
    const Fn original = (Fn)0x004451B0;
    lab::CallMocks cm;
    cm.mock(0x0043E4E0, (void*)&M43E4E0);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x004451C8, 0x004451FF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, vtObj;
    vtA.set(18, (void*)&Begin<18>);  vtA.set(20, (void*)&Next<20>);
    vtB.set(18, (void*)&Begin<0x118>); vtB.set(20, (void*)&Next<0x120>);
    vtObj.set(74, (void*)&M74);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t lstA[0x40];
    alignas(16) uint8_t lstB[0x40];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t blk2[0x200];
    alignas(16) uint8_t engine2[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lstA, sizeof lstA);
    sc.add(lstB, sizeof lstB);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(blk2, sizeof blk2);
    sc.add(engine2, sizeof engine2);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.self = self; g_ch.lstA = lstA; g_ch.lstB = lstB; g_ch.blk2 = blk2;
    lab::g_retPtrs = {nullptr, objA, objB, objA};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, lstA, sizeof lstA);
        lab::fill(c.rng, lstB, sizeof lstB);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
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
        lab::putp(self, 0x18, k == 0 ? nullptr : (k & 1) ? (void*)lstA : (void*)lstB);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZLIST_vf074(self, nullptr, a1, a2, a3); });
    }
}
