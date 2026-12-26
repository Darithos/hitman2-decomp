// ZBOXSTDOBJ constructor -- 0x0046ADE0 -- run the base constructor 0x00455100 with the same three arguments, then set the ZBOXSTDOBJ vtable and clear the dword at +0x18.
//
//   ZBOXSTDOBJ* __thiscall ZBOXSTDOBJ_ctor(ZBOXSTDOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x00455100(this, a1, a2, a3)        (__thiscall, RET 12; the arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x00 = 0x00647C48             (vtable of ZBOXSTDOBJ)
// this->0x18 = 0
// Both stores come AFTER the base constructor call. EAX = this (`mov eax,esi`); the callee result does not reach EAX.
// Verified in the function lab (tests/lab/ZBOXSTDOBJ_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZBOXSTDOBJ_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x00647C48u);
    wr<uint32_t>(self, 0x18, 0u);
    return self;
}

} // namespace h2::impl
