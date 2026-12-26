// Differential test: ZPlayer_vf210 (0x0045C230) against the original code. Globals: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object, whose +0x1C4B is the "scene COM": the
// real 0x00422270 (`lea eax,[ecx+0x1C4B]`) runs, the COM object has a mock vtable with slot 0x88 = index 34) and 0x006A8C68 (a second pointer global, one byte of its object is stored).
// Mocked: COM slot 34 (writes the out-parameter: zero or non-zero, logs its initial value), the direct RegisterZMsg 0x004206E0 (RET 0x10, 4 args) and `this` slot 0x11C = index 71
// (RET 0xC, 3 args: edi, the RegisterZMsg result, and the `0` that the original pushed first). Every mock may randomly CHANGE state the function reads again afterwards: this+0xB26, this+0x440,
// this's vtable pointer (two vtables whose slot 71 logs different ids: the function must use the vtable it read BEFORE RegisterZMsg), g_pSysInterface (to a second block with another +0x98 engine)
// and g_pSysInterface2 (0x006A8C68): an implementation that reads once what the original re-reads (or the other way round) produces a different log or post-state.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/player/ZPlayer_vf210.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* blk2 = nullptr;
    uint8_t* G2b = nullptr;
    lab::MockVT* vtA = nullptr;
    lab::MockVT* vtB = nullptr;
    void apply(uint32_t r, bool allowSys) {
        if (r & 1) lab::put32(self, 0xB26, lab::ret32());
        if (r & 2) lab::put32(self, 0x440, lab::ret32());
        if (r & 4) lab::putp(self, 0, (lab::get32(self, 0) == (uint32_t)(uintptr_t)vtA->slot) ? (void*)vtB->slot : (void*)vtA->slot);
        if ((r & 8) && allowSys) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2);
        if (r & 16) sc->setG<uint32_t>(0x006A8C68, (uint32_t)(uintptr_t)G2b);
    }
} g_ch;

uint32_t __fastcall M88(void* self, void*, uint32_t a1, uint32_t* out) {          // COM slot 34 (RET 8): (name, &out)
    lab::rec(34, self, a1, *out);                                                  // *out must still be 0 here
    const uint32_t r = lab::ret32();
    *out = (r & 1) ? 0u : (lab::ret32() | 1u);
    g_ch.apply(lab::ret32() & lab::ret32(), true);                                  // a random subset of effects (each bit set a quarter of the time)
    return lab::ret32();
}
uint32_t __fastcall M4206E0(void* self, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x4206E0, self, a, b, c, d);
    g_ch.apply(lab::ret32() & lab::ret32(), false);
    return lab::ret32();
}
uint32_t __fastcall M71A(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(71, self, a, b, c);
    g_ch.apply(lab::ret32() & lab::ret32(), false);
    return lab::ret32();
}
uint32_t __fastcall M71B(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x171, self, a, b, c);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0045C230, 157, ZPlayer_vf210) {
    typedef uint32_t(__thiscall * Fn)(void*);                                      // EAX = the entry EAX (counter not 0) or the value of global 0x006A8C68
    lab::EaxThunk th(0x0045C230);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x0045C2B0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, comVT;
    vtA.set(71, (void*)&M71A);
    vtB.set(71, (void*)&M71B);
    comVT.set(34, (void*)&M88);
    alignas(16) uint8_t self[0xC00];
    alignas(16) uint8_t blk2[0x200];
    alignas(16) uint8_t engine2[0x100];
    alignas(16) uint8_t G2[0x40];
    alignas(16) uint8_t G2b[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk2, sizeof blk2);
    sc.add(engine2, sizeof engine2);
    sc.add(G2b, sizeof G2b);
    sys.declare(sc);
    sc.globalPtr(0x006A8C68, G2, sizeof G2);
    g_ch.sc = &sc; g_ch.self = self; g_ch.blk2 = blk2; g_ch.G2b = G2b; g_ch.vtA = &vtA; g_ch.vtB = &vtB;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk2, sizeof blk2);
        lab::fill(c.rng, engine2, sizeof engine2);
        lab::fill(c.rng, G2, sizeof G2);
        lab::fill(c.rng, G2b, sizeof G2b);
        sys.fill(c.rng);
        lab::putp(blk2, 0x98, engine2);
        lab::putp(sys.engine, 0x1C4B, comVT.slot);                                  // the scene COM object (engine + 0x1C4B): its dword 0 is the mock vtable
        sc.setG<uint32_t>(0x006A8C68, (uint32_t)(uintptr_t)G2);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);                 // a mock may have switched the global to blk2 in the previous case
        lab::putp(self, 0, (c.rng.u32() & 1) ? (void*)vtA.slot : (void*)vtB.slot);
        const uint32_t k = c.rng.below(4);
        lab::put32(self, 0xB26, k == 0 ? 0u : (k == 1 ? 2u : 1u));                  // 1 -> 0 (the full path), 0 -> 0xFFFFFFFF and 2 -> 1 (early exit)
        lab::put32(self, 0x440, (c.rng.u32() & 1) ? (c.rng.u32() & ~0x200u) : c.rng.u32());
        const uint32_t e = c.rng.u32();
        th.set(e);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZPlayer_vf210(self, e); });
    }
}
