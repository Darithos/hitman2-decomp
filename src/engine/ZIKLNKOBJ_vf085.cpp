// ZIKLNKOBJ vtable slot 85 -- 0x00471660 -- call vf253, then tail call 0x0047F300.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf085(ZIKLNKOBJ* this);                            // plain RET; EAX = the callee's result
//
// this.vf253();                         // virtual slot 0x3F4/4 = 253, no stack args, result dropped
// return callThis(0x0047F300, this);    // `jmp 0x0047f300`, ECX = this
// 0x0047F300 writes EAX first (mov eax,[esi+0x6c]) so the vcall result is no input of it; its result is returned in full.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf085.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf085(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 253);
    return h2::callThis<uint32_t>(0x0047F300, self);
}

} // namespace h2::impl
