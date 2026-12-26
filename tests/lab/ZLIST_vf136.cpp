// Differential test: ZLIST_vf136 (0x004455A0) against the original code. Globals: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object, only passed to the mocked
// GeomRefToPtr 0x00424330 (RET 4; null or a child object)). Mocked: 0x0043E8B0 (RET 8, full random EAX: it is the function's result when this+0x18 is null), the list object at
// this+0x18 (slot 18 = begin(&iter), writes the whole 12-byte iterator and decides how many elements next() delivers; slot 20 = next(&iter): logs the iterator CONTENTS, returns a
// random reference), the ARGUMENT object's slot 10 (0x28, 1 arg: zero about half of the time, else a random non-zero full value: the whole EAX is tested) and the child objects'
// slot 116 (0x1D0, 2 args). Two list objects with different slot ids: mocks randomly SWAP this+0x18 and g_pSysInterface mid-walk (the original re-reads both).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLIST_vf136.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* lstA = nullptr;
    uint8_t* lstB = nullptr;
    uint8_t* blk2 = nullptr;
    int left = 0;
    void apply(uint32_t r) {
        if (r & 1) lab::putp(self, 0x18, (lab::get32(self, 0x18) == (uint32_t)(uintptr_t)lstA) ? (void*)lstB : (void*)lstA);
        if (r & 2) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2);
    }
} g_ch;

template <unsigned ID> void __fastcall Begin(void* self, void*, uint32_t* it) {         // vf18 (RET 4)
    lab::rec(ID, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    g_ch.left = (int)(lab::ret32() % 4);
    g_ch.apply(lab::ret32() & lab::ret32());
}
template <unsigned ID> uint32_t __fastcall Next(void* self, void*, uint32_t* it) {      // vf20 (RET 4)
    lab::rec(ID, self, it[0], it[1], it[2]);
    if (g_ch.left > 0) { --g_ch.left; it[0] = lab::ret32() | 1u; } else it[0] = 0;
    it[1] = lab::ret32(); it[2] = lab::ret32();
    g_ch.apply(lab::ret32() & lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M43E8B0(void* self, void*, void* a, uint32_t b) {
    lab::rec(0x43E8B0, self, a, b);
    g_ch.apply(lab::ret32() & lab::ret32());
    return lab::ret32();
}
void* __fastcall M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x424330, self, ref);
    g_ch.apply(lab::ret32() & lab::ret32());
    return lab::retPtr();
}
uint32_t __fastcall M10(void* self, void*, uint32_t a) {
    lab::rec(10, self, a);
    g_ch.apply(lab::ret32() & lab::ret32());
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
uint32_t __fastcall M116(void* self, void*, void* a, uint32_t b) {
    lab::rec(116, self, a, b);
    g_ch.apply(lab::ret32() & lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004455A0, 143, ZLIST_vf136) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);                       // EAX = the 0x0043E8B0 result (null list) or 0
    const Fn original = (Fn)0x004455A0;
    lab::CallMocks cm;
    cm.mock(0x0043E8B0, (void*)&M43E8B0);
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x004455B3, 0x004455F9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, vtObj, vtArg;
    vtA.set(18, (void*)&Begin<18>);  vtA.set(20, (void*)&Next<20>);
    vtB.set(18, (void*)&Begin<0x118>); vtB.set(20, (void*)&Next<0x120>);
    vtObj.set(116, (void*)&M116);
    vtArg.set(10, (void*)&M10);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t lstA[0x40];
    alignas(16) uint8_t lstB[0x40];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t argObj[0x40];
    alignas(16) uint8_t blk2[0x200];
    alignas(16) uint8_t engine2[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(lstA, sizeof lstA);
    sc.add(lstB, sizeof lstB);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(argObj, sizeof argObj);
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
        lab::fill(c.rng, argObj, sizeof argObj);
        lab::fill(c.rng, blk2, sizeof blk2);
        lab::fill(c.rng, engine2, sizeof engine2);
        sys.fill(c.rng);
        lab::putp(lstA, 0, vtA.slot);
        lab::putp(lstB, 0, vtB.slot);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(objB, 0, vtObj.slot);
        lab::putp(argObj, 0, vtArg.slot);
        lab::putp(blk2, 0x98, engine2);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);                 // a mock may have switched the global in the previous case
        const uint32_t k = c.rng.below(8);
        lab::putp(self, 0x18, k == 0 ? nullptr : (k & 1) ? (void*)lstA : (void*)lstB);
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, argObj, a2); }, [&] { return h2::impl::ZLIST_vf136(self, nullptr, argObj, a2); });
    }
}
