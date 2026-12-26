// FUN_00555fa0 -- 0x00555FA0 (saveinv.cpp, CSaveInventory family, unnamed) -- constant: `mov eax,4 ; ret`.
//
//   uint32_t __thiscall FUN_00555fa0(void* this);      // plain RET, no stack argument; ECX/EDX are not read; EAX = 4 (all of EAX)
//
// No direct caller: only a vtable slot (data reference at 0x0065C84C), so the convention is the plain method form (a slot is called with this in ECX); it reads nothing, whatever the
// receiver passes in ECX / on the stack makes no difference to the result.
// Verified in the function lab (tests/lab/FUN_00555fa0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_00555fa0(void* /*self*/, void* /*edx*/) {
    return 4u;
}

} // namespace h2::impl
