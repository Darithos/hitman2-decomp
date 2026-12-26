// Differential test: FUN_005313f0 (0x005313F0, __thiscall with six stack arguments, RET 0x18, returns this) against the original code. Objects (each a block with a MockVT): a1 (slot 170, no args -> A),
// A (slot 203, no args -> H), H = the gfx handler (CGfxHandlerHitman2: slot 180 with SEVEN stack args -> Ob, slot 175 with two args -> W), O = [[g_pSysInterface]+0x98]+0xAE0 (slot 0, two args), Ob (slots 50
// and 180, one arg each), W (slot 143, one arg). a6 is 0 (the creation path) or Ob (the skip path); a4 is 0 or non-zero (the tail calls on [this+8] with 8 and 1). 0x00531810 (plain RET, ECX = this) is
// mocked at site 0x005314A9. Every mock logs `this` and every argument dword it pops. EAX = this in full.
// LIMIT: the real slot targets are not run; receivers a1 / A / Ob / W are unknown classes (pop counts from the pushes); H's slots 180 / 175 are CGfxHandlerHitman2's (RET 28 / RET 8). The virtual results
// are used as pointers and always written by the mocks (a callee that returns without writing EAX is not exercised).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005313f0.cpp"

namespace {
uint8_t *gA, *gH, *gOb, *gW;
uint32_t __fastcall k13f0_s170(void* self, void*) { lab::rec(170, self); return (uint32_t)(uintptr_t)gA; }
uint32_t __fastcall k13f0_s203(void* self, void*) { lab::rec(203, self); return (uint32_t)(uintptr_t)gH; }
uint32_t __fastcall k13f0_s180H(void* self, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g) {
    lab::rec(180, self, a, b, c, d, e, f, g); return (uint32_t)(uintptr_t)gOb;
}
uint32_t __fastcall k13f0_s175(void* self, void*, uint32_t a, uint32_t b) { lab::rec(175, self, a, b); return (uint32_t)(uintptr_t)gW; }
uint32_t __fastcall k13f0_Leaf(void* self, void*) { lab::rec(0x00531810, self); return lab::ret32(); }
}

LAB_TEST(0x005313F0, 233, FUN_005313f0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005313F0;
    alignas(16) uint8_t self[0x40], W1[0x20], Ab[0x20], Hh[0x20], O3[0x20], Ob[0x20], Wb[0x20], a2b[0x20];
    gA = Ab; gH = Hh; gOb = Ob; gW = Wb;
    lab::MockVT vtW1, vtA, vtH, vtO, vtOb, vtWb;
    vtW1.set(170, (void*)&k13f0_s170);
    vtA.set(203, (void*)&k13f0_s203);
    vtH.set(180, (void*)&k13f0_s180H);
    vtH.set(175, (void*)&k13f0_s175);
    vtO.set(0, (void*)&lab::MockU32<0, uint32_t, uint32_t>::fn);
    vtOb.set(50, (void*)&lab::MockU32<50, uint32_t>::fn);
    vtOb.set(180, (void*)&lab::MockU32<180, uint32_t>::fn);
    vtWb.set(143, (void*)&lab::MockU32<143, uint32_t>::fn);
    lab::SysIf sys;
    lab::CallMocks cm;
    cm.mock(0x00531810, (void*)&k13f0_Leaf);
    cm.sites({0x005314A9});
    if (!cm.ok()) c.fail("call mocks not set up");
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(W1, sizeof W1); sc.add(Ab, sizeof Ab); sc.add(Hh, sizeof Hh); sc.add(O3, sizeof O3); sc.add(Ob, sizeof Ob); sc.add(Wb, sizeof Wb); sc.add(a2b, sizeof a2b);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, W1, sizeof W1); lab::fill(c.rng, Ab, sizeof Ab); lab::fill(c.rng, Hh, sizeof Hh);
        lab::fill(c.rng, O3, sizeof O3); lab::fill(c.rng, Ob, sizeof Ob); lab::fill(c.rng, Wb, sizeof Wb); lab::fill(c.rng, a2b, sizeof a2b);
        lab::putp(W1, 0, vtW1.slot); lab::putp(Ab, 0, vtA.slot); lab::putp(Hh, 0, vtH.slot); lab::putp(O3, 0, vtO.slot);
        lab::putp(Ob, 0, vtOb.slot); lab::putp(Wb, 0, vtWb.slot);
        lab::putp(sys.engine, 0xAE0, O3);
        const uint32_t a3 = c.rng.u32(), a5 = c.rng.u32();
        const uint32_t a4 = (c.rng.below(2) == 0) ? 0u : c.rng.u32() | 1u;
        const uint32_t a6 = (c.rng.below(2) == 0) ? 0u : (uint32_t)(uintptr_t)Ob;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, W1, a2b, a3, a4, a5, a6); },
                  [&] { return h2::impl::FUN_005313f0(self, nullptr, W1, a2b, a3, a4, a5, a6); });
    }
}
