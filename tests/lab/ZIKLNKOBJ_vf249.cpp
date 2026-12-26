// Differential test: ZIKLNKOBJ_vf249 (0x00471E40) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h, TWO system-interface blocks A and B: the mocks re-point the
// GLOBAL between them, so every re-read of the global and of its fields in the original is observable; the first read (null test of +0x189C and the +0x98 of the first lookup) is the
// one the original keeps in ECX).
// Direct calls mocked (callmock.h):
//   0x004242C0 (helper, ref; RET 4): logs, may re-point the global, returns 0 or the object block `eo`
//   0x00454440 (this = result; plain RET), 0x00454420 (result; cdecl), 0x00424310 (helper, this; RET 4): logged
//   0x00441320 (this = v9; stack: P2, P1, a1, a2, r424, 0; RET 0x18): logs P2-P1 and the 0x30 bytes at P1 (the original's whole frame, a stack address), may re-point the global; random full EAX
// Virtual calls: this: slot 226 (0x388, NO stack args; may swap this's vtable pointer: the original keeps the old table for slot 219 and re-reads it for slot 9), slot 219 (0x36C, RET 0xC:
//   r388, P2, P1; writes the WHOLE 0x30-byte frame with scripted bytes, may re-point the global), slot 9 (0x24, plain RET, different results for the two tables), the tables' other slots trap;
//   [sys+0x189C] object: slot 28 (0x70, one argument): MockBool (AL 0/1, junk above).
// Post-state compared: this block, the object block `eo` written through the result, the global g_pSysInterface itself. EAX in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZIKLNKOBJ_vf249.cpp"

namespace {
lab::SysIf* g_A = nullptr;
lab::SysIf* g_B = nullptr;
uint8_t* g_eo = nullptr;
uint8_t* g_self = nullptr;
lab::MockVT* g_svt2 = nullptr;

void flipGlobal() {
    if (lab::ret32() & 1) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)((lab::ret32() & 1) ? g_B->blk : g_A->blk));
}
uint32_t __fastcall M4242C0(void* self, void*, uint32_t ref) {
    lab::rec(0x004242C0, self, ref);
    flipGlobal();
    const uint32_t r = lab::ret32();
    return (r % 5) < 3 ? (uint32_t)(uintptr_t)g_eo : 0u;
}
uint32_t __cdecl M454420(uint32_t a) { lab::rec(0x00454420, nullptr, a); return lab::ret32(); }
uint32_t __fastcall M226(void* self, void*) {
    lab::rec(226, self);
    if (lab::ret32() & 1) lab::putp(g_self, 0, g_svt2->slot);          // swap the vtable pointer: slot 9 below must be fetched from the NEW table
    return lab::ret32();
}
uint32_t __fastcall M219(void* self, void*, uint32_t r388, uint8_t* p2, uint8_t* p1) {
    lab::rec(219, self, r388, (uint32_t)(p2 - p1));
    for (int i = 0; i < 0x30; i += 4) { const uint32_t w = lab::ret32(); memcpy(p1 + i, &w, 4); }   // the whole 0x30-byte frame (P2 + 0x24 is its end)
    flipGlobal();
    return lab::ret32();
}
uint32_t __fastcall M9a(void* self, void*) { lab::rec(9, self); return lab::ret32() | 0x100u; }
uint32_t __fastcall M9b(void* self, void*) { lab::rec(0x109, self); return lab::ret32() | 0x200u; }
uint32_t __fastcall M441320(void* self, void*, uint8_t* p2, uint8_t* p1, uint32_t a1, uint32_t a2, uint32_t r424, uint32_t zero) {
    lab::rec(0x00441320, self, (uint32_t)(p2 - p1), a1, a2, r424, zero);
    for (int i = 0; i < 0x30; ++i) lab::g_env.log.push_back(p1[i]);
    flipGlobal();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00471E40, 283, ZIKLNKOBJ_vf249) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00471E40;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x004242C0, (void*)&M4242C0);
    cm.mock(0x00454440, (void*)&lab::MockU32<0x00454440>::fn);
    cm.mock(0x00454420, (void*)&M454420);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, U>::fn);
    cm.mock(0x00441320, (void*)&M441320);
    cm.sites({0x00471E71, 0x00471E7E, 0x00471E84, 0x00471EC2, 0x00471EE5, 0x00471EFC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    alignas(16) uint8_t eo[0x90];
    alignas(16) uint8_t objA[0x40], objB[0x40];
    lab::MockVT svt, svt2, ovt;
    svt.set(226, (void*)&M226);
    svt.set(219, (void*)&M219);
    svt.set(9, (void*)&M9a);
    svt2.set(9, (void*)&M9b);                                       // slot 219 / 226 stay trapped in the swapped table: the original must not use it for them
    ovt.set(28, (void*)&lab::MockBool<28, U>::fn);
    lab::SysIf sysA, sysB;
    g_A = &sysA; g_B = &sysB; g_eo = eo; g_self = self; g_svt2 = &svt2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(eo, sizeof eo);
    sysA.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, eo, sizeof eo);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        sysA.fill(c.rng);
        sysB.fill(c.rng);
        lab::putp(objA, 0, ovt.slot);
        lab::putp(objB, 0, ovt.slot);
        lab::putp(self, 0, svt.slot);
        lab::putp(sysA.blk, 0x189C, objA);
        lab::putp(sysB.blk, 0x189C, objB);
        if (c.rng.below(5) == 0) lab::put32(sysA.blk, 0x189C, 0);                       // no object: early exit, EAX = 0
        if (c.rng.below(10) < 3) lab::put32(self, 0x130, 0);                            // no previous handle
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sysA.blk);                    // (the flips of the previous case are undone: the Scene restores the global, this is belt and braces)
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZIKLNKOBJ_vf249(self, nullptr, a1, a2, a3); });
    }
}
