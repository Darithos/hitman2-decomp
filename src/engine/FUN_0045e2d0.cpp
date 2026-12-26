// FUN_0045e2d0 -- 0x0045E2D0 -- store (a << 10) into the first dword of the object and return the object: `mov eax,ecx ; mov ecx,[esp+4] ; shl ecx,0xA ; mov [eax],ecx ; ret 4`.
// Callers (0x0045E27C / 0x0045E28D in MovementControl, 0x004D145A, 0x00592ED9): `push edi ; push ecx ; mov ecx,esp ; push edi ; call` -- ECX = a stack temporary, one stack argument.
//
//   void* __thiscall FUN_0045e2d0(void* this, uint32_t a);       // RET 4; EAX = this (`mov eax,ecx` is the first instruction and EAX is never written again: all of EAX)
//
//   *(uint32_t*)this = a << 10;  return this;                    // SHL by an immediate: the count is 10, the result keeps the low 32 bits
//
// Verified in the function lab (tests/lab/FUN_0045e2d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0045e2d0(void* self, void* /*edx*/, uint32_t a) {
    h2::wr<uint32_t>(self, 0, a << 10);
    return self;
}

} // namespace h2::impl
