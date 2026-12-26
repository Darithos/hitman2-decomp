// ZLNKOBJ vtable slot 162 -- 0x0047CAE0 -- tail-call thunk: ECX = this->0x8 (the object at +8), then `jmp 0x005BCCA0`.
//
//   uint32_t __thiscall ZLNKOBJ_vf162(ZLNKOBJ* this, uint32_t a1, void* out);   // the jump target's RET 8; EAX = the callee's EAX (= out)
//
//   mov ecx,[ecx+8] ; jmp 0x005BCCA0            (a TAIL CALL: the callee's RET 8 is this function's RET, its EAX is ours)
//   return callThis(0x005BCCA0, this->0x8, a1, out);
//
// 0x005BCCA0 (this, a1, out): calls 0x005C2080 and copies 3 dwords (this+0x24..0x2c) to `out`; it ends with `mov eax,[esp+0xc]` (= out) before its only ret, so it writes all of EAX on
// every path and the caller's EAX never matters: no entryEax needed.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf162.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf162(void* self, void* /*edx*/, uint32_t a1, void* out) {
    return h2::callThis<uint32_t>(0x005BCCA0, rdp(self, 0x8), a1, out);
}

} // namespace h2::impl
