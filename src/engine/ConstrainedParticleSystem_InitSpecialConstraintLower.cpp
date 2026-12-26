// ConstrainedParticleSystem::InitSpecialConstraintLower -- 0x004DF830 -- initialise special constraint `index` (12-byte records, array at this->+0x17):
// the two particle indices and the distance between those particles.
//
//   uint32_t __thiscall ConstrainedParticleSystem::InitSpecialConstraintLower(ConstrainedParticleSystem* this, uint32_t entryEax, int index, int a, int b);   // RET 0xC
//
// if (index < 0 || index >= (int)[this+0x30]) return <caller's EAX>;                       (signed compares)
// d  = 0x004E0C80(this, a, b)          (__thiscall, 2 stack args; returns the float distance in ST0; stored with FSTP m32 = rounded to float)
// return 0x004DF160(constraint = [this+0x17] + index * 12, a, b, bits(d))   (__thiscall, 3 stack args; the array pointer is read AFTER the distance call)
//
// EAX: the early exits never write EAX (the original only pushes/pops ESI/EDI), so they return the CALLER's EAX unchanged: the second parameter is `entryEax` (the hook stub
// copies the caller's EAX into EDX for functions that name it so). Otherwise the call of 0x004DF160 is the last thing before `ret 0xC`: the function RETURNS its result. That callee
// ends with `mov [ecx+8],eax` after `mov eax,[esp+0xC]` = its third argument, i.e. EAX = bits(d) in full on its only path, so a plain call is exact.
// The float is taken from ST0 with the same FSTP m32 as the original (inline asm), so the rounding and the FPU flags are the original's.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_InitSpecialConstraintLower.cpp, EAX compared in full). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_InitSpecialConstraintLower(void* self, uint32_t entryEax, int32_t index, int32_t a, int32_t b) {
    if (index < 0) return entryEax;
    if (index >= rd<int32_t>(self, 0x30)) return entryEax;
    uint32_t distBits;
    const uintptr_t getDistance = h2::resolveCall(0x004E0C80);
    __asm {
        mov   eax, getDistance              // every C++ operand is loaded BEFORE the pushes (the compiler may address locals relative to ESP)
        mov   esi, self
        mov   edx, b
        mov   edi, a
        push  edx
        push  edi
        mov   ecx, esi
        call  eax                           // __thiscall RET 8: returns the distance in ST0
        fstp  dword ptr [distBits]
    }
    uint8_t* const constraint = static_cast<uint8_t*>(rdp(self, 0x17)) + static_cast<uint32_t>(index) * 12u;
    return h2::callThis<uint32_t>(0x004DF160, constraint, a, b, distBits);
}

} // namespace h2::impl
