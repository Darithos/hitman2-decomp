// FUN_005dd8e0 -- 0x005DD8E0 -- address of a field inside a script object's data: `[[this+0x84]+0x3C] + [this+0x8C]`.
//
//   uint32_t __thiscall FUN_005dd8e0(void* this);                // plain RET, no stack argument (callers 0x005DA99D, 0x005DA9D4, ... : `mov ecx,esi ; call`, the result is dereferenced)
//
//   return [[this+0x84] + 0x3C] + [this+0x8C] ;                  // EAX = the sum, all of EAX (32-bit wrap-around); nothing is written
// Verified in the function lab (tests/lab/FUN_005dd8e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd8e0(void* self, void* /*edx*/) {
    void* const obj = h2::rdp(self, 0x84);
    const uint32_t base = h2::rd<uint32_t>(obj, 0x3C);
    return base + h2::rd<uint32_t>(self, 0x8C);
}

} // namespace h2::impl
