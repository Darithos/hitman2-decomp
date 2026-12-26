// FUN_0046ce20 -- 0x0046CE20 -- add the argument to the dword at this+8 and return the argument: `mov edx,[ecx+8] ; mov eax,[esp+4] ; add edx,eax ; mov [ecx+8],edx ; ret 4`.
// No direct caller: referenced only from vtables (data refs 0x00648120, 0x00661118, 0x00661198), so the convention comes from the asm alone (ECX = this, one stack argument, RET 4).
//
//   uint32_t __thiscall FUN_0046ce20(void* this, uint32_t a);    // RET 4; EAX = a (the last write to EAX is `mov eax,[esp+4]`; the ADD writes EDX): all of EAX
//
//   [this+8] += a;  return a;                                     // 32-bit wrap-around add
//
// Verified in the function lab (tests/lab/FUN_0046ce20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046ce20(void* self, void* /*edx*/, uint32_t a) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) + a);
    return a;
}

} // namespace h2::impl
