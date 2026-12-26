// ZCloth constructor -- 0x00435CC0 -- run the base (ZSTDOBJ) constructor 0x00455100 with the same three arguments, then set the ZCloth vtable.
//
//   ZCloth* __thiscall ZCloth_ctor(ZCloth* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x00455100(this, a1, a2, a3)           (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x00 = 0x00640860                (vtable; it is written AFTER the base constructor, which writes its own vtable into the same dword)
// `mov eax, esi` makes EAX = this on the only path.
// Verified in the function lab (tests/lab/ZCloth_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZCloth_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<void>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x00640860u);
    return self;
}

} // namespace h2::impl
