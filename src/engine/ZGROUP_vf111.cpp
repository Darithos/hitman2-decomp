// ZGROUP vtable slot 111 -- 0x0043F960 -- copy the base state of another group (flags/links/mask bits) and then TAIL CALL `jmp 0x0043C870` (the base ZGEOM_vf111 thunk).
//
//   uint32_t __thiscall ZGROUP_vf111(ZGROUP* this, ZGROUP* src);          // callee RET 4 (0x0043C870 jumps through this's vtable slot 19 = 0x0043BEA0, RET 4); EAX = the callee's result
//
// this->0x3C = src->0x3C ;  this->0x40 = src->0x40 ;
// this->0x30 = this->0x30 & 0x800 ;                                        // the intermediate store is real: if src == this the next read sees it
// this->0x30 = (src->0x30 & ~0x800) | (this->0x30 & 0x800 as stored above) ;
// this->0x38 = src->0x38 ;
// jmp 0x0043C870 with ECX = this, [esp+4] = src (re-stored unchanged)
//
// EAX AT THE RET: the callee 0x0043C870 starts with `mov eax,[ecx]`, so the EAX held at the jump (src) is overwritten before anything can return it; the final
// target (slot 19 of every class using this function = 0x0043BEA0) writes EAX on every path. A plain call is enough. Verified in the function lab
// (tests/lab/ZGROUP_vf111.cpp, including the src == this alias). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGROUP_vf111(void* self, void* /*edx*/, void* src) {
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(src, 0x3C));
    h2::wr<uint32_t>(self, 0x40, h2::rd<uint32_t>(src, 0x40));
    const uint32_t keep = h2::rd<uint32_t>(self, 0x30) & 0x800u;
    h2::wr<uint32_t>(self, 0x30, keep);
    const uint32_t flags = (h2::rd<uint32_t>(src, 0x30) & 0xFFFFF7FFu) | keep;
    h2::wr<uint32_t>(self, 0x30, flags);
    h2::wr<uint32_t>(self, 0x38, h2::rd<uint32_t>(src, 0x38));
    return h2::callThis<uint32_t>(0x0043C870, self, src);
}

} // namespace h2::impl
