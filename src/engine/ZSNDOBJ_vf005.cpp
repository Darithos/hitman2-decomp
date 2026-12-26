// ZSNDOBJ vtable slot 5 -- 0x00454C40 -- write the sound object to a save-game stream: the base part first, then the dword at +0x1C and the byte at +0x20.
//
//   uint32_t __thiscall ZSNDOBJ_vf005(ZSNDOBJ* this, ZSaveGame* sg);              // RET 4; EAX = the FULL register, see below (not a bool)
//
// r = 0x0043BBF0(this, sg)               (__thiscall, RET 4: the base class write; only AL is tested)
// if (AL(r) == 0) return r;              (early exit: EAX is the callee's full EAX)
// 0x0042BDC0(sg, this->+0x1C)            (__thiscall on the stream: operator<<(int), RET 4; result ignored)
// r2 = 0x0042BE00(sg, (uint8_t)this->+0x20)   (__thiscall on the stream: operator<<(bool), RET 4; the byte is zero-extended: `xor ecx,ecx; mov cl,[esi+0x20]`)
// return (r2 & 0xFFFFFF00) | 1;          (`mov al,1` after the last call: only AL is written, bits 8..31 stay what 0x0042BE00 left in EAX)
//
// EAX: 0x0042BE00 (and 0x0042BDC0, 0x0043BBF0) always write all of EAX (`mov eax,esi` / the callee chain), so no entryEax and no preload thunk are needed; in practice the real 0x0043BBF0
// always returns AL = 1 (it ends in `mov al,1`), so the early exit cannot happen with the real callee (the lab forces it with a mock). The memory reads of +0x1C and +0x20 happen AFTER the
// previous call (the original does not keep them in registers across calls).
// Verified in the function lab (tests/lab/ZSNDOBJ_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSNDOBJ_vf005(void* self, void* /*edx*/, void* sg) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BBF0, self, sg);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BDC0, sg, rd<uint32_t>(self, 0x1C));
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BE00, sg, static_cast<uint32_t>(rd<uint8_t>(self, 0x20)));
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
