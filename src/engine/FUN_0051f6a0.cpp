// FUN_0051f6a0 -- 0x0051F6A0 -- ZHITMAN2 (caller 0x0052C823 in RemoveControl): if the byte at +0x293 is set (0x0046FE10), call this.vf291(0, 0, 0, 0, 0xFFFFFFFF).
//
//   uint32_t __thiscall FUN_0051f6a0(void* this);        // plain RET, no stack argument
//
//   r0 = 0x0046FE10(this+0x293) ;                         // __thiscall, no stack argument: `mov al,[ecx] ; ret` (writes only AL); EAX = the caller's EAX at the call (nothing wrote it before)
//   if (al(r0) == 0) return r0 ;                          // `test al,al ; jz`: EAX = (caller's EAX & 0xFFFFFF00) | 0 on this path
//   return this.vf291(0, 0, 0, 0, 0xFFFFFFFF) ;           // `call [ebx+0x48C]`, ebx = [this], FIVE stack dwords (0 pushed + a 16-byte block {0,0,0,-1} built on the stack: the slot target
//                                                         // 0x0051F620 is RET 0x14), ECX = this, EAX = 0 at the call (`xor eax,eax`)
//
// EAX AT THE RET: the zero path returns r0 = (entry EAX & 0xFFFFFF00) | byte(+0x293 == 0 -> 0): `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX) is passed to 0x0046FE10 through a
// naked thunk (it only writes AL). The other path returns the virtual callee's EAX untouched: the slot may be overridden and may not write EAX, and EAX at the call is 0, so the call goes
// through a naked thunk that loads EAX = 0 and pushes the five dwords like the original (the 16-byte block is passed by value: the callee pops it with RET 0x14).
// The vtable is read before the stack block is built and no call comes between, so reading it at the call is the same.
// Verified in the function lab (tests/lab/FUN_0051f6a0.cpp; leaky naked mocks). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t bitsOf(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall F6A0_CallThisEax0(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// push a4..a0 (a0 = first C argument) ; mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+off]   -- FIVE stack arguments; EAX = eaxIn at the call.
__declspec(naked) uint32_t __stdcall F6A0_VCallEax5(uint32_t /*obj*/, uint32_t /*off*/, uint32_t /*eaxIn*/, uint32_t /*a0*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/) {
    __asm {
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        mov  ecx, [esp + 24]
        mov  edx, [ecx]
        add  edx, [esp + 28]
        mov  eax, [esp + 32]
        call dword ptr [edx]
        ret  32
    }
}
} // namespace

uint32_t __fastcall FUN_0051f6a0(void* self, uint32_t entryEax) {
    const uint32_t r0 = F6A0_CallThisEax0(h2::resolveCall(0x0046FE10), bitsOf(static_cast<uint8_t*>(self) + 0x293), entryEax);
    if ((r0 & 0xFFu) == 0u) return r0;
    return F6A0_VCallEax5(bitsOf(self), 0x48Cu, 0u, 0u, 0u, 0u, 0u, 0xFFFFFFFFu);
}

} // namespace h2::impl
