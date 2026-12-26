// FUN_005f50b0 -- 0x005F50B0 -- setter: store two dwords at this+4 and this+8.
//
//   uint32_t __thiscall FUN_005f50b0(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = a1
//
//   [this+4] = a1 ; [this+8] = a2 ; return a1 ;
// EAX AT THE RET: `mov eax,[esp+4]` is the first instruction and nothing writes EAX afterwards (EDX carries a2), so EAX = a1 in full: the original is not void.
// Direct caller: FUN_005ef9b0 at 0x005EFA0F (`push ecx ; push edi ; mov ecx,eax ; call 0x005f50b0`: __thiscall, two arguments, the callee pops 8).
// Verified in the function lab (tests/lab/FUN_005f50b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f50b0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::wr<uint32_t>(self, 4, a1);
    h2::wr<uint32_t>(self, 8, a2);
    return a1;
}

} // namespace h2::impl
