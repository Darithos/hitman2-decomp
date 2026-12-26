// CWinEvent_ZWINGROUP_WndMessage -- 0x004BE6D0 -- winsys.cpp (PS2: CWinEvent<ZWINGROUP>::WndMessage(ZWMEVENT*), engine/zwindows/winevents.h): dispatches a window message to one of
// the object's own virtual handlers. The event `ev` holds the message code at +4 (signed compare) and two parameters at +8 / +0xC. The function is a vtable entry only (data xrefs
// 0x0064FFC8, 0x0065AB88, 0x0065AC60, 0x0065ADE8, 0x0065B950, 0x0065CDB8, 0x0065CE98, 0x0065CFB8, 0x0065D208, 0x0065D2E8: the template body shared by several window classes; no direct caller).
//   code 1 -> vf35(p8)           (+0x8C)   code 2 -> vf36(&{float p8, float p0C}) (+0x90; the two floats copied through the x87 stack into an 8-byte local)
//   code 4 -> vf38(p8) (+0x98); if its AL == 0: vf39(p8) (+0x9C, p8 re-read); returns 1 when either AL != 0, else 0 (full EAX)
//   code 8 -> vf39(p8)  (+0x9C)   code 0x10 -> vf37(p8) (+0x94)   code 0x20 -> vf40(p8) (+0xA0)   code 0x40 -> vf41(p8) (+0xA4)
//   code 0x80 -> vf42(p8, p0C) (+0xA8)   0x100 -> vf43(p8, p0C != 0) (+0xAC)   0x200 -> vf44(p8, p0C != 0) (+0xB0)   0x10000 -> vf45(p8, p0C) (+0xB4)   0x100000 -> vf46(p8, p0C) (+0xB8)
//   any other code: `xor al,al` -> returns the register's bits 8..31 with AL = 0.
// Codes 1..0x20 go through a two-level jump table (`dec eax ; cmp eax,0x1F ; ja` default, `movzx eax,byte [eax+0x004BE8BC]`, `jmp [eax*4+0x004BE8A0]`, 7 targets, index 6 = default):
// jump table -> switch.
//
//   uint32_t __thiscall CWinEvent_ZWINGROUP_WndMessage(void* this, void* ev);        // RET 4; ECX = this read first
//   EAX AT THE RET: a handler call's EAX (each called through a naked preload thunk that enters it with the original's EAX: the jump-table index 0 / 3 / 5 for codes 1 / 8 / 0x20, the
//   vtable pointer [this] for codes 2 / 0x10 / 0x40 and the second call of code 4, p8 for the first call of code 4 and codes 0x100 / 0x200, p0C for 0x80 / 0x10000 / 0x100000);
//   0 / 1 for code 4; the default `xor al,al` leaves (code - 1) & ~0xFF after the unsigned `ja` (code <= 0 or 0x21..0x3F), 0 for a jump-table default (index 6), code & ~0xFF for
//   0x41..0x1FF / > 0x200 codes without a handler.
// The bool argument of 0x100 / 0x200 is pushed as a whole ECX: `mov ecx,p0C ; test ecx,ecx ; setnz cl ; push ecx` = (p0C & ~0xFF) | (p0C != 0): reproduced.
// Code 0x80 also copies p0C into the function's own argument slot and p8 into a local before pushing them (writes own arg slot, RET 4 callee-pop: dead after the return, not reproduced).
// Slots are offset / 4 of the receiver's own vtable (`call [vtable+off]` on `this`); the per-site pop counts (tools/audit_nested_args.py) agree: 1 dword for +0x8C..+0xA4, 2 for +0xA8..+0xB8.
// [x87] code 2: the floats are copied with `fld dword ; fstp dword` (kept as an __asm block: an sNaN comes out quiet, as in the original). The 8-byte local matches the original's
// `sub esp,8` frame (R2). No globals. pad: none.
// Verified in tests/lab/CWinEvent_ZWINGROUP_WndMessage.cpp at FNLAB_PC=24, 53 and 64.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// __stdcall(obj, off, eaxIn, a): ECX = obj, EAX = eaxIn, call [[obj]+off] with one stack argument (the callee pops it).
__declspec(naked) uint32_t __stdcall CWinEvent_ZWINGROUP_WndMessage_V1(void* /*obj*/, uint32_t /*off*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        add  edx, dword ptr [esp + 8]
        push dword ptr [esp + 16]
        mov  eax, dword ptr [esp + 16]
        call dword ptr [edx]
        ret  16
    }
}
// __stdcall(obj, off, eaxIn, a, b): ECX = obj, EAX = eaxIn, call [[obj]+off] with two stack arguments (a pushed last).
__declspec(naked) uint32_t __stdcall CWinEvent_ZWINGROUP_WndMessage_V2(void* /*obj*/, uint32_t /*off*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        add  edx, dword ptr [esp + 8]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  eax, dword ptr [esp + 20]
        call dword ptr [edx]
        ret  20
    }
}
uint32_t CWinEvent_ZWINGROUP_WndMessage_Bool(uint32_t v) { return (v & 0xFFFFFF00u) | (v != 0u ? 1u : 0u); }
} // namespace

uint32_t __fastcall CWinEvent_ZWINGROUP_WndMessage(void* self, void* /*edx*/, void* ev) {
    const int32_t code = h2::rd<int32_t>(ev, 4);
    if (code > 0x40) {
        if (code > 0x200) {
            if (code == 0x10000) {
                const uint32_t b = h2::rd<uint32_t>(ev, 0xC);
                return CWinEvent_ZWINGROUP_WndMessage_V2(self, 0xB4, b, h2::rd<uint32_t>(ev, 8), b);
            }
            if (code == 0x100000) {
                const uint32_t b = h2::rd<uint32_t>(ev, 0xC);
                return CWinEvent_ZWINGROUP_WndMessage_V2(self, 0xB8, b, h2::rd<uint32_t>(ev, 8), b);
            }
            return (uint32_t)code & 0xFFFFFF00u;
        }
        if (code == 0x200) {
            const uint32_t b = h2::rd<uint32_t>(ev, 0xC), a = h2::rd<uint32_t>(ev, 8);
            return CWinEvent_ZWINGROUP_WndMessage_V2(self, 0xB0, a, a, CWinEvent_ZWINGROUP_WndMessage_Bool(b));
        }
        if (code == 0x80) {
            const uint32_t b = h2::rd<uint32_t>(ev, 0xC), a = h2::rd<uint32_t>(ev, 8);
            return CWinEvent_ZWINGROUP_WndMessage_V2(self, 0xA8, b, a, b);
        }
        if (code == 0x100) {
            const uint32_t b = h2::rd<uint32_t>(ev, 0xC), a = h2::rd<uint32_t>(ev, 8);
            return CWinEvent_ZWINGROUP_WndMessage_V2(self, 0xAC, a, a, CWinEvent_ZWINGROUP_WndMessage_Bool(b));
        }
        return (uint32_t)code & 0xFFFFFF00u;
    }
    if (code == 0x40) return CWinEvent_ZWINGROUP_WndMessage_V1(self, 0xA4, h2::rd<uint32_t>(self, 0), h2::rd<uint32_t>(ev, 8));
    const uint32_t idx = (uint32_t)code - 1u;
    if (idx > 0x1Fu) return idx & 0xFFFFFF00u;
    switch (code) {
        case 1: return CWinEvent_ZWINGROUP_WndMessage_V1(self, 0x8C, 0u, h2::rd<uint32_t>(ev, 8));
        case 2: {
            float pair[2];
            __asm {
                mov  eax, ev
                fld  dword ptr [eax + 8]
                fstp dword ptr [pair]
                fld  dword ptr [eax + 0Ch]
                fstp dword ptr [pair + 4]
            }
            return CWinEvent_ZWINGROUP_WndMessage_V1(self, 0x90, h2::rd<uint32_t>(self, 0), (uint32_t)(uintptr_t)pair);
        }
        case 4: {
            const uint32_t a = h2::rd<uint32_t>(ev, 8);
            if ((CWinEvent_ZWINGROUP_WndMessage_V1(self, 0x98, a, a) & 0xFFu) != 0u) return 1u;
            if ((CWinEvent_ZWINGROUP_WndMessage_V1(self, 0x9C, h2::rd<uint32_t>(self, 0), h2::rd<uint32_t>(ev, 8)) & 0xFFu) != 0u) return 1u;
            return 0u;
        }
        case 8: return CWinEvent_ZWINGROUP_WndMessage_V1(self, 0x9C, 3u, h2::rd<uint32_t>(ev, 8));
        case 0x10: return CWinEvent_ZWINGROUP_WndMessage_V1(self, 0x94, h2::rd<uint32_t>(self, 0), h2::rd<uint32_t>(ev, 8));
        case 0x20: return CWinEvent_ZWINGROUP_WndMessage_V1(self, 0xA0, 5u, h2::rd<uint32_t>(ev, 8));
        default: return 0u;        // jump-table index 6: EAX = 6, `xor al,al`
    }
}

} // namespace h2::impl
