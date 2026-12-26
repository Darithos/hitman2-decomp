// FUN_0041bac0 -- 0x0041BAC0 -- constructor-style initialiser of enginedatabase.cpp: clear the first dword of each of 128 records of 0x14 bytes starting at this+0xC, then set the vtable and three counters.
//
//   uint32_t __thiscall FUN_0041bac0(void* this);       // plain RET, no stack argument; EAX = this (`mov eax,ecx` at entry, never written again)
//
//   for (i = 0; i < 0x80; ++i) [this + 0xC + 0x14*i] = 0;      // ascending
//   [this + 0x000] = 0x0063B4A4;      // vtable
//   [this + 0xA04] = 0;  [this + 0xA08] = 0x80;  [this + 0xA0C] = 0;
//   return this;
//
// Alignment filler INSIDE the size: `lea ebx,[ebx]` (6 bytes) at 0x0041BACA, executed on the fall-through into the loop (the C++ version does not reproduce it).
// Verified in the function lab (tests/lab/FUN_0041bac0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041bac0(void* self, void* /*edx*/) {
    for (unsigned i = 0; i < 0x80u; ++i) h2::wr<uint32_t>(self, 0xC + 0x14u * i, 0u);
    h2::wr<uint32_t>(self, 0, 0x0063B4A4u);
    h2::wr<uint32_t>(self, 0xA04, 0u);
    h2::wr<uint32_t>(self, 0xA08, 0x80u);
    h2::wr<uint32_t>(self, 0xA0C, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
