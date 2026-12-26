// ZIKLNKOBJ vtable slot 102 -- 0x004715C0 -- save the flag dword at +0x105 into +0x137, clear bit 17 of +0x105, then tail call 0x0047C560.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf102(ZIKLNKOBJ* this);                            // plain RET; EAX = the callee's result (0x0047C560 ends in xor eax,eax: 0)
//
// f = this->0x105;  this->0x137 = f;  this->0x105 = f & 0xFFFDFFFF;  return callThis(0x0047C560, this);     // `jmp 0x0047c560`, ECX = this
// The callee writes EAX on its only path (xor eax,eax before the RET), the entry EAX (= f & 0xFFFDFFFF at the jump) is not an input of it.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf102.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf102(void* self, void* /*edx*/) {
    const uint32_t f = rd<uint32_t>(self, 0x105);
    wr<uint32_t>(self, 0x137, f);
    wr<uint32_t>(self, 0x105, f & 0xFFFDFFFFu);
    return h2::callThis<uint32_t>(0x0047C560, self);
}

} // namespace h2::impl
