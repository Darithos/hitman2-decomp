// ZFRAME vtable slot 148 -- 0x004C16C0 -- store a new (a, b) pair (two ints, +0xC0 and +0xC4); only if it differs from the stored pair, rebuild the frame (0x004C1120).
//
//   uint32_t __thiscall ZFRAME_vf148(ZFRAME* this, uint32_t a, uint32_t b);      // RET 8; EAX depends on the path, see below
//
// if (this[0xC0] == a && this[0xC4] == b) return a;        // EAX = a: the original loaded it with `mov eax,[esp+4]` for the compare and never touches EAX again
// this[0xC0] = a;  this[0xC4] = b;
// return callThis(0x004C1120, this);                       // __thiscall, no stack args, plain RET; EAX = its result (ZFRAME slot 131 result: ZWINOBJ_vf131 0x004BAD80)
//
// The second field is only compared when the first one matched (`jnz` skips the second `cmp`), the stores happen before the call and ECX stays `this` for it.
//
// Callee EAX audit: 0x004C1120 is entered with EAX dead (its first EAX use is `mov eax,[esi]` at 0x004C1131, before any call or ret), so the EAX at its RET (the result of
// its final virtual call `[this+0x20C]` = ZFRAME slot 131) never depends on the caller's EAX: a plain call returns exactly what the original returns, no entryEax /
// preload thunk is needed.
// Verified in the function lab (tests/lab/ZFRAME_vf148.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZFRAME_vf148(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    if (rd<uint32_t>(self, 0xC0) == a && rd<uint32_t>(self, 0xC4) == b) return a;
    wr<uint32_t>(self, 0xC0, a);
    wr<uint32_t>(self, 0xC4, b);
    return h2::callThis<uint32_t>(0x004C1120, self);
}

} // namespace h2::impl
