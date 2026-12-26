// FUN_005b6b70 -- 0x005B6B70 -- setter: store the argument into the (unaligned) dword at this+0x0D and return it.
//
//   uint32_t __thiscall FUN_005b6b70(void* this, uint32_t value);    // RET 4; EAX = value (`mov eax,[esp+4]` stays in EAX, all of EAX)
//
//   *(uint32_t*)(this + 0x0D) = value;
//
// Caller: 0x0042B904 (in Load: `push edx ; lea ecx,[ebp-0x24] ; call`; the result is not read there).
// Verified in the function lab (tests/lab/FUN_005b6b70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b6b70(void* self, void* /*edx*/, uint32_t value) {
    h2::wr<uint32_t>(self, 0x0D, value);
    return value;
}

} // namespace h2::impl
