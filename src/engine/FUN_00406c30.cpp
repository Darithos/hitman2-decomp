// FUN_00406c30 -- 0x00406C30 -- call 0x005B3060 on the string member at this+0x143 (its result is dropped), then return 0x005B3330(this). The stack argument is NOT used.
//
//   uint32_t __thiscall FUN_00406c30(void* this, uint32_t /*unused*/);   // RET 4 (callers push a string address: `push 0x6811E4 ; mov ecx,ebp ; call`), EAX = the result of 0x005B3330
//
//   0x005B3060(this+0x143)     // __thiscall, no stack argument: `mov eax,[ecx] ; ret` (the first dword of the member)
//   return 0x005B3330(this)    // __thiscall, no stack argument: `mov ecx,[ecx+4] ; jmp 0x005FCFA0` (that one ends `mov eax,[esi+0x220] ; inc eax ; ret`: EAX is always written in full)
// Verified in the function lab (tests/lab/FUN_00406c30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00406c30(void* self, void* /*edx*/, uint32_t /*unused*/) {
    h2::callThis<uint32_t>(0x005B3060, static_cast<const uint8_t*>(self) + 0x143);
    return h2::callThis<uint32_t>(0x005B3330, self);
}

} // namespace h2::impl
