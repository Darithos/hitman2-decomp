// FUN_004d0890 -- 0x004D0890 -- (slot 2 of the vtable 0x00652D00 that the constructor 0x004D17CB stores at +0: 0x652D00 + 8 = 0x00652D08) clear bit 6 of this->8, call 0x004CE0F0 of the embedded base at
// this + 0x72 with the argument, return success in AL.
//
//   uint32_t __thiscall FUN_004d0890(void* this, uint32_t a1);          // RET 4; EAX = (result of 0x004CE0F0 & 0xFFFFFF00) | 1 (`mov al,1`)
//
//   this->0x8 &= 0xFFFFFFBF;                   // `and dword ptr [ecx+8],0xFFFFFFBF`
//   r = 0x004CE0F0(this + 0x72, a1);           // __thiscall, RET 4, ECX = this + 0x72
//   return (r & 0xFFFFFF00) | 1;
//
// Callee-EAX: 0x004CE0F0 writes EAX first thing (`xor eax,eax`) and ends with `mov al,1`, it never returns the caller's EAX: a plain call keeps its upper bits.
// Verified in the function lab (tests/lab/FUN_004d0890.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d0890(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t r = h2::callThis<uint32_t>(0x004CE0F0, static_cast<uint8_t*>(self) + 0x72, a1);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
