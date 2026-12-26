// Differential test: ZHITMAN2_vf160 (0x0051E560) against the original code, g_pSysInterface fixture (0x006A8C64), x87 add of the .rdata constant 0x0063FEE4 (10.0f).
// Branch this+0x11F0 != 2: 0x0047E320 (mocked, __thiscall, 3 stack args) with AL == 0 / != 0 and random junk in EAX bits 8..31: the full EAX must come back (AL = 1 kept the upper bytes).
// Branch == 2: the object at [g+0x170C] answers vf33(0) through a NAKED pass-through mock (logs ECX and the entry EAX, = the value of the global; about half of the time it returns that
// EAX unchanged, which becomes the reference passed to 0x00424330); it also RE-POINTS g_pSysInterface between two fixtures so the second read of the global is visible (the ECX of
// 0x00424330 is logged). 0x00424330 returns a mock geometry object (never null: the original dereferences it unchecked) whose vf33(a2, a3) is logged; vf38(a2, a3) of `this` is a
// naked pass-through mock too (entry EAX = the vtable pointer of this; returned unchanged half of the time: the upper 24 bits of the final EAX come from it).
// *a3 gets special floats (zeros, denormals, infinities, quiet and SIGNALLING NaNs, random bits) and is compared bit by bit afterwards; run under FNLAB_PC=24 / 53 / 64 as well.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZHITMAN2_vf160.cpp"

namespace {
lab::Scene* g_sc;
lab::SysIf* g_sys[2];

uint32_t __cdecl H33a(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a) {
    lab::rec(id, ecxv, eaxIn, a);
    const uint32_t r = lab::ret32();
    if (r & 8) g_sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_sys[(r >> 4) & 1]->blk);
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M33a() {
    __asm {
        push dword ptr [esp + 4]
        push 33
        push eax
        push ecx
        call H33a
        add esp, 16
        ret 4
    }
}
uint32_t __cdecl H38(void* ecxv, uint32_t eaxIn, uint32_t id, uint32_t a2, uint32_t a3) {
    lab::rec(id, ecxv, eaxIn, a2, a3);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                       // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M38() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push 38
        push eax
        push ecx
        call H38
        add esp, 20
        ret 8
    }
}
__declspec(noinline) void clearX87Flags() { __asm { fnclex } }     // inline asm is not allowed inside a lambda
} // namespace

LAB_TEST(0x0051E560, 132, ZHITMAN2_vf160) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0051E560;
    lab::MockVT vtSelf, vtX, vtObj;
    vtSelf.set(38, (void*)&M38);
    vtX.set(33, (void*)&M33a);
    vtObj.set(33, (void*)&lab::MockU32<33, uint32_t, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x0047E320, (void*)&lab::MockU32<0x0047E320, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.sites({0x0051E57D, 0x0051E5AD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1300], X[0x20], obj[3][0x40], F[0x10];
    lab::SysIf sys, sys2;
    g_sys[0] = &sys; g_sys[1] = &sys2;
    lab::g_retPtrs = {obj[0], obj[1], obj[2]};                     // dereferenced unchecked: never null
    lab::Scene sc;
    g_sc = &sc;
    sc.add(self, sizeof self);
    sc.add(X, sizeof X);
    for (auto& b : obj) sc.add(b, sizeof b);
    sc.add(F, sizeof F);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vtSelf.slot);
        lab::fill(c.rng, X, sizeof X);
        lab::putp(X, 0, vtX.slot);
        for (auto& b : obj) { lab::fill(c.rng, b, sizeof b); lab::putp(b, 0, vtObj.slot); }
        lab::fill(c.rng, F, sizeof F);
        lab::put32(F, 4, lab::specialF32(c.rng));                  // *a3 = F+4
        sys.fill(c.rng);
        sys2.fill(c.rng);
        lab::putp(sys.blk, 0x170C, X);
        lab::putp(sys2.blk, 0x170C, X);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                      // the mock re-points it: reset every case
        const uint32_t sel = c.rng.below(4);                       // this+0x11F0 == 2 in about half of the cases
        lab::put32(self, 0x11F0, sel < 2 ? 2u : (sel == 2 ? c.rng.u32() : 3u));
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = (uint32_t)(uintptr_t)(F + 4);
        lab::Both(c, sc, c.rng.u32(), [&] { clearX87Flags(); return original(self, a1, a2, a3); }, [&] { clearX87Flags(); return h2::impl::ZHITMAN2_vf160(self, nullptr, a1, a2, a3); });
    }
    lab::g_retPtrs.clear();
}
