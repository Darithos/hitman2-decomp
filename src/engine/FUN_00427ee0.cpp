// FUN_00427ee0 -- 0x00427EE0 -- clear one field: this->0x24 = 0 (single caller: MarkNonRunTime at 0x0041FD18).
//
//   uint32_t __thiscall FUN_00427ee0(void* this);     // plain RET, no stack argument; EAX is NEVER written: the CALLER's EAX comes back unchanged (`entryEax`, copied into EDX by the hook stub)
//
// Verified in the function lab (tests/lab/FUN_00427ee0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00427ee0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x24, 0u);
    return entryEax;
}

} // namespace h2::impl
