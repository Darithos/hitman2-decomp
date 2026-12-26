// FUN_00505b30 -- 0x00505B30 -- return the ADDRESS of the global at 0x0068DD04 (`mov eax,0x68DD04 ; ret`). Called without arguments from FUN_005315A0 (0x0053168E) and MapActionStrings
// (0x0056FA8F): `call 0x00505B30 ; mov [esp+x],eax` (the result is stored as a pointer; ECX/EDX are not read).
//
//   uint32_t __cdecl FUN_00505b30(void);          // plain RET, no stack argument, ECX/EDX not read; EAX = 0x0068DD04 (written in full)
//
//   return &g_0068DD04;                           // no memory access: the address of the global (h2::gaddr)
//
// Verified in the function lab (tests/lab/FUN_00505b30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_00505b30() {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068DD04)));
}

} // namespace h2::impl
