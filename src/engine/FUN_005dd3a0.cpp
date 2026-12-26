// FUN_005dd3a0 -- 0x005DD3A0 -- scriptengine.cpp: double the capacity of a dword array container {data at +0, count at +4}: allocate 2*count dwords, copy the old elements over, free the
// old block and store the doubled count back.
//
//   uint32_t __thiscall FUN_005dd3a0(void* this);        // plain RET, no stack argument; EAX = the result of the free call 0x005F4400 (the last call; nothing writes EAX after it)
//
//   old = [this] ;  n2 = [this+4] << 1 ;
//   new = 0x005D4FD0(n2 * 4) ;                            // __cdecl allocator (RET 0, `add esp,4`), reads [esp+4] only
//   [this] = new ;
//   for (i = 0; i < [this+4]; ++i) [[this] + i*4] = old[i] ;      // the count is re-read from [this+4] before every compare (`mov ecx,[esi+4]` in the loop), [this] too
//   r = 0x005F4400(old) ;                                 // __cdecl free (RET 0, `add esp,4`): writes EAX on its first instruction, so EAX at the ret is exactly its result
//   [this+4] = n2 ;  return r ;
//
// Verified in the function lab (tests/lab/FUN_005dd3a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall FUN_005dd3a0(void* self, void* /*edx*/) {
    const uint32_t old = rd<uint32_t>(self, 0);
    const uint32_t n2 = rd<uint32_t>(self, 4) << 1;
    const uint32_t nb = h2::callCdecl<uint32_t>(0x005D4FD0, n2 * 4u);
    uint32_t n = rd<uint32_t>(self, 4);
    wr<uint32_t>(self, 0, nb);
    uint32_t i = 0;
    if (n != 0) {
        do {
            const uint32_t dst = rd<uint32_t>(self, 0);
            const uint32_t v = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(old)), i * 4u);
            wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(dst)), i * 4u, v);
            n = rd<uint32_t>(self, 4);
            ++i;
        } while (i < n);
    }
    const uint32_t r = h2::callCdecl<uint32_t>(0x005F4400, old);
    wr<uint32_t>(self, 4, n2);
    return r;
}

} // namespace h2::impl
