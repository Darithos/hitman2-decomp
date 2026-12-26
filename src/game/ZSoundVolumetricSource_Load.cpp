// ZSoundVolumetricSource_Load -- 0x004A5190 -- vtable method (slot 3 of the vtable at 0x0064DEA8, data ref 0x0064DEB4): clear flag 0x40 of this+8, then run the init body with the object that
// slot 9 returns.
//
//   uint32_t __thiscall ZSoundVolumetricSource_Load(void* this, uint32_t a);   // RET 4 (a is never read); EAX = (r2 & 0xFFFFFF00) | 1, r2 = what 0x004A4650 leaves in EAX
//
//   [this+8] &= ~0x40;
//   r1 = this.vf9();                 // call [vt+0x24], no stack argument, ECX = this (the slot target 0x00422720 is `lea eax,[ecx+0x34] ; ret`)
//   r2 = 0x004A4650(this, r1);       // __thiscall, one stack argument, RET 4
//   return (r2 & 0xFFFFFF00) | 1;    // `mov al,1`: only AL is written
//
// Callee-EAX (R1): EAX at the vf9 call is the vtable pointer (`mov eax,[esi]`) and a derived class may override the slot: naked preload thunk. EAX at the 0x004A4650 call is r1 (the result
// stays in EAX across `push eax`) and that callee ends in `mov al,1` (only AL written): naked preload thunk with EAX = r1; its upper EAX bits survive into the result.
// Convention read from the asm (ECX read first, RET 4); only a vtable reference exists, no direct caller. The stack argument `a` is not read.
// Verified in the function lab (tests/lab/ZSoundVolumetricSource_Load.cpp; slot 9 and the callee are naked EAX pass-through mocks). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; call [eax+0x24]   -- the virtual call with EAX = the vtable pointer, no stack argument
__declspec(naked) uint32_t __stdcall ZSoundVolumetricSource_Load_VCall9(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 24h]
        ret  4
    }
}
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call edx   -- an original __thiscall callee with one stack argument whose EAX at entry matters.
__declspec(naked) uint32_t __stdcall ZSoundVolumetricSource_Load_CallEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZSoundVolumetricSource_Load(void* self, void* /*edx*/, uint32_t /*a*/) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    const uint32_t r1 = ZSoundVolumetricSource_Load_VCall9(self);
    const uint32_t r2 = ZSoundVolumetricSource_Load_CallEax1(h2::resolveCall(0x004A4650), self, r1, r1);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
