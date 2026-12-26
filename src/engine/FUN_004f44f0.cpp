// FUN_004f44f0 -- 0x004F44F0 -- (classinfo.h, slot 2 of the vtable 0x00654B50 that the constructor at 0x004F41FE stores; data reference at 0x00654B58, no direct caller) clear bit 0x40 of the dword
// at this+8, then call slot 4 of the argument object with (this+0x72, 0x18) and return with AL = 1.
//
//   uint32_t __thiscall FUN_004f44f0(void* this, void* obj);   // RET 4; ECX = this, [esp+4] = obj
//
//   [this+8] &= 0xFFFFFFBF;                                    // `and dword ptr [eax+8],0xffffffbf` (a dword read-modify-write)
//   obj->vtable[4](this + 0x72, 0x18);                         // `mov edx,[ecx]` with ECX = obj ; `push 0x18 ; push this+0x72 ; call [edx+0x10]` : slot 4 of the ARGUMENT's vtable, its class is unknown
//   return (EAX_after_call & 0xFFFFFF00) | 1;                  // `mov al,1 ; ret 4`
//
// The call is a __thiscall with TWO stack arguments (the original's stack stays balanced with its own `ret 4` only if the callee pops 8: inferred from that, the receiver class is not known).
// EAX AT THE CALL (callee-EAX rule): the original has EAX = this+0x72 (`mov eax,ecx ; ... add eax,0x72 ; push eax`) when it enters the slot; a callee that leaves EAX untouched or writes only AL
// hands bits 8..31 of that value back, and only AL is then replaced by 1. The call goes through a naked preload thunk (ECX = obj, EAX = this+0x72). The function writes EAX before it
// is ever read, so it does not need entryEax.
// Verified in the function lab (tests/lab/FUN_004f44f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a2 ; push a1 ; call fn   -- a __thiscall method with TWO stack arguments (RET 8) that may return without writing EAX. a1 is the first C argument.
__declspec(naked) uint32_t __stdcall FUN_004f44f0_CallThisEax2(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_004f44f0(void* self, void* /*edx*/, void* obj) {
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    const uint32_t arg = u32(self) + 0x72u;
    const uintptr_t fn = h2::rd<uint32_t>(h2::rdp(obj, 0), 4u * 4u);          // slot 4 (0x10) of obj's own vtable
    const uint32_t r = FUN_004f44f0_CallThisEax2(fn, u32(obj), arg, arg, 0x18u);   // EAX at the call = this + 0x72
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
