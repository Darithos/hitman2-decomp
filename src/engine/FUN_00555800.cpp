// FUN_00555800 -- 0x00555800 (saveinv.cpp, CSaveInventory family, unnamed) -- getter: `mov eax,[ecx+0x34] ; inc eax ; ret`, i.e. this->0x34 + 1.
//
//   uint32_t __thiscall FUN_00555800(void* this);      // plain RET, no stack argument; EAX = [this+0x34] + 1 (all of EAX, wraps at 2^32)
//
// Called from CSaveInventory::Load (direct calls with ECX = this).
// Verified in the function lab (tests/lab/FUN_00555800.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00555800(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x34) + 1u;
}

} // namespace h2::impl
