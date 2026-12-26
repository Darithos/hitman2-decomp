// FUN_005df800 -- 0x005DF800 -- return the address of a constant (hostinterface.cpp): `mov eax,0x00680DF4 ; ret`.
//
//   uint32_t __cdecl FUN_005df800(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = 0x00680DF4 (all of EAX, the ADDRESS, not a read of it)
//
// Only referenced by a data pointer (0x00661298, a vtable slot of the script-VM host classes, called as a no-argument method): the stub neither reads ECX nor pops anything, so
// the convention is the same for `__thiscall` and `__cdecl` callers. 0x00680DF4 is an address-of immediate (nothing is read there).
// Verified in the function lab (tests/lab/FUN_005df800.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_005df800() {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00680DF4)));
}

} // namespace h2::impl
