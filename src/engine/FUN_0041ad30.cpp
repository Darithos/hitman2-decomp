// FUN_0041ad30 -- 0x0041AD30 -- vtable slot 53 of the heap-wrapper classes (0x0063C14C / 0x0063C22C): clear three dwords of the object.
//
//   uint32_t __thiscall FUN_0041ad30(void* this);                      // plain RET; EAX = 0 (`xor eax,eax` is the instruction that makes the zero, all of EAX)
//
//   [this+8] = [this+0xC] = [this+0x10] = 0;  return 0;
// Convention: reads ECX (this), no stack arguments, vtable-only.
// Verified in the function lab (tests/lab/FUN_0041ad30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_0041ad30(void* self, void* /*edx*/) {
    wr<uint32_t>(self, 0x8, 0u);
    wr<uint32_t>(self, 0xC, 0u);
    wr<uint32_t>(self, 0x10, 0u);
    return 0u;
}

} // namespace h2::impl
