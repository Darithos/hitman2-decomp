// FUN_005e3910 -- 0x005E3910 -- vtable method (slot 11 of the class with vtable 0x00661360): allocate through 0x005D4FD0 with the argument.
//
//   uint32_t __thiscall FUN_005e3910(void* this /*unused*/, uint32_t a0);       // RET 4 (data ref 0x0066138C: vtable-only slot)
//
//   return 0x005D4FD0(a0);        // __cdecl, `push eax ; call ; add esp,4`; EAX = its result
// 0x005D4FD0 writes EAX as its first instruction (`mov eax,[0x6643CC]`), so a plain call returns exactly what the original leaves in EAX.
// Verified in the function lab (tests/lab/FUN_005e3910.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e3910(void* /*ecx*/, void* /*edx*/, uint32_t a0) {
    return h2::callCdecl<uint32_t>(0x005D4FD0, a0);
}

} // namespace h2::impl
