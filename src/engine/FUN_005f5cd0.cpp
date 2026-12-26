// FUN_005f5cd0 -- 0x005F5CD0 -- element address in an array of dwords: return [this+0x1205] + a1*4.
//
//   uint32_t __thiscall FUN_005f5cd0(void* this, uint32_t a1);      // RET 4; EAX = [this+0x1205] + 4*a1 (`lea eax,[eax+ecx*4]`: 32-bit wrap-around, all of EAX)
//
// Direct caller: FUN_005f5e70 at 0x005F5EFE (`push eax ; mov ecx,ebx ; call 0x005f5cd0`: __thiscall, one argument pushed, the callee pops it).
// Verified in the function lab (tests/lab/FUN_005f5cd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005f5cd0(void* self, void* /*edx*/, uint32_t a1) {
    return h2::rd<uint32_t>(self, 0x1205) + a1 * 4u;
}

} // namespace h2::impl
