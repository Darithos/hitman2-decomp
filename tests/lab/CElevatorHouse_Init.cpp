// Differential test: CElevatorHouse_Init (0x004D1E50, __thiscall(unused, reader), RET 8) against the original code. EAX compared in full.
// Mocks (each callee's own RET n; all thiscall on the reader except 0x004206E0 on the engine object [sys+0x98]):
//   0x005C1240 (RET; float in ST0): naked, logs ECX, loads a scripted float (finite / quiet NaN / special) into ST0, leaves a random EAX.
//   0x005C1330 / 0x005C1430 / 0x005C1530 (RET): MockU32 (full random EAX; 0x005C1530's AX is stored as a word).
//   0x005C10C0 (RET 4): logs ECX and the destination pointer (this+0x7A / this+0x126).
//   slot 5 of the object at this+0x7A (fake vtable written at the unaligned offset 0x7A; no argument): MockU32.
//   0x004206E0 (RET 0x10): a naked mock that logs ECX, its entry EAX (the chain of register leftovers: previous result / g_pSysInterface) and the four arguments, and returns
//              its entry EAX with a scripted low word (as the real one's `mov ax,bx`), or the entry EAX unchanged, or a random dword.
// The reader's first dword points at a type byte: 0x08 / 0x48 / 0xC8 (masked to 8), 0xFF, 0x09, random: drives both branches of the `== 8` test.
// g_pSysInterface through lab::SysIf. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CElevatorHouse_Init.cpp"

namespace {
alignas(16) uint8_t uid1e50_self[0x2C0];
alignas(16) uint8_t uid1e50_rd[0x20];
alignas(16) uint8_t uid1e50_tb[0x10];
uint32_t uid1e50_fbits = 0;

uint32_t __cdecl uid1e50_H1240(uint32_t ecxIn) {
    lab::rec(0x005C1240, (void*)(uintptr_t)ecxIn);
    const uint32_t r = lab::ret32();
    switch (r % 5) {
        case 0: uid1e50_fbits = 0x7FC00000u; break;
        case 1: uid1e50_fbits = 0x00000001u; break;              // denormal
        case 2: uid1e50_fbits = 0x7F7FFFFFu; break;
        default: { float f = (float)((int32_t)(lab::ret32() % 20001u) - 10000) / 64.0f; memcpy(&uid1e50_fbits, &f, 4); break; }
    }
    return lab::ret32();
}
__declspec(naked) void uid1e50_M1240() {
    __asm {
        push ecx
        call uid1e50_H1240
        add  esp, 4
        fld  dword ptr [uid1e50_fbits]
        ret
    }
}
uint32_t __fastcall uid1e50_M10C0(void* self, void*, uint32_t p) { lab::rec(0x005C10C0, self, p); return lab::ret32(); }
uint32_t __cdecl uid1e50_H06E0(uint32_t eaxIn, uint32_t ecxIn, uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(0x004206E0, (void*)(uintptr_t)ecxIn, eaxIn, a, b, c2, d);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;
        case 1: return lab::ret32();
        default: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);
    }
}
__declspec(naked) void uid1e50_M06E0() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call uid1e50_H06E0
        add  esp, 24
        ret  16
    }
}
__declspec(noinline) uint32_t uid1e50_Drive(void* fn, uint32_t ecxv, uint32_t edxv, uint32_t a, uint32_t b) {
    uint32_t r;
    __asm {
        push ebx
        mov  ebx, fn
        push b
        push a
        mov  ecx, ecxv
        mov  edx, edxv
        call ebx
        pop  ebx
        mov  r, eax
    }
    return r;
}
} // namespace

LAB_TEST(0x004D1E50, 462, CElevatorHouse_Init) {
    lab::CallMocks cm;
    cm.mock(0x005C1240, (void*)&uid1e50_M1240);
    cm.mock(0x005C1330, (void*)&lab::MockU32<0x005C1330>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.mock(0x005C10C0, (void*)&uid1e50_M10C0);
    cm.mock(0x004206E0, (void*)&uid1e50_M06E0);
    cm.sites({0x004D1E64, 0x004D1E6E, 0x004D1E7C, 0x004D1E91, 0x004D1E98, 0x004D1EA6, 0x004D1EB4, 0x004D1EC1, 0x004D1ECE, 0x004D1EF0,
              0x004D1F28, 0x004D1F4C, 0x004D1F71, 0x004D1F96, 0x004D1FBA, 0x004D1FDF, 0x004D2004});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(5, (void*)&lab::MockU32<5>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(uid1e50_self, sizeof uid1e50_self);
    sc.add(uid1e50_rd, sizeof uid1e50_rd);
    sc.add(uid1e50_tb, sizeof uid1e50_tb);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, uid1e50_self, sizeof uid1e50_self);
        lab::fill(c.rng, uid1e50_rd, sizeof uid1e50_rd);
        lab::fill(c.rng, uid1e50_tb, sizeof uid1e50_tb);
        sys.fill(c.rng);
        lab::putp(uid1e50_self, 0x7A, vt.slot);
        lab::putp(uid1e50_rd, 0, uid1e50_tb);
        static const uint8_t kT[] = {0x08, 0x48, 0xC8, 0xFF, 0x09, 0x88};
        if (c.rng.below(5) != 0) uid1e50_tb[0] = kT[c.rng.below(6)];
        const uint32_t ecxv = (uint32_t)(uintptr_t)uid1e50_self, edxv = c.rng.u32(), a = c.rng.u32();
        const uint32_t b = (uint32_t)(uintptr_t)uid1e50_rd;            // the reader is the SECOND argument ([esp+0x18] after 4 pushes)
        lab::Both(c, sc, c.rng.u32(), [&] { return uid1e50_Drive((void*)0x004D1E50, ecxv, edxv, a, b); },
                  [&] { return uid1e50_Drive((void*)&h2::impl::CElevatorHouse_Init, ecxv, edxv, a, b); });
    }
}
