// FUN_005ed070 -- 0x005ED070 -- constructor of the class with vtable 0x006617F8 (only direct caller: FUN_005ec5a0 at 0x005EC5D5): set the vtable and clear/initialise six fields.
//
//   void* __thiscall FUN_005ed070(void* this);        // plain RET, no stack argument; EAX = this (`mov eax,ecx` is the first instruction, all of EAX)
//
//   [this+0x00] = 0x006617F8;  [this+0x2308] = 0x8000;
//   [this+0x15] = 0 (dword);   byte [this+0x2307] = 0;  [this+0x0D] = 0 (dword);  [this+0x11] = 0 (dword)
//   return this;
// (the fields at +0x0D/+0x11/+0x15 are unaligned dwords: stores go through h2::wr = memcpy). Store order kept as in the asm (the blocks do not overlap).
// Convention from the asm: ECX = this, nothing popped (`RET`); the caller 0x005EC5D5 does `lea ecx,[esi+0x409D] ; call` (the member constructor of the embedded object), nothing pushed.
// Verified in the function lab (tests/lab/FUN_005ed070.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005ed070(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x00, 0x006617F8u);
    h2::wr<uint32_t>(self, 0x2308, 0x8000u);
    h2::wr<uint32_t>(self, 0x15, 0u);
    h2::wr<uint8_t>(self, 0x2307, 0u);
    h2::wr<uint32_t>(self, 0x0D, 0u);
    h2::wr<uint32_t>(self, 0x11, 0u);
    return self;
}

} // namespace h2::impl
