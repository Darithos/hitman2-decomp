// Differential test: ZTRACKLNKHM2_vf399 (0x0050BE80) against the original code. Lab v2 + the g_pSysInterface fixture (sysif.h) + the byte global 0x006AFB6D.
//   * 0x004206E0 (site 0x0050BEAA, thiscall RET 16, ECX = [[0x6A8C64]+0x98]): call mock with four arguments (two are the ADDRESSES of globals 0x68C620 / 0x68E0BC, logged); half of the time it
//     swaps this's vtable pointer to the other mock vtable (the original reads the vtable ONCE before the call and calls vf70 through that stale pointer: vtA logs slot id 70, vtB 7070);
//   * slot 70 (RET 12: r, a1, 0), slot 203 (RET 12: 1, 1, 0): plain mocks; slot 337 (RET 0) and slot 204 (RET 12: a1, a1+0xC, float bits) are NAKED pass-throughs returning their ENTRY EAX half of the
//     time: slot 337's entry EAX is vf70's result (the tested EAX), slot 204's is a1 + 0xC; vf70's result is zero a third of the time so both vf337 outcomes occur.
//   * the record a1: +0x24 = the type (0..14, including > 12: default constant), +0x2C = 2 or other; this+0x7A5 = float (unaligned): special / random bit patterns; the byte global
//     0x006AFB6D is 0 or non-zero. The x87 chain (constant * this+0x7A5 * 0x63F4BC) is compared through the float bits the vf204 mock logs.
//   Full EAX compared (vf337's non-zero result, or vf204's EAX). Run at FNLAB_PC=24/53/64 as well.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf399.cpp"

namespace {
alignas(16) uint8_t g_self[0x900];
alignas(16) uint8_t g_rec[0x40];
lab::MockVT g_vtA, g_vtB;
alignas(16) uint8_t g_dummy[1];

uint32_t __fastcall M4206E0(void* self, void*, uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4) {
    lab::rec(0x004206E0u, self, p1, p2, p3, p4);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::putp(g_self, 0, (lab::get32(g_self, 0) == (uint32_t)(uintptr_t)g_vtA.slot) ? (void*)g_vtB.slot : (void*)g_vtA.slot);
    return lab::ret32();
}
uint32_t __fastcall S70(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(70u, self, a, b, d);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : lab::ret32();
}
uint32_t __fastcall S70B(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(7070u, self, a, b, d);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : lab::ret32();
}
uint32_t __cdecl H337(void* self, uint32_t eaxIn) {
    lab::rec(337u, self);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return (r & 2) ? 0u : (lab::ret32() | 1u);
}
__declspec(naked) void Mock337() {
    __asm {
        push eax
        push ecx
        call H337
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H204(void* self, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t fb) {
    lab::rec(204u, self, a, b, fb);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock204() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H204
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x0050BE80, 235, ZTRACKLNKHM2_vf399) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050BE80;
    g_vtA.set(70, (void*)&S70);
    g_vtB.set(70, (void*)&S70B);
    for (lab::MockVT* v : {&g_vtA, &g_vtB}) {
        v->set(337, (void*)&Mock337);
        v->set(203, (void*)&lab::MockU32<203, uint32_t, uint32_t, uint32_t>::fn);
        v->set(204, (void*)&Mock204);
    }
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.sites({0x0050BEAA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_rec, sizeof g_rec);
    sys.declare(sc);
    sc.global(0x006AFB6D, 1);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_rec, sizeof g_rec);
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint8_t>(0x006AFB6D, (c.rng.u32() & 1) ? (uint8_t)(1 + c.rng.below(255)) : 0);
        lab::putp(g_self, 0, (i & 1) ? g_vtA.slot : g_vtB.slot);
        lab::put32(g_self, 0x7A5, lab::specialF32(c.rng));
        const uint32_t k = (c.rng.below(8) == 0) ? c.rng.u32() : c.rng.below(15);
        lab::put32(g_rec, 0x24, k);
        lab::put32(g_rec, 0x2C, (c.rng.u32() & 1) ? 2u : c.rng.u32());
        const uint32_t a1 = (uint32_t)(uintptr_t)g_rec;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1); }, [&] { return h2::impl::ZTRACKLNKHM2_vf399(g_self, nullptr, a1); });
    }
}
