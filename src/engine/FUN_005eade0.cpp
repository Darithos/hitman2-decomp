// FUN_005eade0 -- 0x005EADE0 -- SDL engine vtable slot (data reference 0x006615A0): `return 1` (xor eax,eax ; inc eax ; ret).
//
//   uint32_t __thiscall FUN_005eade0(void* this);        // plain RET, no stack argument, ECX unused; vtable data reference only (no direct caller)
//
// EAX at the RET = 1 in full (`xor eax,eax ; inc eax`). Verified in the function lab (tests/lab/FUN_005eade0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005eade0(void* /*self*/, void* /*edx*/) {
    return 1u;
}

} // namespace h2::impl
