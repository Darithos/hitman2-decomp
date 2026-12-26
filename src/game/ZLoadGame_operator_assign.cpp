// ZLoadGame& ZLoadGame::operator=(const ZLoadGame&) -- 0x00407010 -- assignment: copy the dwords at +0x04..+0x20 from `src`; the vtable pointer (+0) is left alone.
// 
//   ZLoadGame* __thiscall ZLoadGame_operator_assign(ZLoadGame* this, const ZLoadGame* src);   // RET 4, returns this
//
// Verified in the function lab (tests/lab/ZLoadGame_operator_assign.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZLoadGame_operator_assign(void* self, void* /*edx*/, const void* src) {
    for (uintptr_t off = 0x04; off <= 0x20; off += 4) wr<uint32_t>(self, off, rd<uint32_t>(src, off));
    return self;
}

} // namespace h2::impl
