// Z2DOBJ constructor -- 0x0042C840 -- run the base (ZSTDOBJ) constructor 0x00455100 with the same three arguments, then set the Z2DOBJ vtable and clear the byte at +0x18.
//
//   Z2DOBJ* __thiscall Z2DOBJ_ctor(Z2DOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x00455100(this, a1, a2, a3)        (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x00 = 0x0063F660             (dword: vtable of Z2DOBJ)
// this->0x18 = 0                      (BYTE store, `mov byte ptr [esi+0x18],0`: only one byte, the three bytes after it are not touched)
// Both stores come AFTER the base constructor call. Returns this (`mov eax, esi`).
// Verified in the function lab (tests/lab/Z2DOBJ_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall Z2DOBJ_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x0063F660u);
    wr<uint8_t>(self, 0x18, 0);
    return self;
}

} // namespace h2::impl
