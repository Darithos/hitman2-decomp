// ZHM2SniperScope::Init -- 0x004CCD30 -- (slot 32 of the vtable 0x00652E70 that the constructor 0x004D1AD4 stores: 0x652E70 + 0x80 = 0x00652EF0) forward to the embedded base at this + 0x72: `0x004CC9E0(this + 0x72, a2)`.
//
//   uint32_t __thiscall ZHM2SniperScope_Init(void* this, uint32_t a1, uint32_t a2);     // RET 8; EAX = the result of 0x004CC9E0
//
//   return 0x004CC9E0(this + 0x72, a2);       // __thiscall, RET 4, ECX = this + 0x72; `mov eax,[esp+8]` is the SECOND argument, a1 is not used
//
// Callee-EAX: 0x004CC9E0 writes EAX before it returns (`mov eax,[ecx]`, then the slot result), it never returns the caller's EAX: a plain call keeps the result.
// Verified in the function lab (tests/lab/ZHM2SniperScope_Init.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2SniperScope_Init(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t a2) {
    return h2::callThis<uint32_t>(0x004CC9E0, static_cast<uint8_t*>(self) + 0x72, a2);
}

} // namespace h2::impl
