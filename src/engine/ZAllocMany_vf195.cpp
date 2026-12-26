// ZAllocMany vtable slot 195 -- 0x00447C00 -- initialise from a source record: three dwords copied, the source pointer remembered.
//
//   const void* __thiscall ZAllocMany_vf195(ZAllocMany* this, const void* src, int32_t count);   // RET 8; RETURNS src (arg1, EAX = the pointer), callers use it
//
// this->+0x20 = src->+0x2B;  this->+0x10 = (count == -1) ? src->+0x27 : count;  this->+0x04 = src->+0x1F;  this->+0x6A = (uint32)src;  return src.
// Performed in exactly this order (reads from src after earlier stores matter when src overlaps this).
// Verified in the function lab (tests/lab/ZAllocMany_vf195.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

const void* __fastcall ZAllocMany_vf195(void* self, void* /*edx*/, const void* src, int32_t count) {
    wr<uint32_t>(self, 0x20, rd<uint32_t>(src, 0x2B));
    const uint32_t n = (count == -1) ? rd<uint32_t>(src, 0x27) : static_cast<uint32_t>(count);
    wr<uint32_t>(self, 0x10, n);
    wr<uint32_t>(self, 0x04, rd<uint32_t>(src, 0x1F));
    wr<uint32_t>(self, 0x6A, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(src)));
    return src;
}

} // namespace h2::impl
