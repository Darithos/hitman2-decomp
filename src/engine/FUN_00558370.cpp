// FUN_00558370 -- 0x00558370 -- returns -1 (`or eax,0xFFFFFFFF ; ret`): a trivial virtual-slot body (saveloadmenups2.cpp; referenced only from the vtable slot at 0x0065CA00).
//
//   uint32_t __thiscall FUN_00558370(void* this);       // plain RET, no stack argument; ECX and EDX are not read; EAX = 0xFFFFFFFF (all of EAX: `or eax,-1` ignores the entry value)
//
// No direct caller (vtable slot only): the convention comes from the asm. The `__fastcall(void*, void*)` shape passes ECX/EDX through and pops nothing, like the original.
// Verified in the function lab (tests/lab/FUN_00558370.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_00558370(void* /*self*/, void* /*edx*/) {
    return 0xFFFFFFFFu;
}

} // namespace h2::impl
