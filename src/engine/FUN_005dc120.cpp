// FUN_005dc120 -- 0x005DC120 -- identity thunk: returns this (`mov eax,ecx ; ret`); used by the script compiler to take the address of a temporary cell (20 callers around 0x005D9B59..0x005DA082).
//
//   uint32_t __thiscall FUN_005dc120(void* this);                   // plain RET, no stack argument
//
//   return this ;                                                   // all of EAX
//
// Verified in the function lab (tests/lab/FUN_005dc120.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005dc120(void* self, void* /*edx*/) {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
