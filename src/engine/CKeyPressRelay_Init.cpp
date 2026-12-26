// CKeyPressRelay_Init -- 0x004D6CD0 -- Init(a1, a2) of CKeyPressRelay (slot 32 of the vtable 0x00653608 that the ctor 0x004D6D30 stores into [this]; referenced only from the data word
// 0x00653688): store 0 in the dword [this+0x72] (an ODD offset: the class is packed). Both stack arguments are ignored.
//
//   uint32_t __thiscall CKeyPressRelay_Init(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the CALLER's EAX unchanged (the function never writes EAX)
//
//   [this+0x72] = 0;
//
// R1: nothing writes EAX, so the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX) and it is returned.
// Verified in the function lab (tests/lab/CKeyPressRelay_Init.cpp): the original is entered through lab::EaxThunk with the same K that is passed as entryEax; the full EAX is compared.
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CKeyPressRelay_Init(void* self, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/) {
    h2::wr<uint32_t>(self, 0x72, 0u);
    return entryEax;
}

} // namespace h2::impl
