// ZPlayer_UseMovementAnimation -- 0x0045D830 -- (callers 0x0045DA83, 0x0045ECA3, 0x00519E83: `mov ecx,esi ; call` then `test al,al`) ask this.vf191(0); when it answers non-zero in AL,
// return bit 5 of NOT this.vf190(0) in AL, otherwise return vf191's answer unchanged.
//
//   uint32_t __thiscall ZPlayer_UseMovementAnimation(void* this);      // plain RET, no stack argument; EAX: see below
//
//   r1 = this.vf191(0);                                  // `mov eax,[esi] ; push 0 ; call [eax+0x2FC]`: ONE stack argument (the slot target 0x0047D140 ends in RET 4), ECX = this
//   if ((uint8_t)r1 == 0) return r1;                     // `test al,al ; jnz` : the early `ret` returns the callee's EAX in FULL (bits 8..31 as vf191 left them)
//   r2 = this.vf190(0);                                  // `mov edx,[esi] ; push 0 ; mov ecx,esi ; call [edx+0x2F8]` (vtable re-read; target 0x0047D160, RET 4); EAX at the call = r1
//   return (r2 & 0xFFFFFF00) | ((~r2 >> 5) & 1);        // `not al ; shr al,5 ; and al,1` change only AL
//
// Callee-EAX (stricter rule): both virtual calls go through naked thunks that enter the callee with the original's EAX (vf191: the vtable pointer `mov eax,[esi]`; vf190: r1, nothing
// touches EAX between the two calls). The slot targets of ZPlayer's own vtable (0x0047D140 `setne al`, 0x0047D160) are known, but a subclass may override them. The lab mocks are
// naked EAX pass-throughs.
// Verified in the function lab (tests/lab/ZPlayer_UseMovementAnimation.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

namespace {
// mov eax,[ecx] ; push 0 ; call [eax+0x2FC]   (ECX = obj, EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall UseMovementAnimation_Call191(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0
        call dword ptr [eax + 2FCh]
        ret  4
    }
}
// mov edx,[ecx] ; push 0 ; call [edx+0x2F8]   (ECX = obj, EAX = eaxIn at the call)
__declspec(naked) uint32_t __stdcall UseMovementAnimation_Call190(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0
        call dword ptr [edx + 2F8h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZPlayer_UseMovementAnimation(void* self, void* /*edx*/) {
    const uint32_t r1 = UseMovementAnimation_Call191(self);
    if ((r1 & 0xFFu) == 0u) return r1;
    const uint32_t r2 = UseMovementAnimation_Call190(self, r1);
    const uint32_t al = (static_cast<uint32_t>(~r2) & 0xFFu) >> 5;
    return (r2 & 0xFFFFFF00u) | (al & 1u);
}

} // namespace h2::impl
