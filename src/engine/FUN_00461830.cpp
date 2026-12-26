// FUN_00461830 -- 0x00461830 -- pop one entry of a 64-entry record stack: when the count at this+0x6B3 is > 0, decrement it and process the entry that is now the top (0x00461DD0).
// Caller: ClassFrameUpdate 0x00461590 (`mov esi,ecx ; call`, EAX unused there).
//
//   uint32_t __thiscall FUN_00461830(void* this);          // plain RET, no stack argument
//
//   n = (int32_t)[this+0x6B3];  if (n <= 0) return n;  n -= 1;  [this+0x6B3] = n;  return 0x00461DD0(this, n);     // __thiscall, RET 4
//
// EAX: n (the loaded count, signed compare `jle`) on the early path, else the result of 0x00461DD0, whose first instruction is `mov eax,[esp+4]`: it never returns the caller's EAX
// (callee-EAX rule: nothing to preload). The count is stored BEFORE the call (`push eax ; mov [ecx+0x6B3],eax ; call`).
// Verified in the function lab (tests/lab/FUN_00461830.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00461830(void* self, void* /*edx*/) {
    int32_t n = h2::rd<int32_t>(self, 0x6B3);
    if (n <= 0) return static_cast<uint32_t>(n);
    --n;
    h2::wr<int32_t>(self, 0x6B3, n);
    return h2::callThis<uint32_t>(0x00461DD0, self, static_cast<uint32_t>(n));
}

} // namespace h2::impl
