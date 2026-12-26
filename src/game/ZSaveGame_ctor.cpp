// ZSaveGame::ZSaveGame(const ZSaveGame&) -- 0x00406EE0 -- copy constructor: copy the dwords at +0x04..+0x20 from `src`, then store the vtable 0x63B6C4.
// 
//   ZSaveGame* __thiscall ZSaveGame_copy_ctor(ZSaveGame* this, const ZSaveGame* src);        // RET 4, returns this
//
// Verified in the function lab (tests/lab/ZSaveGame_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZSaveGame_ctor(void* self, void* /*edx*/, const void* src) {
    for (uintptr_t off = 0x04; off <= 0x20; off += 4) wr<uint32_t>(self, off, rd<uint32_t>(src, off));
    wr<uint32_t>(self, 0, 0x63B6C4);                 // the vtable pointer is set, not copied
    return self;
}

} // namespace h2::impl
