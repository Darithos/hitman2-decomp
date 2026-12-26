// ZPackedDataChunk::ZPackedDataChunk -- 0x005B6B00 -- constructor: zero the fields and set the capacity field to 6. Returns this.
//
//   void* __thiscall ZPackedDataChunk::ZPackedDataChunk(ZPackedDataChunk* this);   // plain RET, no stack argument; EAX = this (`mov eax,ecx`, all of EAX)
//
//   *(uint8_t*)(this+0x00) = 0;  *(uint32_t*)(this+0x01) = 0;  *(uint32_t*)(this+0x05) = 0;  *(uint32_t*)(this+0x09) = 0;
//   *(uint32_t*)(this+0x0D) = 6;  *(uint32_t*)(this+0x11) = 0;                      // packed layout: dwords at odd offsets
//   return this;
//
// Callers (0x0042B652, 0x0042B8C4, 0x0041F55B): `lea ecx,[ebp-0x60]; call` on a local object. Verified in the function lab (tests/lab/ZPackedDataChunk_ZPackedDataChunk.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall ZPackedDataChunk_ZPackedDataChunk(void* self, void* /*edx*/) {
    h2::wr<uint8_t>(self, 0x00, 0);
    h2::wr<uint32_t>(self, 0x01, 0);
    h2::wr<uint32_t>(self, 0x05, 0);
    h2::wr<uint32_t>(self, 0x09, 0);
    h2::wr<uint32_t>(self, 0x0D, 6);
    h2::wr<uint32_t>(self, 0x11, 0);
    return self;
}

} // namespace h2::impl
