// FUN_00591dd0 -- 0x00591DD0 -- (car.cpp) advance the iterator pointed to by the argument by 8 bytes and wrap it to the start of the array at the end.
//
//   uint32_t __thiscall FUN_00591dd0(void* this, uint32_t* it);       // RET 4; EAX = it (`mov eax,[esp+4]`, all of EAX)
//
//   cur = [it] + 8;  [it] = cur;                    // read, add, store (before this is read)
//   base = [this];  n = [this+8];                   // read after the store: `it` may point into this
//   if (cur == base + n*8) [it] = base;             // wrap (a 32-bit add: `lea ecx,[edx+ecx*8]`)
//   return it;
//
// Verified in the function lab (tests/lab/FUN_00591dd0.cpp), including `it` aliasing this. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00591dd0(void* self, void* /*edx*/, uint32_t it) {
    void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(it));
    const uint32_t cur = h2::rd<uint32_t>(p, 0) + 8u;
    h2::wr<uint32_t>(p, 0, cur);
    const uint32_t base = h2::rd<uint32_t>(self, 0);
    const uint32_t n = h2::rd<uint32_t>(self, 8);
    if (cur == base + n * 8u) h2::wr<uint32_t>(p, 0, base);
    return it;
}

} // namespace h2::impl
