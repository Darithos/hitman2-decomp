// FUN_004f4530 -- 0x004F4530 -- (classinfo.h, slot 6 of the vtable 0x00654B50 that the constructor at 0x004F41FE stores; data reference at 0x00654B6C, no direct caller) call this->vtable[33](this + 0x72)
// with ECX unchanged (= this) and return the callee's EAX.
//
//   uint32_t __thiscall FUN_004f4530(void* this);   // plain RET, no stack argument of its own; ECX = this
//
//   return this->vtable[33](this + 0x72);           // `mov eax,[ecx] ; lea edx,[ecx+0x72] ; push edx ; call [eax+0x84] ; ret` : the callee pops its one argument (RET 4)
//
// Slot 33 = 0x84 / 4 from the stored vtable 0x00654B50 (target 0x004F43A0, RET 4; a subclass may override it, so the callee-EAX rule applies).
// EAX AT THE CALL (callee-EAX rule): the original enters the slot with EAX = the vtable pointer ([ecx], `mov eax,[ecx]`); a callee that leaves EAX untouched or writes only AL hands bits 8..31 of
// the vtable pointer back. The call goes through a naked preload thunk (ECX = this, EAX = vtable pointer). EAX is written before it is read: no entryEax.
// Verified in the function lab (tests/lab/FUN_004f4530.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- a __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_004f4530_CallThisEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_004f4530(void* self, void* /*edx*/) {
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                              // EAX = the vtable pointer
    const uintptr_t fn = h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 0x84u);   // slot 33 of the stored vtable 0x00654B50
    return FUN_004f4530_CallThisEax1(fn, u32(self), vt, u32(self) + 0x72u);
}

} // namespace h2::impl
