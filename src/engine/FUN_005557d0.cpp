// FUN_005557d0 -- 0x005557D0 (saveinv.cpp, CSaveInventory family, unnamed) -- getter: `mov eax,[ecx+0x10] ; inc eax ; ret`, i.e. this->0x10 + 1.
//
//   uint32_t __thiscall FUN_005557d0(void* this);      // plain RET, no stack argument; EAX = [this+0x10] + 1 (all of EAX, wraps at 2^32)
//
// Called from CSaveInventory::Load (direct calls with ECX = this).
// Verified in the function lab (tests/lab/FUN_005557d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005557d0(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x10) + 1u;
}

} // namespace h2::impl
