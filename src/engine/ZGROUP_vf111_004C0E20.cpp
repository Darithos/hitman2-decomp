// ZGROUP vtable slot 111 (override at 0x004C0E20) -- a bare tail jump to 0x0042F6E0.
//
//   uint32_t __thiscall ZGROUP_vf111_004C0E20(ZGROUP* this, void* src);              // RET 4 (the callee's); EAX = the callee's result
//
// 0x0042F6E0 is itself a `jmp 0x0043F960` stub (copy the flag/position fields of *src into this, then jmp 0x0043C870 = virtual slot 19 of this with the same
// argument, RET 4). `this` stays in ECX and the one stack argument is the callee's, so the whole function is a tail call:
//   return callThis(0x0042F6E0, this, src);
// EAX at the jump is never read by the callee (0x0043F960 writes EAX first: mov eax,[esp+4]) so no EAX preload is needed. The callee's EAX is returned in full.
// Verified in the function lab (tests/lab/ZGROUP_vf111_004C0E20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf111_004C0E20(void* self, void* /*edx*/, uint32_t src) {
    return h2::callThis<uint32_t>(0x0042F6E0, self, src);
}

} // namespace h2::impl
