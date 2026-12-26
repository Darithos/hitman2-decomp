// ZIKLNKOBJ vtable slot 245 -- 0x004709C0 -- tail call 0x004722C0 on the object stored at this+0x1F5.
//
//   uint32_t __thiscall ZIKLNKOBJ_vf245(ZIKLNKOBJ* this);                            // plain RET; EAX = the callee's result
//
// return callThis(0x004722C0, this->0x1F5);                                          // `jmp 0x004722c0` with ECX = [this+0x1F5]; no stack args
// 0x004722C0 starts with `mov eax,fs:[0]` (EAX is overwritten at once), so the entry EAX is irrelevant and the callee's result is returned in full.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf245.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf245(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x004722C0, rdp(self, 0x1F5));
}

} // namespace h2::impl
