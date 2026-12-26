// ZIKLNKOBJ vtable slot 82 (override at 0x00480700) -- a bare tail jump to 0x00471700.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf082_00480700(ZIKLNKOBJ* this);                   // plain RET; EAX = the callee's result
//
// return callThis(0x00471700, this);    // `jmp 0x00471700`, ECX = this, no stack args
// 0x00471700 writes EAX first (mov eax,[esi]) so the entry EAX is no input of it; its result is returned in full.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf082_00480700.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf082_00480700(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00471700, self);
}

} // namespace h2::impl
