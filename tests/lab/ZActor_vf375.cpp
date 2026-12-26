// Differential test: ZActor_vf375 (0x00465510) against the original code. Lab v2 + global fixture (g_pSysInterface via sysif.h) + x87 compare + entry EAX (lab::EaxThunk).
//   The function creates (a1 low byte != 0) or destroys (== 0) the transform record this+0x54B through a record class found by name:
//   * direct callees (call mocks, sites 0x0046553A/0x00465579/0x00465610/0x0046564A): 0x00422270 (thiscall, RET 0: returns one of two X objects) and 0x00424310 (thiscall, RET 4: returns a valid record block R)
//   * virtual calls: this slot 9 (RET 0: one of two owner objects); X slot 34 (+0x88, RET 8: args (name, &out); writes the class object into *out or 0 = the not-found early exit; NAKED pass-through that
//     returns its entry EAX (= X) half of the time); class slot 1 (+0x04, RET 4, arg R, EAX = R at the call: NAKED pass-through that returns R (a valid record) or a pooled record) and slot 16 (+0x40,
//     RET 4, arg R: NAKED pass-through); owner slot 33 (+0x84, RET 8, args (rec+0xC, rec): NAKED pass-through returning its entry EAX = the owner or a random value).
//   * the float at [this+8]+0x44 is driven around the 30.0f limit (0x0063B874) and through every special pattern (NaNs, +-0, denormals, infinities) for the `fld; fcomp; fnstsw; test ah,5; jp`.
//   * this+0x54B is present (the entry-EAX early return) or null; a1 has junk in its upper bytes (only AL counts).
//   Compared: the full EAX (the early path returns (entryEax & 0xFFFFFF00) | AL), the call log, the post-state of every block (the record writes, this+0x54B ...).
//   The output slot (the original's argument slot, mine a local) is written by the slot-34 mock only as a dword. Run at FNLAB_PC=24/53/64.
#include "lab.h"
#include "sysif.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/player/ZActor_vf375.cpp"

namespace {
alignas(16) uint8_t g_self[0x600];
alignas(16) uint8_t g_ob8[0x60];
alignas(16) uint8_t g_recA[0x60], g_recB[0x60], g_recC[0x60];
alignas(16) uint8_t g_objA[0x40], g_objB[0x40];
alignas(16) uint8_t g_xA[0x40], g_xB[0x40];
alignas(16) uint8_t g_clsA[0x40], g_clsB[0x40];
lab::MockVT g_vtS, g_vtO, g_vtX, g_vtC;

uint32_t __fastcall S9(void* self, void*) {
    lab::rec(9, self);
    return (uint32_t)(uintptr_t)((lab::ret32() & 1) ? (void*)g_objA : (void*)g_objB);
}
uint32_t __fastcall M422270(void* self, void*) {
    lab::rec(0x00422270, self);
    return (uint32_t)(uintptr_t)((lab::ret32() & 1) ? (void*)g_xA : (void*)g_xB);
}
uint32_t __fastcall M424310(void* self, void*, uint32_t a) {
    lab::rec(0x00424310, self, a);
    return (uint32_t)(uintptr_t)((lab::ret32() & 1) ? (void*)g_recA : (void*)g_recB);
}
uint32_t __cdecl H34(void* self, uint32_t eaxIn, uint32_t name, uint32_t* outp) {
    lab::rec(34u, self, eaxIn, name);
    const uint32_t r = lab::ret32();
    *outp = ((r & 3) == 0) ? 0u : (uint32_t)(uintptr_t)((r & 4) ? (void*)g_clsA : (void*)g_clsB);
    const uint32_t r2 = lab::ret32();
    return (r2 & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock34() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H34
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H1(void* self, uint32_t eaxIn, uint32_t r) {
    lab::rec(1u, self, eaxIn, r);
    const uint32_t x = lab::ret32();
    return (x & 1) ? eaxIn : (uint32_t)(uintptr_t)((x & 2) ? (void*)g_recA : (void*)g_recB);
}
__declspec(naked) void Mock1() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H1
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H16(void* self, uint32_t eaxIn, uint32_t r) {
    lab::rec(16u, self, eaxIn, r);
    const uint32_t x = lab::ret32();
    return (x & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock16() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H16
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H33(void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(33u, self, eaxIn, a, b);
    const uint32_t x = lab::ret32();
    return (x & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock33() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H33
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00465510, 331, ZActor_vf375) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00465510);
    const Fn original = th.as<Fn>();
    lab::SysIf sys;
    g_vtS.set(9, (void*)&S9);
    g_vtO.set(33, (void*)&Mock33);
    g_vtX.set(34, (void*)&Mock34);
    g_vtC.set(1, (void*)&Mock1);
    g_vtC.set(16, (void*)&Mock16);
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x0046553A, 0x00465579, 0x00465610, 0x0046564A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_ob8, sizeof g_ob8);
    sc.add(g_recA, sizeof g_recA); sc.add(g_recB, sizeof g_recB); sc.add(g_recC, sizeof g_recC);
    sc.add(g_objA, sizeof g_objA); sc.add(g_objB, sizeof g_objB);
    sc.add(g_xA, sizeof g_xA); sc.add(g_xB, sizeof g_xB);
    sc.add(g_clsA, sizeof g_clsA); sc.add(g_clsB, sizeof g_clsB);
    sys.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_ob8, sizeof g_ob8);
        lab::fill(c.rng, g_recA, sizeof g_recA); lab::fill(c.rng, g_recB, sizeof g_recB); lab::fill(c.rng, g_recC, sizeof g_recC);
        lab::fill(c.rng, g_objA, sizeof g_objA); lab::fill(c.rng, g_objB, sizeof g_objB);
        lab::fill(c.rng, g_xA, sizeof g_xA); lab::fill(c.rng, g_xB, sizeof g_xB);
        lab::fill(c.rng, g_clsA, sizeof g_clsA); lab::fill(c.rng, g_clsB, sizeof g_clsB);
        sys.fill(c.rng);
        lab::putp(g_self, 0, g_vtS.slot);
        lab::putp(g_objA, 0, g_vtO.slot); lab::putp(g_objB, 0, g_vtO.slot);
        lab::putp(g_xA, 0, g_vtX.slot);   lab::putp(g_xB, 0, g_vtX.slot);
        lab::putp(g_clsA, 0, g_vtC.slot); lab::putp(g_clsB, 0, g_vtC.slot);
        lab::putp(g_self, 0x08, g_ob8);
        lab::putp(g_self, 0x54B, (c.rng.below(4) == 0) ? (void*)g_recC : nullptr);
        // the float at [this+8]+0x44: around the limit 30.0f and special patterns
        static const uint32_t kF[] = {0x41F00000u, 0x41EFFFFFu, 0x41F00001u, 0x00000000u, 0x80000000u, 0x00000001u, 0x007FFFFFu, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7FA00000u, 0xFFC00000u, 0x3F800000u, 0xC1F00000u, 0x7F7FFFFFu};
        lab::put32(g_ob8, 0x44, (c.rng.below(3) == 0) ? lab::specialF32(c.rng) : kF[c.rng.below(sizeof kF / sizeof kF[0])]);
        const uint32_t a1 = (c.rng.below(3) == 0) ? (c.rng.u32() & 0xFFFFFF00u) : (c.rng.u32() | ((c.rng.below(8) == 0) ? 0u : 1u));
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1); }, [&] { return h2::impl::ZActor_vf375(g_self, k, a1); });
    }
}
