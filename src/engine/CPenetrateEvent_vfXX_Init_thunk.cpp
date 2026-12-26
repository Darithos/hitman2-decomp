// CPenetrateEvent_vfXX_Init_thunk -- 0x004D6FE0 -- two-argument vtable entry that forwards its SECOND argument to the one-argument init routine 0x004D6FA0 (the first is dropped).
//
//   uint32_t __thiscall CPenetrateEvent_vfXX_Init_thunk(CPenetrateEvent* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the result of the 0x004D6FA0 call
//
//   mov eax,[esp+8] ; push eax ; call 0x004D6FA0 (ECX = this untouched) ; ret 8
//   => return callThis(0x004D6FA0, this, a2);        (a1 is never read)
//
// EAX AT THE RET: the result of 0x004D6FA0. That callee ends `call 0x004206E0 ; mov [0x6AE8F0],ax ; pop esi ; ret 4`: EAX there is the result of 0x004206E0, and the EAX that
// 0x004206E0 receives was loaded INSIDE 0x004D6FA0 (`mov eax,[0x6A8C64]`), never this thunk's caller's EAX. So whatever 0x004206E0 leaves is independent of the caller of the thunk
// and the plain call result is exactly the original's EAX (no entryEax, no preload thunk needed).
// Verified in the function lab (tests/lab/CPenetrateEvent_vfXX_Init_thunk.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall CPenetrateEvent_vfXX_Init_thunk(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t a2) {
    return h2::callThis<uint32_t>(0x004D6FA0, self, a2);
}

} // namespace h2::impl
