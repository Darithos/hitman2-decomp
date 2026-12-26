// ZPathfinder3 vtable slot 131 -- 0x00599A90 -- address of entry `index` of an 8-byte-entry table at this->+0x7C (1-based), or 0 for index 0.
//
//   void* __thiscall ZPathfinder3_vf131(ZPathfinder3* this, uint32_t index);   // RET 4
//
// index == 0: 0;  otherwise (this->+0x7C) + index * 8 - 8 (32-bit wrap). The result is not dereferenced.
// Verified in the function lab (tests/lab/ZPathfinder3_vf131.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZPathfinder3_vf131(void* self, void* /*edx*/, uint32_t index) {
    if (index == 0) return nullptr;
    return reinterpret_cast<void*>(static_cast<uintptr_t>(rd<uint32_t>(self, 0x7C) + index * 8u - 8u));
}

} // namespace h2::impl
