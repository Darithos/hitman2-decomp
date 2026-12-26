// FUN_0040cb50 -- 0x0040CB50 (19 bytes) -- vtable slot 8 of the vtable 0x0063B8D0 (the dword 0x0063B8F0): store two dwords at this+0x18 / +0x1C; returns this.
//
//   void* __thiscall FUN_0040cb50(void* this, uint32_t a, uint32_t b);      // RET 8 (two stack arguments); EAX = this (`mov eax,ecx`)
//
//   mov edx,[esp+8] ; mov eax,ecx ; mov ecx,[esp+4] ; mov [eax+0x18],ecx ; mov [eax+0x1C],edx ; ret 8
//
// Convention from the bytes: ECX is read before it is written (this), RET 8 pops two stack dwords: __thiscall. Reference: only the vtable slot (no
// direct caller in the census). No globals, no calls, no x87.
// Verified in the function lab (tests/lab/FUN_0040cb50.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0040cb50(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::wr<uint32_t>(self, 0x18, a);
    h2::wr<uint32_t>(self, 0x1C, b);
    return self;
}

} // namespace h2::impl
