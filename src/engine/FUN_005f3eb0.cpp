// FUN_005f3eb0 -- 0x005F3EB0 -- setter: this+0x18 = a1, returns a1 (slot 11 of the vtable at 0x00661F24, data ref 0x00661F50 only).
//
//   uint32_t __thiscall FUN_005f3eb0(void* this, uint32_t a1);   // RET 4; no direct caller (vtable slot only): convention read from the asm (ECX = receiver, one stack argument)
//
//   [this+0x18] = a1 ; return a1 ;      // `mov eax,[esp+4] ; mov [ecx+0x18],eax ; ret 4`: all of EAX = a1
// Verified in the function lab (tests/lab/FUN_005f3eb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f3eb0(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 0x18, a1);
    return a1;
}

} // namespace h2::impl
