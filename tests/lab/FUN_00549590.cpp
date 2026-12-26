// Differential test: FUN_00549590 (0x00549590, __thiscall, no stack argument, plain RET) against the original. Mocked: 0x004206E0 (__thiscall RET 16, four arguments), the window
// [this+0x6E] slot 71 (+0x11C, three arguments: when the third is a stack address it writes the handle `cell` through it, either 0 or a pointer to a handle cell block; the stack
// address itself is not logged), 0x00549E50 / 0x00549E90 (RET 4, ECX logged; AL zero about half of the time), 0x00549DA0 (__thiscall RET 4, MockZ), 0x00441300 (RET 4: a NAKED
// pass-through that logs ECX, the argument and its ENTRY EAX and returns it unchanged / AL replaced / random), 0x00424330 (RET 4: returns one of two ref objects whose +4 is a
// string pointer or null), the memory manager [0x006A8C58] (slot 2 alloc: returns buf = abuf+8; slot 7: one argument (buf), zero half of the time; slot 41: writes buf[-4] sometimes; [mm+8] = a naked fp mock
// (ECX logged, entry EAX logged and sometimes returned) or null; the bounds [mm+0xC] / [mm+0x10] put buf inside, at and outside the range), the sub-object this+0x1B4 slot 1
// (one argument) and 0x0054A1B0 (no argument, naked pass-through of its entry EAX). EAX compared in full; this, abuf, the cell block and the globals through the post-state.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00549590.cpp"

namespace {
uint8_t* T549590_cellObj = nullptr;
uint8_t* T549590_refs[2] = {nullptr, nullptr};
uint8_t* T549590_buf = nullptr;
uint32_t T549590_Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __fastcall T549590_S71(void* self, void*, uint32_t a, uint32_t r, uint32_t c) {
    uint32_t here = 0;
    const uint32_t loc = (uint32_t)(uintptr_t)&here;
    if (c - (loc - 0x100u) < 0x1000u) {          // the caller's frame cell
        lab::rec(71, self, a, r, 0x5A5A5A5Au);
        const uint32_t k = lab::ret32() % 5;
        *(uint32_t*)(uintptr_t)c = (k == 0) ? 0u : (uint32_t)(uintptr_t)T549590_cellObj;
    } else {
        lab::rec(71, self, a, r, c);
    }
    return lab::ret32();
}
uint32_t __fastcall T549590_MByte(void* ecx, void*, uint32_t a) {
    lab::rec(0x00549E50, ecx, a);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r & 0xFFFFFF00u) : (r | 0x10u);
}
uint32_t __fastcall T549590_MByte2(void* ecx, void*, uint32_t a) {
    lab::rec(0x00549E90, ecx, a);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r & 0xFFFFFF00u) : (r | 0x10u);
}
void* __fastcall T549590_M4330(void* ecx, void*, uint32_t a) {
    lab::rec(0x00424330, ecx, a);
    return T549590_refs[lab::ret32() & 1];
}
uint32_t __cdecl T549590_H1300(uint32_t eaxIn, void* ecx, uint32_t a) { lab::rec(0x00441300, ecx, a, eaxIn); return T549590_Leak(eaxIn); }
__declspec(naked) void T549590_M1300() {         // RET 4, one argument
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call T549590_H1300
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl T549590_HA1B0(uint32_t eaxIn, void* ecx) { lab::rec(0x0054A1B0, ecx, eaxIn); return T549590_Leak(eaxIn); }
__declspec(naked) void T549590_MA1B0() {         // plain RET, no argument
    __asm {
        push ecx
        push eax
        call T549590_HA1B0
        add  esp, 8
        ret
    }
}
uint32_t __cdecl T549590_HFp(uint32_t eaxIn, void* ecx) { lab::rec(0xF00DF00Du, ecx, eaxIn); return T549590_Leak(eaxIn); }
__declspec(naked) void T549590_Fp() {            // `call eax`, ECX = buf, no stack argument
    __asm {
        push ecx
        push eax
        call T549590_HFp
        add  esp, 8
        ret
    }
}
uint32_t __fastcall T549590_S7(void* self, void*, uint8_t* p) {
    lab::rec(7, self, (uint32_t)(p - T549590_buf));
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2u) : 0u;
}
void* __fastcall T549590_S2(void* self, void*, uint32_t n) { lab::rec(2, self, n); return T549590_buf; }
uint32_t __fastcall T549590_S41(void* self, void*, uint8_t* p) {
    lab::rec(41, self, (uint32_t)(p - T549590_buf));
    if (lab::ret32() & 1) lab::put32(p, (size_t)-4, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00549590, 540, FUN_00549590) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00549590;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00549E50, (void*)&T549590_MByte);
    cm.mock(0x00549E90, (void*)&T549590_MByte2);
    cm.mock(0x00549DA0, (void*)&lab::MockZ<0x00549DA0, uint32_t>::fn);
    cm.mock(0x00441300, (void*)&T549590_M1300);
    cm.mock(0x00424330, (void*)&T549590_M4330);
    cm.mock(0x0054A1B0, (void*)&T549590_MA1B0);
    cm.sites({0x005495BF, 0x005495E4, 0x005495F2, 0x00549602, 0x00549650, 0x00549696, 0x005496BE, 0x00549775, 0x0054979A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtWin, vtMm, vtSub;
    vtWin.set(71, (void*)&T549590_S71);
    vtMm.set(2, (void*)&T549590_S2);
    vtMm.set(7, (void*)&T549590_S7);
    vtMm.set(41, (void*)&T549590_S41);
    vtSub.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    alignas(16) uint8_t self[0x280];
    alignas(16) uint8_t win[0x20], cellObj[0x10], ref0[0x10], ref1[0x10], str0[0x40], abuf[0x80], mm[0x40];
    T549590_cellObj = cellObj;
    T549590_refs[0] = ref0;
    T549590_refs[1] = ref1;
    T549590_buf = abuf + 8;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(win, sizeof win);
    sc.add(cellObj, sizeof cellObj);
    sc.add(ref0, sizeof ref0);
    sc.add(ref1, sizeof ref1);
    sc.add(str0, sizeof str0);
    sc.add(abuf, sizeof abuf);
    sys.declare(sc);
    sc.globalPtr(0x006A8C58, mm, sizeof mm);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, win, sizeof win);
        lab::fill(c.rng, cellObj, sizeof cellObj);
        lab::fill(c.rng, ref0, sizeof ref0);
        lab::fill(c.rng, ref1, sizeof ref1);
        lab::fill(c.rng, str0, sizeof str0);
        lab::fill(c.rng, abuf, sizeof abuf);
        lab::fill(c.rng, mm, sizeof mm);
        sys.fill(c.rng);
        const uint32_t r = c.rng.u32();
        str0[(r >> 20) % 0x30] = 0;                      // the name: 0..47 characters
        lab::putp(self, 0x6E, win);
        lab::putp(win, 0, vtWin.slot);
        lab::putp(self, 0x1B4, vtSub.slot);
        lab::putp(ref0, 4, str0);
        lab::putp(ref1, 4, (r & 0x10) ? (void*)str0 : nullptr);
        lab::putp(mm, 0, vtMm.slot);
        if ((r & 3) == 0) self[0x1B0] = 0;
        if ((r & 0xC) == 0) self[0x1B1] = 0;
        lab::putp(mm, 8, (r & 0x60) ? (void*)&T549590_Fp : nullptr);
        const uint32_t s = (uint32_t)(uintptr_t)T549590_buf;
        switch ((r >> 7) % 4) {
            case 0: lab::put32(mm, 0xC, s - 8); lab::put32(mm, 0x10, s + 8); break;
            case 1: lab::put32(mm, 0xC, s); lab::put32(mm, 0x10, s + 1); break;
            case 2: lab::put32(mm, 0xC, s + 1); lab::put32(mm, 0x10, s + 8); break;
            default: lab::put32(mm, 0xC, s - 8); lab::put32(mm, 0x10, s); break;
        }
        if (r & 0x200) lab::put32(abuf, 4, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00549590(self, nullptr); });
    }
}
