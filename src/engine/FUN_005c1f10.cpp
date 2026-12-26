// FUN_005c1f10 -- 0x005C1F10 -- vec3 negate in place: this[0..2] = -this[0..2] (each: FLD m32 ; FCHS ; FSTP m32).
//
//   uint32_t __thiscall FUN_005c1f10(void* this);             // plain RET, no stack argument (60 callers: DrawVisibleGeoms, DrawGroup, WantControl ... `mov ecx,..; call`); EAX = the CALLER's EAX unchanged: `entryEax`
//
//   FLD [this] ; FCHS ; FSTP [this] ; FLD [this+4] ; FCHS ; FSTP [this+4] ; FLD [this+8] ; FCHS ; FSTP [this+8] ; ret
//
// The function never writes EAX and does not read EDX, so the hook stub's copy of the caller's EAX (`uint32_t entryEax`) is returned unchanged (exact for any caller, also the ones that return right after the call).
// The x87 instructions are the original's (FLD of a signalling NaN quiets it, FCHS flips the sign bit).
// Verified in the function lab (tests/lab/FUN_005c1f10.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005c1f10(void* self, uint32_t entryEax) {
    __asm {
        mov  ecx, self
        fld  dword ptr [ecx]
        fchs
        fstp dword ptr [ecx]
        fld  dword ptr [ecx + 4]
        fchs
        fstp dword ptr [ecx + 4]
        fld  dword ptr [ecx + 8]
        fchs
        fstp dword ptr [ecx + 8]
    }
    return entryEax;
}

} // namespace h2::impl
