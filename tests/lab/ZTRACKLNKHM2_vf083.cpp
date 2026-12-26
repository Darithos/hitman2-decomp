// Differential test: ZTRACKLNKHM2_vf083 (0x00509A90) against the original code. EAX is compared in all 32 bits (the result of 0x004846C0).
//
// Global fixture: 0x006A8C64 (lab::SysIf); the engine block (sys+0x98) holds a mock vtable at +0x1C4B (0x00422270 = GetSceneCom is NOT mocked: it is `lea eax,[ecx+0x1C4B]`, runs for real
// for both sides). Mocks (callmock.h + vtable), every one logs its `this` (so the helper object that came out of each of the five global reads shows in the log):
//   0x00464770 (no args), slot 383 of this (no args), 0x00424330 (1 arg), 0x00424310 (1 arg), 0x004206E0 RegisterZMsg (4 args), 0x004846C0 (1 arg): MockU32 (full random EAX)
//   scene object (the engine block + 0x1C4B) slot 34 (name, int* out): logs the NAME (the address of a global), writes 0 (1 in 3) or a small number through the pointer
//   0x00422260 GetGlobalCom (plain RET, ECX unused): returns the object G (the real one reads global 0x006A8C84, so it is mocked); G slot 34 (name, int* out): writes 0..5 -> 1.5f/3.0f/2.0f/1.0f
//   slot 72 of this (0x120): three stack args (a, msg id, int* -> the stack slot holding the GeomPtrToRef result): logs a, the id and the VALUE behind the pointer (the pointer is a stack address)
// Every mock call is an "event": at the k-th event (k = none / 0..6, cycling) the mocks RE-POINT g_pSysInterface at a second fixture, so each of the five global reads of the original
// must be a real read (a read reused from an earlier one would hand a different helper object to the next callee). The global is re-declared every case and the event counter is reset in
// the lambdas.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf083.cpp"

namespace {
uint8_t* g_alt = nullptr;
uint8_t* g_G = nullptr;
int g_flipAt = -1, g_ev = 0;
void event() {
    if (g_ev == g_flipAt) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_alt);
    ++g_ev;
}
uint32_t __fastcall M424330(void* self, void*, uint32_t v) { lab::rec(0x00424330, self, v); const uint32_t r = lab::ret32(); event(); return r; }
uint32_t __fastcall M424310(void* self, void*, uint32_t v) { lab::rec(0x00424310, self, v); const uint32_t r = lab::ret32(); event(); return r; }
uint32_t __fastcall M4206E0(void* self, void*, uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(0x004206E0, self, a, b, c2, d);
    const uint32_t r = lab::ret32();
    event();
    return r;
}
uint32_t __fastcall M422260(void* self, void*) { lab::rec(0x00422260, self); lab::ret32(); event(); return (uint32_t)(uintptr_t)g_G; }
uint32_t __fastcall M34H(void* self, void*, uint32_t name, uint32_t* p) {
    lab::rec(34, self, name);
    const uint32_t r = lab::ret32();
    *p = (r % 3 == 0) ? 0u : 1u + (r >> 4) % 9u;
    event();
    return lab::ret32();
}
uint32_t __fastcall M34G(void* self, void*, uint32_t name, uint32_t* p) {
    lab::rec(1034, self, name);
    const uint32_t r = lab::ret32();
    *p = (r >> 4) % 6u;
    event();
    return lab::ret32();
}
uint32_t __fastcall M72(void* self, void*, uint32_t a, uint32_t id, const uint32_t* p) {
    lab::rec(72, self, a, id, *p);
    return lab::ret32();
}
}

LAB_TEST(0x00509A90, 300, ZTRACKLNKHM2_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00509A90;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x00464770, (void*)&lab::MockU32<0x00464770>::fn);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.mock(0x00422260, (void*)&M422260);
    cm.mock(0x004846C0, (void*)&lab::MockU32<0x004846C0, U>::fn);
    cm.sites({0x00509A97, 0x00509AB3, 0x00509AC7, 0x00509B2C, 0x00509B48, 0x00509B7D, 0x00509B8D, 0x00509B9F, 0x00509BB1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t G[0x40];
    g_G = G;
    lab::MockVT vt, vtH, vtG;
    vt.set(383, (void*)&lab::MockU32<383>::fn);
    vt.set(72, (void*)&M72);
    vtH.set(34, (void*)&M34H);
    vtG.set(34, (void*)&M34G);
    lab::SysIf sys, sys2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(G, sizeof G);
    sys.declare(sc);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    g_alt = sys2.blk;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, G, sizeof G);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(G, 0, vtG.slot);
        lab::putp(sys.engine, 0x1C4B, vtH.slot);
        lab::putp(sys2.engine, 0x1C4B, vtH.slot);
        sc.globalPtr(0x006A8C64, sys.blk, 0);
        g_flipAt = (int)(i % 9) - 2;                                   // -2, -1: no re-pointing; 0..6: at that event
        lab::Both(c, sc, c.rng.u32(), [&] { g_ev = 0; return original(self); }, [&] { g_ev = 0; return h2::impl::ZTRACKLNKHM2_vf083(self, nullptr); });
    }
    g_flipAt = -1;
}
