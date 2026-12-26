// ZSaveGame& ZSaveGame::operator=(const ZSaveGame&) -- 0x00406F20 -- assignment: copy the dwords at +0x04..+0x20 from `src`; the vtable pointer (+0) is left alone.
// 
//   ZSaveGame* __thiscall ZSaveGame_operator_assign(ZSaveGame* this, const ZSaveGame* src);   // RET 4, returns this
//
// Verified in the function lab (tests/lab/ZSaveGame_operator_assign.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZSaveGame_operator_assign(void* self, void* /*edx*/, const void* src) {
    for (uintptr_t off = 0x04; off <= 0x20; off += 4) wr<uint32_t>(self, off, rd<uint32_t>(src, off));
    return self;
}

} // namespace h2::impl
