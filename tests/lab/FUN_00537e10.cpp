// Differential test: FUN_00537e10 (0x00537E10, __thiscall, no stack argument, plain RET) against the original. Mocked: 0x00441300 and 0x0041D0A0 (RET 4, one argument: NAKED
// pass-throughs that log ECX, the argument and the ENTRY EAX and return it unchanged / AL replaced / random: 0x0041D0A0's result is the function's EAX), 0x00539220 / 0x0053BFE0
// (__thiscall RET 4), 0x004206E0 (__thiscall RET 16), 0x00424330 (RET 4: returns the geometry object, the second geometry object or null), 0x005633D0 (no argument) / 0x005633B0
// (one argument), 0x005462F0 (no argument; ECX = this+0xCDA), 0x00422270 (returns the engine-result object e). Virtual: [sys+0x1704] slot 27 (1), window slot 71 (3; a stack
// address third argument is logged as a marker), geometry slots 309 / 308 (return the child or null), child slot 115 (AL zero half of the time), slot 48 / 142 / 50, e slot 34
// (two arguments; writes a scripted dword through the cell pointer). Bit 2 of this[0xD6A] random / set / clear. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00537e10.cpp"

namespace {
uint8_t* T537E10_geo[3] = {nullptr, nullptr, nullptr};
uint8_t* T537E10_child = nullptr;
uint8_t* T537E10_e = nullptr;
uint32_t T537E10_Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl T537E10_H(uint32_t eaxIn, uint32_t id, void* ecx, uint32_t a) { lab::rec(id, ecx, a, eaxIn); return T537E10_Leak(eaxIn); }
__declspec(naked) void T537E10_M1300() {        // RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push 0x00441300
        push eax
        call T537E10_H
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void T537E10_MD0A0() {        // RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push 0x0041D0A0
        push eax
        call T537E10_H
        add  esp, 16
        ret  4
    }
}
uint32_t __fastcall T537E10_S71(void* self, void*, uint32_t a, uint32_t r, uint32_t c) {
    lab::rec(71, self, a, r, c == 0 ? 0u : 0x5A5A5A5Au);
    return lab::ret32();
}
void* __fastcall T537E10_M4330(void* ecx, void*, uint32_t a) {
    lab::rec(0x00424330, ecx, a);
    return T537E10_geo[lab::ret32() % 3];
}
void* __fastcall T537E10_S309(void* self, void*) { lab::rec(309, self); return (lab::ret32() & 1) ? T537E10_child : nullptr; }
void* __fastcall T537E10_S308(void* self, void*) { lab::rec(308, self); return (lab::ret32() % 3) ? T537E10_child : nullptr; }
void* __fastcall T537E10_M2270(void* ecx, void*) { lab::rec(0x00422270, ecx); return T537E10_e; }
uint32_t __fastcall T537E10_S34(void* self, void*, uint32_t a, uint32_t* out) {
    lab::rec(34, self, a, *out);
    *out = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00537E10, 551, FUN_00537e10) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00537E10;
    lab::CallMocks cm;
    cm.mock(0x00441300, (void*)&T537E10_M1300);
    cm.mock(0x00539220, (void*)&lab::MockU32<0x00539220, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x0053BFE0, (void*)&lab::MockU32<0x0053BFE0, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&T537E10_M4330);
    cm.mock(0x005633D0, (void*)&lab::MockU32<0x005633D0>::fn);
    cm.mock(0x005633B0, (void*)&lab::MockU32<0x005633B0, uint32_t>::fn);
    cm.mock(0x005462F0, (void*)&lab::MockU32<0x005462F0>::fn);
    cm.mock(0x00422270, (void*)&T537E10_M2270);
    cm.mock(0x0041D0A0, (void*)&T537E10_MD0A0);
    cm.sites({0x00537E31, 0x00537E4F, 0x00537E7B, 0x00537EB7, 0x00537EE0, 0x00537EF4, 0x00537F4A, 0x00537F56, 0x00537F70, 0x00537F9E, 0x00537FE3, 0x00538009, 0x0053802E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtWin, vt1704, vtGeo, vtChild, vtC18, vtC1C, vtE;
    vtWin.set(71, (void*)&T537E10_S71);
    vt1704.set(27, (void*)&lab::MockU32<27, uint32_t>::fn);
    vtGeo.set(309, (void*)&T537E10_S309);
    vtGeo.set(308, (void*)&T537E10_S308);
    vtGeo.set(50, (void*)&lab::MockU32<50, uint32_t>::fn);
    vtChild.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    vtC18.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    vtC1C.set(142, (void*)&lab::MockU32<142>::fn);
    vtE.set(34, (void*)&T537E10_S34);
    alignas(16) uint8_t self[0xE00];
    alignas(16) uint8_t win[0x20], o1704[0x20], geo0[0x20], geo1[0x20], child[0x20], oC18[0x20], oC1C[0x20], oE[0x20];
    T537E10_geo[0] = geo0;
    T537E10_geo[1] = geo1;
    T537E10_child = child;
    T537E10_e = oE;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(win, sizeof win);
    sc.add(o1704, sizeof o1704);
    sc.add(geo0, sizeof geo0);
    sc.add(geo1, sizeof geo1);
    sc.add(child, sizeof child);
    sc.add(oC18, sizeof oC18);
    sc.add(oC1C, sizeof oC1C);
    sc.add(oE, sizeof oE);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, win, sizeof win);
        lab::fill(c.rng, o1704, sizeof o1704);
        lab::fill(c.rng, geo0, sizeof geo0);
        lab::fill(c.rng, geo1, sizeof geo1);
        lab::fill(c.rng, child, sizeof child);
        lab::fill(c.rng, oC18, sizeof oC18);
        lab::fill(c.rng, oC1C, sizeof oC1C);
        lab::fill(c.rng, oE, sizeof oE);
        sys.fill(c.rng);
        lab::putp(self, 0x6E, win);
        lab::putp(win, 0, vtWin.slot);
        lab::putp(sys.blk, 0x1704, o1704);
        lab::putp(o1704, 0, vt1704.slot);
        lab::putp(geo0, 0, vtGeo.slot);
        lab::putp(geo1, 0, vtGeo.slot);
        lab::putp(child, 0, vtChild.slot);
        lab::putp(self, 0xC18, oC18);
        lab::putp(oC18, 0, vtC18.slot);
        lab::putp(self, 0xC1C, oC1C);
        lab::putp(oC1C, 0, vtC1C.slot);
        lab::putp(oE, 0, vtE.slot);
        const uint32_t r = c.rng.u32();
        if ((r & 3) == 0) self[0xD6A] |= 4;
        else if ((r & 3) == 1) self[0xD6A] &= 0xFB;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00537e10(self, nullptr); });
    }
}
