// FUN_004d0870 -- 0x004D0870 -- (slot 13 of the vtable 0x00652D00 that the constructor 0x004D17CB stores at +0: 0x652D00 + 0x34 = 0x00652D34) forward both arguments to 0x004D00B0 of the embedded
// base at this + 0x72 and return 0.
//
//   uint32_t __thiscall FUN_004d0870(void* this, uint32_t a0, uint32_t a1);     // RET 8; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   0x004D00B0(this + 0x72, a0, a1);           // __thiscall, RET 8, the arguments in the same order (pushed a1, a0); result ignored
//   return 0;
//
// Verified in the function lab (tests/lab/FUN_004d0870.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d0870(void* self, void* /*edx*/, uint32_t a0, uint32_t a1) {
    h2::callThis<uint32_t>(0x004D00B0, static_cast<uint8_t*>(self) + 0x72, a0, a1);
    return 0u;
}

} // namespace h2::impl
