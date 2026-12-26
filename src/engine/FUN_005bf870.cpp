// FUN_005bf870 -- 0x005BF870 -- constructor of a memory-stream reader over a block with a 4-byte header: install the vtable 0x0065F614 and point the cursor at the data after the header.
//
//   void* __thiscall FUN_005bf870(void* this, const void* block);        // RET 4; EAX = this (`mov eax,ecx`, all of EAX)
//
//   this[+0x00] = 0x0065F614;                          // vtable (written BEFORE the block header is read: block may overlap this)
//   n = *(uint32_t*)block & 0x00FFFFFF;                // the low 24 bits of the first dword are the data size + 4
//   this[+0x04] = n - 4;                               // remaining size
//   this[+0x08] = block + 4;                           // data start
//   this[+0x0C] = block + 4;                           // cursor
//   return this;
//
// Convention from the asm (ECX = this stored through, `RET 4`) and the callers (CreateGeoms 0x0041ECE1 etc.: `push block ; mov ecx,.. ; call`): __thiscall, one stack argument.
// Verified in the function lab (tests/lab/FUN_005bf870.cpp), including block == this. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005bf870(void* self, void* /*edx*/, const void* block) {
    h2::wr<uint32_t>(self, 0x00, 0x0065F614u);
    const uint32_t n = h2::rd<uint32_t>(block, 0) & 0x00FFFFFFu;
    const uint32_t data = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(block)) + 4u;
    h2::wr<uint32_t>(self, 0x04, n - 4u);
    h2::wr<uint32_t>(self, 0x08, data);
    h2::wr<uint32_t>(self, 0x0C, data);
    return self;
}

} // namespace h2::impl
