// FUN_004be970 -- 0x004BE970 -- store a dword at the start of the object and return the object: `mov eax,ecx ; mov ecx,[esp+4] ; mov [eax],ecx ; ret 4` (winsys.cpp).
//
//   void* __thiscall FUN_004be970(void* this, uint32_t a1);   // RET 4; EAX = this (all of EAX, `mov eax,ecx`)
//
//   *(uint32_t*)this = a1;
//   return this;
//
// Convention from the asm only: ECX read before written (`mov eax,ecx`), one stack argument popped by `ret 4`. No direct caller found in the dump (vtable slot / data pointer only).
// Verified in the function lab (tests/lab/FUN_004be970.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

void* __fastcall FUN_004be970(void* self, void* /*edx*/, uint32_t a1) {
    wr<uint32_t>(self, 0, a1);
    return self;
}

} // namespace h2::impl
