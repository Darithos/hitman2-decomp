// FUN_005e3200 -- 0x005E3200 -- read the dword at (*this + 5) and store it through the argument pointer; returns the argument.
//
//   uint32_t* __thiscall FUN_005e3200(void* this, uint32_t* out);        // RET 4 (caller FUN_005E2BF0 0x005E2CCF); EAX = out (`mov eax,[esp+4]` stays)
//
//   p = *(void**)this;  v = *(uint32_t*)(p + 5);  *out = v;  return out;          // the value is read first, then stored (out may alias the source)
// The +5 field is unaligned (packed node struct): h2::rd / h2::wr compile to plain unaligned movs.
// Verified in the function lab (tests/lab/FUN_005e3200.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005e3200(void* self, void* /*edx*/, void* out) {
    const void* const p = h2::rdp(self, 0);
    const uint32_t v = h2::rd<uint32_t>(p, 5);
    h2::wr<uint32_t>(out, 0, v);
    return out;
}

} // namespace h2::impl
