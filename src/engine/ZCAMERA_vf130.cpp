// ZCAMERA vtable slot 130 -- 0x00430560 -- store the argument at this+0x68.
//
//   uint32_t __thiscall ZCAMERA_vf130(ZCAMERA* this, uint32_t a1);     // RET 4; EAX = a1 (the argument, still in EAX from `mov eax,[esp+4]`)
//
//   this[0x68] = a1;                // `mov eax,[esp+4]; mov [ecx+0x68],eax; ret 4`
//   return a1;                      // EAX is the argument: callers may read it (it is not a void function)
//
// A leaf that touches neither ECX nor EDX (the hook stub preserves them for the caller as the original does). No calls, no globals.
// Verified in the function lab (tests/lab/ZCAMERA_vf130.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZCAMERA_vf130(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 0x68, a1);
    return a1;
}

} // namespace h2::impl
