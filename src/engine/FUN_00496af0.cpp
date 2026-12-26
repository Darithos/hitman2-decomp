// FUN_00496af0 -- 0x00496AF0 -- virtual method of a cut-sequence event class (cutsequence.cpp), slot 35 of the class whose constructor stores vtable 0x0064C428 (its only vtable entry, xref 0x0064C4B4):
// resolve a node for (a1, a2) and hand its field +0x54 on to a virtual method of the object stored at this+0x6E.
//
//   uint32_t __thiscall FUN_00496af0(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = 0 on every early exit (the tested EAX is 0), else the full EAX of the final virtual call
//
//   f = [this+0x7C];
//   if (f != 0)  r = this.vf37(a1, f);                          // call [vt+0x94]  (vtable 0x0064C428 slot 37 = 0x00493FA0, 2 stack arguments); EAX at the call = a1
//   else {
//       sub = this + 0x80;
//       if (0x005B2B40(sub) == 0) return 0;                     // __thiscall, no stack argument (plain RET)
//       vt = [this];                                            // ebx, read BEFORE the next call
//       t  = 0x005B3060(sub);                                   // __thiscall, no stack argument (plain RET; hands ECX back)
//       r  = vt[36](this, a1, a2, t);                           // call [vt+0x90]  (slot 36, 3 stack arguments); EAX at the call = t
//   }
//   if (r == 0) return 0;
//   return [this+0x6E].vf72([r+0x54], (uint16)[this+0x7A], [this+0x100]);   // call [vt+0x120], 3 stack arguments; the receiver [this+0x6E] is read (unaligned dword) and its vtable re-read
//
// Callee-EAX rule: every virtual result here is either tested/dereferenced (36, 37) or returned (72), and a virtual callee may return without writing EAX, so ALL THREE calls go through naked
// preload thunks that enter the callee with the original's EAX (37: a1; 36: t; 72: the first argument [r+0x54]). Slot numbers are relative to vtable 0x0064C428 (this class; slot 36 / 37 read in
// that vtable); the receiver of slot 72 is a pointer loaded from this+0x6E: `receiver unknown slot 72`.
// Verified in the function lab (tests/lab/FUN_00496af0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,[ecx] ; mov eax,a1 ; push f ; push a1 ; call [edx+0x94]
__declspec(naked) uint32_t __stdcall F6AF0_Call37(void* /*obj*/, uint32_t /*a1*/, uint32_t /*f*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x94]
        ret  16
    }
}
// mov ecx,obj ; (edx = vt read earlier) ; EAX = t ; push t ; push a2 ; push a1 ; call [vt+0x90]
__declspec(naked) uint32_t __stdcall F6AF0_Call36(void* /*obj*/, void* /*vt*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*t*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 0x90]
        ret  20
    }
}
// mov ecx,recv ; mov edx,[ecx] ; EAX = p1 ; push p3 ; push p2 ; push p1 ; call [edx+0x120]
__declspec(naked) uint32_t __stdcall F6AF0_Call72(void* /*recv*/, uint32_t /*p1*/, uint32_t /*p2*/, uint32_t /*p3*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x120]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_00496af0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    uint32_t r;
    const uint32_t f = h2::rd<uint32_t>(self, 0x7C);
    if (f != 0u) {
        r = F6AF0_Call37(self, a1, f, a1);
    } else {
        void* const sub = static_cast<uint8_t*>(self) + 0x80;
        if (h2::callThis<uint32_t>(0x005B2B40, sub) == 0u) return 0u;
        void* const vt = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0)));
        const uint32_t t = h2::callThis<uint32_t>(0x005B3060, sub);
        r = F6AF0_Call36(self, vt, a1, a2, t);
    }
    if (r == 0u) return 0u;
    void* const recv = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0x6E)));
    const uint32_t f100 = h2::rd<uint32_t>(self, 0x100);
    const uint32_t w7a = h2::rd<uint16_t>(self, 0x7A);
    const uint32_t p1 = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(r)), 0x54);
    return F6AF0_Call72(recv, p1, w7a, f100);
}

} // namespace h2::impl
