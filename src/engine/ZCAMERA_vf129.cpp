// ZCAMERA vtable slot 129 -- 0x00430540 -- set the float at +0x64 when it changes and raise the "dirty" flag 0x2 in the dword at +0x44.
//
//   uint32_t __thiscall ZCAMERA_vf129(ZCAMERA* this, float value);          // RET 4; returns the EAX the original leaves (callers use it)
//
// Equal (including +0.0 == -0.0) does nothing; unequal or unordered (NaN) stores the raw bits and sets bit 0x2 of the dword at +0x44.
// Verified in the function lab (tests/lab/ZCAMERA_vf129.cpp). Not hooked into the game.
//
// EAX at the RET (audited; the second parameter is `entryEax`: the hook stub passes the caller's EAX at entry in EDX for this function):
//   store path (floats differ or unordered): the argument's raw bits (`mov eax,[esp+4]`);
//   floats equal: the original's last write is `fnstsw ax`, so EAX = (caller's EAX at entry & 0xFFFF0000) | the LIVE x87 status word (C3 set, TOP, sticky
//   exception flags of the FPU at that moment; DE/IE/PE may have been raised by the compare itself).
// The status word can only be reproduced by running the same x87 instructions, so the body is an __asm block with the original's instructions in order
// (FLD [this+0x64] ; FCOMP [value] ; FNSTSW AX ; TEST AH,0x44 ; JNP) -- the compiler's own float code would leave different status bits.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCAMERA_vf129(void* self, uint32_t entryEax, uint32_t valueBits) {
    uint32_t result;
    __asm {
        mov eax, entryEax
        mov ecx, self
        fld dword ptr [ecx + 0x64]
        fcomp dword ptr [valueBits]
        fnstsw ax
        test ah, 0x44
        jnp equal_or_skip
        mov eax, dword ptr [valueBits]
        mov dword ptr [ecx + 0x64], eax
        or dword ptr [ecx + 0x44], 2
    equal_or_skip:
        mov result, eax
    }
    return result;
}

} // namespace h2::impl
