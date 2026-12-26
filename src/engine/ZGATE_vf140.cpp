// ZGATE::vf140 -- 0x0043A7A0 -- mov eax,[esp+4]; mov [ecx+0x53],eax; ret 4: stores the stack argument in the UNALIGNED dword this+0x53 and returns it.
//
//   uint32_t __thiscall ZGATE_vf140(ZGATE* this, uint32_t value);   // RET 4; returns value
//
// EAX = the argument (all 32 bits).
// Verified in the function lab (tests/lab/ZGATE_vf140.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGATE_vf140(void* self, void* /*edx*/, uint32_t value) {
    wr<uint32_t>(self, 0x53, value);
    return value;
}

} // namespace h2::impl
