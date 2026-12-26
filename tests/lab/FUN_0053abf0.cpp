// Differential test: FUN_0053abf0 (0x0053ABF0, __thiscall, no stack argument, plain RET) against the original. Mocked: 0x00422270 (returns the engine-result object e; its slot 34
// takes two arguments and writes a scripted dword through the cell pointer), 0x004206E0 (RET 16; remembers its string argument), the window [this+0x6E] slot 71 (three arguments:
// the third is 1 or the address of the flag byte (logged by the byte behind it) or, after string 0x00691660, the address of the cell (written: 0 or a pointer to a ref block)),
// 0x00424330 (RET 4: the geometry object or null), geometry slot 50 (one argument), 0x00441300 / 0x0041D0A0 / 0x00545BA0 (RET 4: NAKED pass-throughs that log ECX, the argument and
// the entry EAX; 0x00545BA0's result is the function's EAX), 0x005461E0 (no argument), [this+0xC18] slot 48 (one argument), [this+0xC1C] slot 141 (no argument). this[0xC08] zero in
// about half of the cases. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0053abf0.cpp"

namespace {
uint8_t* T53ABF0_e = nullptr;
uint8_t* T53ABF0_g = nullptr;
uint8_t* T53ABF0_ref = nullptr;
uint32_t T53ABF0_lastName = 0;
uint32_t T53ABF0_Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
void* __fastcall T53ABF0_M2270(void* ecx, void*) { lab::rec(0x00422270, ecx); return T53ABF0_e; }
uint32_t __fastcall T53ABF0_S34(void* self, void*, uint32_t a, uint32_t* out) {
    lab::rec(34, self, a, *out);
    *out = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall T53ABF0_M06E0(void* ecx, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x004206E0, ecx, a, b, c, d);
    T53ABF0_lastName = a;
    return lab::ret32();
}
uint32_t __fastcall T53ABF0_S71(void* self, void*, uint32_t a, uint32_t r, uint32_t c) {
    if (c < 0x10000u) {
        lab::rec(71, self, a, r, c);
    } else if (T53ABF0_lastName == 0x00691660u) {
        lab::rec(71, self, a, r, *(const uint32_t*)(uintptr_t)c, 0xCE11u);
        *(uint32_t*)(uintptr_t)c = (lab::ret32() % 3) ? (uint32_t)(uintptr_t)T53ABF0_ref : 0u;
    } else {
        lab::rec(71, self, a, r, (uint32_t)*(const uint8_t*)(uintptr_t)c, 0xF1A6u);
    }
    return lab::ret32();
}
void* __fastcall T53ABF0_M4330(void* ecx, void*, uint32_t a) {
    lab::rec(0x00424330, ecx, a);
    return (lab::ret32() % 4) ? (void*)T53ABF0_g : nullptr;
}
uint32_t __cdecl T53ABF0_H(uint32_t eaxIn, uint32_t id, void* ecx, uint32_t a) { lab::rec(id, ecx, a, eaxIn); return T53ABF0_Leak(eaxIn); }
__declspec(naked) void T53ABF0_M1300() {         // RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push 0x00441300
        push eax
        call T53ABF0_H
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void T53ABF0_MD0A0() {         // RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push 0x0041D0A0
        push eax
        call T53ABF0_H
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void T53ABF0_M5BA0() {         // RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push 0x00545BA0
        push eax
        call T53ABF0_H
        add  esp, 16
        ret  4
    }
}
} // namespace

LAB_TEST(0x0053ABF0, 630, FUN_0053abf0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0053ABF0;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&T53ABF0_M2270);
    cm.mock(0x004206E0, (void*)&T53ABF0_M06E0);
    cm.mock(0x00424330, (void*)&T53ABF0_M4330);
    cm.mock(0x00441300, (void*)&T53ABF0_M1300);
    cm.mock(0x005461E0, (void*)&lab::MockU32<0x005461E0>::fn);
    cm.mock(0x0041D0A0, (void*)&T53ABF0_MD0A0);
    cm.mock(0x00545BA0, (void*)&T53ABF0_M5BA0);
    cm.sites({0x0053AC04, 0x0053AC46, 0x0053AC6C, 0x0053AC99, 0x0053ACEC, 0x0053AD2C, 0x0053AD6A, 0x0053ADAA, 0x0053ADC8, 0x0053ADF7, 0x0053AE25, 0x0053AE51, 0x0053AE59});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtE, vtWin, vtG, vtC18, vtC1C;
    vtE.set(34, (void*)&T53ABF0_S34);
    vtWin.set(71, (void*)&T53ABF0_S71);
    vtG.set(50, (void*)&lab::MockU32<50, uint32_t>::fn);
    vtC18.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    vtC1C.set(141, (void*)&lab::MockU32<141>::fn);
    alignas(16) uint8_t self[0xE00];
    alignas(16) uint8_t objE[0x20], win[0x20], objG[0x20], oC18[0x20], oC1C[0x20], ref[0x10];
    T53ABF0_e = objE;
    T53ABF0_g = objG;
    T53ABF0_ref = ref;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objE, sizeof objE);
    sc.add(win, sizeof win);
    sc.add(objG, sizeof objG);
    sc.add(oC18, sizeof oC18);
    sc.add(oC1C, sizeof oC1C);
    sc.add(ref, sizeof ref);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objE, sizeof objE);
        lab::fill(c.rng, win, sizeof win);
        lab::fill(c.rng, objG, sizeof objG);
        lab::fill(c.rng, oC18, sizeof oC18);
        lab::fill(c.rng, oC1C, sizeof oC1C);
        lab::fill(c.rng, ref, sizeof ref);
        sys.fill(c.rng);
        lab::putp(objE, 0, vtE.slot);
        lab::putp(self, 0x6E, win);
        lab::putp(win, 0, vtWin.slot);
        lab::putp(objG, 0, vtG.slot);
        lab::putp(self, 0xC18, oC18);
        lab::putp(oC18, 0, vtC18.slot);
        lab::putp(self, 0xC1C, oC1C);
        lab::putp(oC1C, 0, vtC1C.slot);
        if (c.rng.coin()) lab::put32(self, 0xC08, 0);
        T53ABF0_lastName = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0053abf0(self, nullptr); });
    }
}
