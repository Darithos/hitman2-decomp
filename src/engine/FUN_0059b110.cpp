// FUN_0059b110 -- 0x0059B110 -- (timeslicing.h) set the capacity of a time-sliced queue: clamp the count to 0xFFFF, allocate count*0x15 bytes and reset the records with 0x0059D500.
//
//   uint32_t __thiscall FUN_0059b110(void* this, int32_t n);        // RET 4; EAX = the result of 0x0059D500 (all of EAX)
//
//   if (n > 0xFFFF) n = 0xFFFF;                         // signed compare (`cmp eax,0xffff ; jle`)
//   [this+0x4F] (word) = (uint16_t)n;
//   p = 0x004DFA10((uint32_t)(uint16_t)n * 0x15);        // __cdecl, one stack argument (`push eax ; call ; add esp,4`); the allocator wrapper of particle3.cpp
//   [this+0x93] = p;
//   return 0x0059D500(this /*ECX*/, 1, 1);               // __thiscall, two stack arguments (RET 8), result left in EAX
//
// Callee-EAX: 0x0059D500 writes EAX (`mov eax,[ecx+0x93]`) before its first conditional exit, on every path: a plain call keeps the result.
// Verified in the function lab (tests/lab/FUN_0059b110.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall FUN_0059b110(void* self, void* /*edx*/, int32_t n) {
    if (n > 0xFFFF) n = 0xFFFF;
    const uint16_t w = static_cast<uint16_t>(n);
    wr<uint16_t>(self, 0x4F, w);
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, static_cast<uint32_t>(w) * 0x15u);
    wr<uint32_t>(self, 0x93, p);
    return h2::callThis<uint32_t>(0x0059D500, self, 1u, 1u);
}

} // namespace h2::impl
