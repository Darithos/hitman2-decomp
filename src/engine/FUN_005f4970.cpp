// FUN_005f4970 -- 0x005F4970 -- start the DirectSound buffer at this+0x63CA, if there is one (IDirectSoundBuffer::Play, slot 12), looping when this+0x67 != 0 or the dword at this+0x61 == 3.
//
//   uint32_t __thiscall FUN_005f4970(void* this);                   // plain RET, no stack argument; EAX = Play's result, or 0
//
//   obj = [this+0x63CA] ; if (!obj) return 0 ;         // `test eax,eax ; jz ret`: EAX = 0 exactly
//   loop = ([this+0x67] != 0) || ([this+0x61] == 3) ;  // byte at +0x67 first, the (unaligned) dword at +0x61 only when the byte is 0
//   return obj->Play(0, 0, loop ? 1 : 0);              // `push flags ; push 0 ; push 0 ; push obj ; call [ecx+0x30]` with ECX = [obj] (COM, __stdcall, obj on the stack, RET 0x10), EAX = obj
// ECX differs between the two call paths (COM ignores it, a mock logs it): looping path ECX = this (only EDX holds the vtable pointer), non-looping path ECX = the vtable pointer.
// EAX AT THE RET: the call's result stays in EAX on both call paths. A COM method (or any override of the slot) may return without writing EAX, which hands back obj (EAX = obj at the call),
// so the call goes through a naked thunk that enters the slot with EAX = obj and ECX as the original has it; the lab mock is a naked pass-through.
// No direct caller: referenced only from the vtable cell 0x00661FAC. Verified in the function lab (tests/lab/FUN_005f4970.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov eax,obj ; mov ecx,ecxv ; mov edx,[eax] ; push flags ; push 0 ; push 0 ; push eax ; call [edx+0x30]
// (the original's two call paths differ in ECX: the non-looping path loads ECX = [obj] and calls [ecx+0x30]; the looping path loads EDX = [obj], leaves ECX = this and calls [edx+0x30])
__declspec(naked) uint32_t __stdcall F4970_Play(void* /*obj*/, uint32_t /*flags*/, void* /*ecxv*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 12]
        mov  edx, [eax]
        push dword ptr [esp + 8]
        push 0
        push 0
        push eax
        call dword ptr [edx + 0x30]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005f4970(void* self, void* /*edx*/) {
    void* const obj = h2::rdp(self, 0x63CA);
    if (!obj) return 0u;
    if (h2::rd<uint8_t>(self, 0x67) != 0u || h2::rd<uint32_t>(self, 0x61) == 3u) return F4970_Play(obj, 1u, self);   // looping: ECX stays = this
    return F4970_Play(obj, 0u, h2::rdp(obj, 0));                                                                   // not looping: ECX = [obj], the vtable pointer
}

} // namespace h2::impl
