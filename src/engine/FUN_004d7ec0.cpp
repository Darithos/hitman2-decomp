// FUN_004d7ec0 -- 0x004D7EC0 -- slot 13 of the vtable 0x00653828 (ZNumberDisplay; the ctor 0x004D7F30 stores it into [this]; referenced only from the data word 0x0065385C):
// when the LOW WORD of a1 equals the word [this+0x72] (an ODD offset: packed class), call virtual slot 33 (0x84/4) of this with a2. Always returns 0.
//
//   uint32_t __thiscall FUN_004d7ec0(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = 0 (`xor eax,eax`, all of EAX) on both paths
//
//   if ((uint16_t)a1 == word [this+0x72]) this->vtbl[33](this, a2);     // `mov ax,[esp+4] ; cmp ax,[ecx+0x72] ; jnz ; mov eax,[esp+8] ; mov edx,[ecx] ; push eax ; call [edx+0x84]`
//   return 0;                                                            // slot 33 of the stored vtable 0x00653828; its result is dead (EAX is zeroed afterwards)
//
// ECX is still `this` at the virtual call (never reloaded). Convention from the asm (ECX read first, `ret 8`).
// Verified in the function lab (tests/lab/FUN_004d7ec0.cpp), the slot mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d7ec0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    if (static_cast<uint16_t>(a1) == h2::rd<uint16_t>(self, 0x72)) h2::vcall<uint32_t>(self, 33, a2);
    return 0u;
}

} // namespace h2::impl
