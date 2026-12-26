// FUN_00596bb0 -- 0x00596BB0 -- getter: return the dword at this+0x10 (the state word that 0x00596AE0 / 0x00596BE0 write: 0, 1 or 2).
//
//   uint32_t __thiscall FUN_00596bb0(void* this);       // plain RET, no stack argument; EAX = [this+0x10] (`mov eax,[ecx+0x10]`, all of EAX)
//
// Convention from the asm (ECX read, plain RET, no stack read); no direct caller (vtable slot / data reference only).
// Verified in the function lab (tests/lab/FUN_00596bb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00596bb0(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x10);
}

} // namespace h2::impl
