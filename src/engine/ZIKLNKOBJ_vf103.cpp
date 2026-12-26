// ZIKLNKOBJ vtable slot 103 -- 0x004715E0 -- call vf207 or vf208 depending on bit 17 of the flags at +0x137, then tail call 0x0047C5A0.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf103(ZIKLNKOBJ* this);                            // plain RET; EAX = the callee's result
//
// if (this->0x137 & 0x20000) this.vf207(); else this.vf208();      // virtual slots 0x33C/4 = 207 and 0x340/4 = 208, no stack args, results dropped
// return callThis(0x0047C5A0, this);                               // `jmp 0x0047c5a0` (from two sites), ECX = this
// The EAX at the jump (the vcall result) is not an input of 0x0047C5A0, which writes EAX first (mov eax,[esi]) and on its only path to the RET (mov eax,[esi+0x71]).
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf103.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf103(void* self, void* /*edx*/) {
    if ((rd<uint32_t>(self, 0x137) & 0x20000u) != 0) h2::vcall<uint32_t>(self, 207);
    else h2::vcall<uint32_t>(self, 208);
    return h2::callThis<uint32_t>(0x0047C5A0, self);
}

} // namespace h2::impl
