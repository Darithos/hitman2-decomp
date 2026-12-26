// FUN_0051ccc0 -- 0x0051CCC0 -- ZHITMAN2 (caller 0x0051FD89 in OnFootContact): if the input-actions object says the action id stored at +0xCD4 is active, toggle the flag byte at +0x1090.
//
//   uint32_t __thiscall FUN_0051ccc0(void* this);        // plain RET, no stack argument
//
//   h = [g_pSysInterface (0x006A8C64)] + 0x1704  ->  the helper object (ZInputActions, pointer read unchecked);   id = [this+0xCD4]
//   r = h.vf11(id, 0) ;                                   // `call [edx+0x2C]`, edx = [h], TWO stack arguments (id, 0) (the slot is ZInputActions::CheckAction(uint, void*), RET 8), ECX = h, EAX = id at the call
//   if ((r & 0xFF) == 0) return r ;                       // `test al,al ; jz`: EAX is the callee's, untouched
//   al = [this+0x1090] ;  [this+0x1090] = (al == 0) ;     // `test al,al ; setz cl ; mov [..],cl`
//   return (r & 0xFFFFFF00) | al ;                        // `mov al,[esi+0x1090]` replaces only AL (the value BEFORE the toggle)
//
// EAX AT THE RET: either the virtual callee's EAX untouched (an unknown class, so it may be a result with bits 8..31 of its own or the entry EAX it was given), or that EAX with AL replaced by the old flag
// byte. Callee-EAX: the helper is a loaded pointer (any class) and the callee may return without writing EAX; the original enters it with EAX = [this+0xCD4] (loaded just before the pushes), so
// the call goes through a naked thunk that loads ECX = h, EAX = id and pushes the two arguments. The vtable is read from the helper at the call.
// Global read: 0x006A8C64 (pointer, read unchecked, once).
// Verified in the function lab (tests/lab/FUN_0051ccc0.cpp; leaky naked slot mock). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push a1 ; push a0 ; mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+off]   -- TWO stack arguments (a0 = first C argument); EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall FCCC0_VCallEax2(uint32_t /*obj*/, uint32_t /*off*/, uint32_t /*eaxIn*/, uint32_t /*a0*/, uint32_t /*a1*/) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  ecx, [esp + 12]
        mov  edx, [ecx]
        add  edx, [esp + 16]
        mov  eax, [esp + 20]
        call dword ptr [edx]
        ret  20
    }
}
} // namespace

uint32_t __fastcall FUN_0051ccc0(void* self, void* /*edx*/) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x1704);
    const uint32_t id = h2::rd<uint32_t>(self, 0xCD4);
    const uint32_t r = FCCC0_VCallEax2(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(helper)), 0x2Cu, id, id, 0u);
    if ((r & 0xFFu) == 0u) return r;
    const uint8_t al = h2::rd<uint8_t>(self, 0x1090);
    h2::wr<uint8_t>(self, 0x1090, al == 0u ? 1u : 0u);
    return (r & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
