// Differential test: ZTRACKLNKHM2_vf411 (0x0050AB00) against the original code. EAX is compared in all 32 bits (0 or the object Y).
//
// Global fixture: 0x006A8C64 (lab::SysIf); [[g]+0x98]+0xAD8 is a random dword (the value handed to W.vf170). The slot-9 mock RE-POINTS g_pSysInterface at a second fixture in half
// of the cases, so the second global read of the original (before 0x00424310) must be a real read, not the first one reused. The global is re-declared every case.
// this vtable: slot 58 (1 arg, MockZ: 0 about half of the time -> the "Inventory" creation block runs), slot 61 (2 args) -> object O, slot 410 (1 arg) -> W or 0 (1 in 4),
//   slot 9 (NO stack args: the real 0x0043EDE0 is RET 0; the `push 1` before it belongs to vf179) -> random full EAX.
// O vtable: slot 20 with THREE stack args (the call site pushes three). O's dword at +8 is a random flag word: the original ORs 4 into it between the two calls.
// W vtable: slot 170 (1 arg, 0x00472CF0 RET 4) -> Y. Y vtable: slot 179 (THREE args: ref, Z, 1; the real ZItem 0x00473D00 is RET 0xC). Arity from the real RET n (2026-11-18). 0x00424310: MockU32. The Y vtable pointer is read before the slot-9 call: slot 9 sometimes swaps it for another table
// (slot 179 with a different log id), which the original ignores (it kept the old pointer in EBX).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf411.cpp"

namespace {
uint8_t* g_O = nullptr;
uint8_t* g_W = nullptr;
uint8_t* g_Y = nullptr;
uint8_t* g_alt = nullptr;
void* g_altVt = nullptr;
bool g_flip = false, g_swap = false;
uint32_t __fastcall M61(void* self, void*, uint32_t name, uint32_t idx) {
    lab::rec(61, self, name, idx);
    lab::ret32();
    return (uint32_t)(uintptr_t)g_O;
}
uint32_t __fastcall M410(void* self, void*, uint32_t a) {
    lab::rec(410, self, a);
    return (lab::ret32() % 4 == 0) ? 0u : (uint32_t)(uintptr_t)g_W;
}
uint32_t __fastcall M170(void* self, void*, uint32_t x) {
    lab::rec(170, self, x);
    lab::ret32();
    return (uint32_t)(uintptr_t)g_Y;
}
uint32_t __fastcall M9(void* self, void*) {
    lab::rec(9, self);
    const uint32_t r = lab::ret32();
    if (g_flip) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_alt);
    if (g_swap) lab::putp(g_Y, 0, g_altVt);
    return r;
}
}

LAB_TEST(0x0050AB00, 177, ZTRACKLNKHM2_vf411) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050AB00;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, U>::fn);
    cm.sites({0x0050AB9B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], O[0x40], W[0x40], Y[0x40];
    g_O = O; g_W = W; g_Y = Y;
    lab::MockVT vt, vtO, vtW, vtY, vtYalt;
    vt.set(58, (void*)&lab::MockZ<58, U>::fn);
    vt.set(61, (void*)&M61);
    vt.set(410, (void*)&M410);
    vt.set(9, (void*)&M9);
    vtO.set(20, (void*)&lab::MockU32<20, U, U, U>::fn);
    vtW.set(170, (void*)&M170);
    vtY.set(179, (void*)&lab::MockU32<179, U, U, U>::fn);
    vtYalt.set(179, (void*)&lab::MockU32<1179, U, U, U>::fn);
    g_altVt = vtYalt.slot;
    lab::SysIf sys, sys2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(O, sizeof O);
    sc.add(W, sizeof W);
    sc.add(Y, sizeof Y);
    sys.declare(sc);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    g_alt = sys2.blk;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, O, sizeof O);
        lab::fill(c.rng, W, sizeof W);
        lab::fill(c.rng, Y, sizeof Y);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(O, 0, vtO.slot);
        lab::putp(W, 0, vtW.slot);
        lab::putp(Y, 0, vtY.slot);
        sc.globalPtr(0x006A8C64, sys.blk, 0);
        g_flip = (i & 1) != 0;
        g_swap = (i & 2) != 0;
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZTRACKLNKHM2_vf411(self, nullptr, a); });
    }
    g_flip = g_swap = false;
}
