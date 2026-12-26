// ZCAMERA vtable slot 132 -- 0x00430590 -- set the float at +0x58 to (value * pi/180) when that product differs, and raise flag 0x2 at +0x44.
//
//   uint32_t __thiscall ZCAMERA_vf132(ZCAMERA* this, float degrees);        // RET 4; returns the EAX the original leaves (callers use it)
//
// k = the float at 0x00640838 (0x3C8EFA35, 0.017453292 = pi/180). p = value * k on the x87 (FMUL, at the FPU's current precision). If p differs from
// the old float at +0x58 (unordered counts as different): +0x58 = (float)p and bit 0x2 of the dword at +0x44 is set.
// Verified in the function lab (tests/lab/ZCAMERA_vf132.cpp). Not hooked into the game.
//
// EAX at the RET (audited; the second parameter is `entryEax`: the hook stub passes the caller's EAX at entry in EDX for this function):
//   store path (product differs or unordered): the NEW value of the dword at +0x44 (old flags | 2);
//   product equals the old float: the original's last write is `fnstsw ax`, so EAX = (caller's EAX at entry & 0xFFFF0000) | the LIVE x87 status word (C3 set,
//   TOP with the product still on the FPU stack, sticky exception flags: DE/IE/PE) -- the FSTP ST0 that pops the product comes after the FNSTSW.
// The status word (and the rounding of the product at the FPU's precision) can only be reproduced by running the same x87 instructions, so the body is an
// __asm block with the original's instructions in order (FLD [degrees] ; FMUL [k] ; FCOM [this+0x58] ; FNSTSW AX ; TEST AH,0x44 ; JNP ; ...).
// The k operand is a stack copy of the constant at 0x00640838.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCAMERA_vf132(void* self, uint32_t entryEax, uint32_t degreesBits) {
    float k;
    const uint32_t kBits = 0x3C8EFA35u;                              // the float at 0x00640838
    std::memcpy(&k, &kBits, sizeof k);
    uint32_t result;
    __asm {
        mov eax, entryEax
        mov ecx, self
        fld dword ptr [degreesBits]
        fmul dword ptr [k]
        fcom dword ptr [ecx + 0x58]
        fnstsw ax
        test ah, 0x44
        jnp equal_pop
        mov eax, dword ptr [ecx + 0x44]
        fstp dword ptr [ecx + 0x58]
        or eax, 2
        mov dword ptr [ecx + 0x44], eax
        jmp done
    equal_pop:
        fstp st(0)
    done:
        mov result, eax
    }
    return result;
}

} // namespace h2::impl
