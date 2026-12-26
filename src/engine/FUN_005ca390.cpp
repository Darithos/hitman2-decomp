// FUN_005ca390 -- 0x005CA390 -- vtable entry 0x0065F674 (table starting at 0x0065F640): zero-extended word at a+8.
//
//   uint32_t __thiscall FUN_005ca390(void* this, void* a);   // RET 4 (only referenced from the vtable at 0x0065F674: no direct caller); ECX is not used
//
//   return (uint16_t)[a+8] ;
// EAX AT THE RET: `movzx eax,word ptr [eax+8]` writes all of EAX.
// Verified in the function lab (tests/lab/FUN_005ca390.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca390(void* /*ecx*/, void* /*edx*/, void* a) {
    return h2::rd<uint16_t>(a, 8);
}

} // namespace h2::impl
