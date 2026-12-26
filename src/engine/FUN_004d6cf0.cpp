// FUN_004d6cf0 -- 0x004D6CF0 -- store -1 in the dword [this+0x72] of CKeyPressRelay (an ODD offset: the class is packed). Reached only through its 5-byte tail-jump thunk
// thunk_FUN_004d6cf0 (0x004D6CE0, slot 10 of the vtable 0x00653608 that the ctor 0x004D6D30 stores into [this]).
//
//   uint32_t __thiscall FUN_004d6cf0(void* this);   // plain RET, no stack argument; EAX = the CALLER's EAX unchanged (the function never writes EAX)
//
//   [this+0x72] = 0xFFFFFFFF;
//
// R1: nothing writes EAX, so the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX) and it is returned.
// Convention from the asm (ECX = this read as a base, plain RET) and the thunk (a bare `jmp`, no stack argument handled).
// Verified in the function lab (tests/lab/FUN_004d6cf0.cpp): the original is entered through lab::EaxThunk with the same K that is passed as entryEax; the full EAX is compared.
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d6cf0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x72, 0xFFFFFFFFu);
    return entryEax;
}

} // namespace h2::impl
