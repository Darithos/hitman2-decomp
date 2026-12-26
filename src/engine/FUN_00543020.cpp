// FUN_00543020 -- 0x00543020 -- vtable method (slot 2 of the vtable 0x0065B458, data ref 0x0065B460; the constructor store `mov [esi],0x0065B458` is at 0x00542C2B): clear bit 6 of the flags
// dword this+8 and hand the byte this+0x76 to the stream method 0x0042BE00 of the object passed as the argument. Returns (callee EAX with AL = 1).
//
//   uint32_t __thiscall FUN_00543020(void* this, void* a1);   // RET 4; EAX = (the 0x0042BE00 result & 0xFFFFFF00) | 1 (`mov al,0x1` writes only AL)
//
//   this+8 &= 0xFFFFFFBF;
//   0x0042BE00(a1 /*ECX*/, (uint32_t)(uint8_t)this[0x76]);   // __thiscall, one stack argument (RET 4), the byte is zero-extended (`xor eax,eax ; mov al,[ecx+0x76] ; push eax`)
//   return (r & 0xFFFFFF00u) | 1u;
//
// Callee-EAX: 0x0042BE00 (`mov esi,ecx ; ... call [eax+0x10] ; mov eax,esi ; pop esi ; ret 4`) writes all of EAX (= its this) on its only path, so a plain call hands the same EAX
// back; its bits 8..31 survive in our result. Vtable-only (no direct caller): convention from the asm (this in ECX, one stack argument, `ret 4`).
// Verified in the function lab (tests/lab/FUN_00543020.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00543020(void* self, void* /*edx*/, void* a1) {
    const uint32_t flags = h2::rd<uint32_t>(self, 8);
    const uint32_t b = h2::rd<uint8_t>(self, 0x76);
    h2::wr<uint32_t>(self, 8, flags & 0xFFFFFFBFu);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BE00, a1, b);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
