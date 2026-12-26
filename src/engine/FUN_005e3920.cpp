// FUN_005e3920 -- 0x005E3920 -- vtable method (slot 12 of the class with vtable 0x00661360): free the pointer argument through 0x005F4400 unless it is null.
//
//   uint32_t __thiscall FUN_005e3920(void* this /*unused*/, void* p);       // RET 4 (data ref 0x00661390: vtable-only slot)
//
//   if (p == 0) return 0;         // `mov eax,[esp+4] ; test eax,eax ; jz end`: EAX = p = 0 (all of EAX)
//   return 0x005F4400(p);         // __cdecl, `push eax ; call ; pop ecx`; EAX = its result (it writes EAX as its first instruction)
// Verified in the function lab (tests/lab/FUN_005e3920.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e3920(void* /*ecx*/, void* /*edx*/, uint32_t p) {
    if (p == 0u) return 0u;
    return h2::callCdecl<uint32_t>(0x005F4400, p);
}

} // namespace h2::impl
