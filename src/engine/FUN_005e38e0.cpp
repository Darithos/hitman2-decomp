// FUN_005e38e0 -- 0x005E38E0 -- vtable method (slot 9 of the class with vtable 0x00661360): allocate through 0x005D4FD0 with the first argument; the second argument is ignored.
//
//   uint32_t __thiscall FUN_005e38e0(void* this /*unused*/, uint32_t a0, uint32_t a1 /*unused*/);       // RET 8 (data ref 0x00661384: vtable-only slot)
//
//   return 0x005D4FD0(a0);        // __cdecl, `push eax ; call ; add esp,4` (the callee ends in a plain RET / a tail jump); EAX = its result
// 0x005D4FD0 writes EAX as its first instruction (`mov eax,[0x6643CC]`), so a plain call returns exactly what the original leaves in EAX.
// Verified in the function lab (tests/lab/FUN_005e38e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e38e0(void* /*ecx*/, void* /*edx*/, uint32_t a0, uint32_t /*a1*/) {
    return h2::callCdecl<uint32_t>(0x005D4FD0, a0);
}

} // namespace h2::impl
