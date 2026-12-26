// FUN_00407100 -- 0x00407100 -- constructor: build the base part from two arguments, set the vtable 0x0063B744 and store a third argument at this+0x104. Returns this.
//
//   void* __thiscall FUN_00407100(void* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 0xC: three stack arguments; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005B33F0(this, a1, a2);                                        // __thiscall, RET 8 (two stack arguments), reads ECX; the base constructor, its result is not used
//   [this + 0x000] = 0x0063B744;                                     // vtable pointer
//   [this + 0x104] = a3;
//   return this;
//
// Caller FUN_00407830 (0x00407A2F): `push esi ; push 0x006833FC ; push 0x006833F0 ; mov ecx,eax ; call` -> a1 = 0x006833F0, a2 = 0x006833FC (addresses of .data strings, passed on), a3 = the caller's ESI.
// The pushes are read as THREE arguments of this function; the inner call takes only the first two (the callee RET 8, read in its asm).
// Verified in the function lab (tests/lab/FUN_00407100.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00407100(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x005B33F0, self, a1, a2);
    h2::wr<uint32_t>(self, 0, 0x0063B744u);
    h2::wr<uint32_t>(self, 0x104, a3);
    return self;
}

} // namespace h2::impl
